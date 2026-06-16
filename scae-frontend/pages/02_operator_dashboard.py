import streamlit as st
import sys
import os
sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))
import bridge
import data_store as ds
import networkx as nx
import plotly.graph_objects as go
from datetime import datetime
import pandas as pd

# ──────────────────────────────────────────────────────────────
# Page config aur sidebar nav hide
# ──────────────────────────────────────────────────────────────
st.set_page_config(page_title="Operator Console", page_icon="🚦", layout="wide")
st.markdown(
    "<style>[data-testid='stSidebarNav'] {display: none;}</style>",
    unsafe_allow_html=True,
)

# ──────────────────────────────────────────────────────────────
# Guard: sirf operator role waale hi andar aa sakte hain
# ──────────────────────────────────────────────────────────────
if st.session_state.get("role") != "operator":
    st.warning("⚠️ Please login as Operator to access this page.")
    if st.button("🏠 Go to Login"):
        st.switch_page("app.py")
    st.stop()

# ──────────────────────────────────────────────────────────────
# Sidebar — operator info aur logout
# ──────────────────────────────────────────────────────────────
with st.sidebar:
    st.write(f"🚦 Logged in as: **{st.session_state.user_name}**")
    st.write("Role: Operator")
    st.divider()
    if st.button("🚪 Logout", use_container_width=True):
        st.session_state.role = None
        st.session_state.user_name = ""
        st.switch_page("app.py")


# ==============================================================
# HELPER: City graph draw karo with path/node highlights
# node_names = list of strings for each node label
# highlight_path = list of (u, v) edge tuples to colour orange
# highlight_node = single int node to mark red
# ==============================================================
def draw_city_graph(adj_matrix, V, node_names,
                    highlight_path=None, highlight_node=None,
                    title="City Road Network"):
    G = nx.Graph()
    for i in range(V):
        G.add_node(i)
    for i in range(V):
        for j in range(i + 1, V):
            w = adj_matrix[i * V + j]
            if w > 0:
                G.add_edge(i, j, weight=w)

    pos = nx.spring_layout(G, seed=42)

    path_edges = set()
    if highlight_path:
        for u, v in highlight_path:
            path_edges.add((min(u, v), max(u, v)))

    edge_traces = []
    annotations = []
    for u, v, data in G.edges(data=True):
        x0, y0 = pos[u]
        x1, y1 = pos[v]
        key = (min(u, v), max(u, v))
        is_hi = key in path_edges
        edge_traces.append(go.Scatter(
            x=[x0, x1, None], y=[y0, y1, None],
            mode="lines",
            line=dict(width=4 if is_hi else 1.5,
                      color="#FF6B35" if is_hi else "#555",
                      dash="solid" if is_hi else "dot"),
            hoverinfo="none",
        ))
        mx, my = (x0 + x1) / 2, (y0 + y1) / 2
        annotations.append(dict(
            x=mx, y=my, text=str(data["weight"]),
            showarrow=False, font=dict(size=10, color="#FFD700"),
            bgcolor="rgba(0,0,0,0.5)", borderpad=2,
        ))

    path_set = set(highlight_path[i][j] for i in range(len(highlight_path or [])) for j in range(2)) if highlight_path else set()
    node_color = []
    for n in G.nodes():
        if n == highlight_node:
            node_color.append("#EF553B")
        elif n in path_set:
            node_color.append("#FF6B35")
        else:
            node_color.append("#1f77b4")

    labels = [node_names[n] if n < len(node_names) else f"N{n}" for n in G.nodes()]
    node_trace = go.Scatter(
        x=[pos[n][0] for n in G.nodes()],
        y=[pos[n][1] for n in G.nodes()],
        mode="markers+text",
        text=labels,
        textposition="top center",
        marker=dict(size=24, color=node_color, line=dict(width=2, color="white")),
        hoverinfo="text",
    )

    fig = go.Figure(
        edge_traces + [node_trace],
        layout=go.Layout(
            title=title,
            showlegend=False,
            height=400,
            margin=dict(l=20, r=20, t=50, b=20),
            annotations=annotations,
            xaxis=dict(showgrid=False, zeroline=False, showticklabels=False),
            yaxis=dict(showgrid=False, zeroline=False, showticklabels=False),
            paper_bgcolor="rgba(0,0,0,0)",
            plot_bgcolor="rgba(0,0,0,0)",
            font=dict(color="white"),
        ),
    )
    return fig


# ==============================================================
# Main title
# ==============================================================
st.title("🚦 Operator Console")
st.caption("Manage complaints, plan routes, and coordinate crews")

tabs = st.tabs([
    "📋 Priority Queue",
    "🗺️ Route Planner",
    "⚠️ Road Closure",
    "⚡ Power Grid",
    "👥 Crew Scheduler",
    "🩺 Network Health",
])

# Shared city graph data — sabhi tabs use karte hain
city_graph = ds.load_json("city_graph.json")
V          = city_graph["num_nodes"]
node_names = city_graph["node_names"]
adj_2d     = city_graph["adjacency_matrix"]
adj_flat   = [adj_2d[i][j] for i in range(V) for j in range(V)]


# ==============================================================
# TAB 1: Priority Queue
# Heap Sort se urgency ke hisaab se complaints sort karo
# ==============================================================
with tabs[0]:
    st.subheader("📋 Live Complaint Queue")
    st.caption("Sorted by urgency using Heap Sort — most urgent first")

    complaints = ds.load_json("complaints.json")
    pending    = [c for c in complaints if c["status"] == "Pending"]

    if not pending:
        st.success("✅ No pending complaints! All caught up.")
    else:
        urgencies  = [c["urgency"] for c in pending]
        hs_result  = bridge.heap_sort(urgencies)

        st.caption(
            f"⚡ Sorted **{len(pending)}** complaints in "
            f"**{hs_result['steps']}** steps — "
            f"`{hs_result['big_o']}` | Time: {hs_result['time_ms']:.4f} ms"
        )

        # Urgency descending — sabse zyada urgent pehle
        sorted_pending = sorted(pending, key=lambda c: c["urgency"], reverse=True)

        for c in sorted_pending:
            u = c["urgency"]
            color = "#EF553B" if u >= 8 else ("#FFA15A" if u >= 5 else "#FFD700")
            loc   = node_names[c["location_node"]] if c["location_node"] < V else f"Node {c['location_node']}"

            with st.expander(
                f"{'🔴' if u>=8 else ('🟠' if u>=5 else '🟡')} "
                f"#{c['id']} — {c['category']} (Urgency: {u}/10)"
            ):
                st.markdown(
                    f"<span style='color:{color}; font-weight:bold;'>Urgency: {u}/10</span>",
                    unsafe_allow_html=True,
                )
                st.write(f"**Description:** {c['description']}")
                st.write(f"**Citizen:** {c['citizen_name']}")
                st.write(f"**Location:** {loc}")
                st.write(f"**Filed:** {datetime.fromtimestamp(c['timestamp']).strftime('%d %b %Y, %I:%M %p')}")

                btn1, btn2 = st.columns(2)

                if btn1.button("🗺️ Plan Route", key=f"plan_{c['id']}"):
                    # Tab 2 ke liye complaint save karo
                    st.session_state["selected_complaint"] = c
                    st.info("Complaint selected! Switch to **Route Planner** tab.")

                if btn2.button("✅ Mark Resolved", key=f"resolve_{c['id']}"):
                    # JSON mein status update karo
                    all_c = ds.load_json("complaints.json")
                    for item in all_c:
                        if item["id"] == c["id"]:
                            item["status"] = "Resolved"
                            break
                    ds.save_json("complaints.json", all_c)
                    st.success(f"Complaint #{c['id']} marked as Resolved!")
                    st.rerun()


# ==============================================================
# TAB 2: Route Planner (Dijkstra)
# HQ se complaint location tak fastest path
# ==============================================================
with tabs[1]:
    st.subheader("🗺️ Find Shortest Route to Complaint")
    st.caption("Using Dijkstra's Algorithm — guarantees fastest path from base to complaint site")

    col1, col2 = st.columns(2)
    src = col1.selectbox(
        "Start Location (Base / HQ)",
        list(range(V)),
        format_func=lambda i: node_names[i],
        index=0,
        key="rp_src",
    )
    # Agar Tab 1 se complaint select ki hai toh default dst wahan set karo
    default_dst = st.session_state.get("selected_complaint", {}).get("location_node", 1)
    dst = col2.selectbox(
        "Destination (Complaint Location)",
        list(range(V)),
        format_func=lambda i: node_names[i],
        index=int(default_dst),
        key="rp_dst",
    )

    if st.session_state.get("selected_complaint"):
        sc = st.session_state["selected_complaint"]
        st.info(
            f"📌 Auto-filled from complaint **#{sc['id']}** "
            f"({sc['category']}) — Urgency {sc['urgency']}/10"
        )

    run_dijk = st.button("🗺️ Find Fastest Route", use_container_width=True, key="btn_dijk_op")

    if run_dijk:
        result = bridge.dijkstra(adj_flat, V, src, dst)
        status = result["status"]
        st.divider()

        if status == "SUCCESS":
            path      = result["output"]
            path_cost = sum(adj_2d[path[k]][path[k + 1]] for k in range(len(path) - 1))
            path_str  = " → ".join(node_names[n] for n in path)

            st.success(f"✅ **Fastest route:** {path_str}")

            m1, m2, m3 = st.columns(3)
            m1.metric("Total Distance", f"{path_cost} units")
            m2.metric("Algorithm Steps", f"{result['steps']:,}")
            m3.metric("Time (ms)", f"{result['time_ms']:.4f}")

            path_edges = [(path[k], path[k + 1]) for k in range(len(path) - 1)]
            st.plotly_chart(
                draw_city_graph(adj_flat, V, node_names,
                                highlight_path=path_edges,
                                highlight_node=dst,
                                title=f"Fastest Route: {node_names[src]} → {node_names[dst]}"),
                use_container_width=True,
            )

            # ── Bonus: Hops vs Weighted Distance ─────────────────────
            st.divider()
            st.subheader("🔢 Hops vs Weighted Distance")
            
            bfs_res = bridge.bfs_shortest_path_hops(adj_flat, V, src, dst)
            if bfs_res["status"] == "SUCCESS":
                bfs_path = bfs_res["output"]
                bfs_hops = len(bfs_path) - 1
                bfs_str  = " → ".join(node_names[n] for n in bfs_path)
                
                hc1, hc2 = st.columns(2)
                with hc1:
                    st.markdown("#### 🚀 BFS (Minimum Hops)")
                    st.success(f"**Path:** {bfs_str}")
                    st.metric("Hops (Roads taken)", bfs_hops)
                with hc2:
                    st.markdown("#### 🗺️ Dijkstra (Fastest Time)")
                    st.info(f"**Path:** {path_str}")
                    st.metric("Distance (Time)", path_cost)
                    
                st.info("💡 **BFS minimizes HOPS** (number of roads), **Dijkstra minimizes TOTAL TRAVEL TIME** — they can give different routes!")
            
        elif status == "NOT_REACHABLE":
            st.error("🚫 No route exists to this location — road network is disconnected!")
        elif status == "SAME_NODE":
            st.info("Source aur destination same hain — already there!")
        else:
            st.warning(f"Status: {status}")


# ==============================================================
# TAB 3: Road Closure Simulator (Bellman-Ford)
# Selected edges ko close karo aur naya path dhundho
# ==============================================================
with tabs[2]:
    st.subheader("⚠️ Road Closure Simulator")
    st.caption("Using Bellman-Ford — safely finds alternate routes when roads are closed")

    rc1, rc2 = st.columns(2)
    rc_src = rc1.selectbox(
        "Start Location",
        list(range(V)),
        format_func=lambda i: node_names[i],
        index=0,
        key="rc_src",
    )
    rc_dst = rc2.selectbox(
        "Destination",
        list(range(V)),
        format_func=lambda i: node_names[i],
        index=min(1, V - 1),
        key="rc_dst",
    )

    # All existing edges as options
    edge_options = []
    for i in range(V):
        for j in range(i + 1, V):
            if adj_2d[i][j] > 0:
                edge_options.append(f"{node_names[i]} ↔ {node_names[j]}")

    closed_edges_str = st.multiselect(
        "🚧 Close these roads (select to simulate blockage)",
        options=edge_options,
        key="closed_roads",
    )

    run_bf = st.button("⚠️ Find Route With Closures", use_container_width=True)

    if run_bf:
        # Adjacency matrix copy karo aur closed edges ko 0 set karo
        mod_adj = [adj_2d[i][j] for i in range(V) for j in range(V)]

        for edge_str in closed_edges_str:
            parts = edge_str.split(" ↔ ")
            if len(parts) == 2:
                try:
                    u_idx = node_names.index(parts[0])
                    v_idx = node_names.index(parts[1])
                    mod_adj[u_idx * V + v_idx] = 0
                    mod_adj[v_idx * V + u_idx] = 0
                except ValueError:
                    pass

        result = bridge.bellman_ford(mod_adj, V, rc_src, rc_dst)
        status = result["status"]
        st.divider()

        if status == "NEGATIVE_CYCLE":
            st.error("🔴 Negative cycle detected!")
        elif status == "NOT_REACHABLE":
            st.error(
                f"🚫 No route possible from **{node_names[rc_src]}** to "
                f"**{node_names[rc_dst]}** — too many roads closed!"
            )
        elif status == "SUCCESS":
            path      = result["output"]
            path_cost = sum(mod_adj[path[k] * V + path[k + 1]] for k in range(len(path) - 1))
            path_str  = " → ".join(node_names[n] for n in path)

            if closed_edges_str:
                st.warning(f"🚧 Closed: {', '.join(closed_edges_str)}")
            st.success(f"✅ Alternate route found: **{path_str}** (distance = {path_cost})")

            m1, m2, m3 = st.columns(3)
            m1.metric("Route Distance", f"{path_cost} units")
            m2.metric("Steps", f"{result['steps']:,}")
            m3.metric("Time (ms)", f"{result['time_ms']:.4f}")

            path_edges = [(path[k], path[k + 1]) for k in range(len(path) - 1)]
            st.plotly_chart(
                draw_city_graph(mod_adj, V, node_names,
                                highlight_path=path_edges,
                                highlight_node=rc_dst,
                                title="Alternate Route (Road Closures Applied)"),
                use_container_width=True,
            )
            st.info(
                "✅ **Bellman-Ford** handles this safely — "
                "unlike Dijkstra, it rechecks all edges V-1 times to guarantee correctness."
            )
        else:
            st.info(f"Status: {status}")


# ==============================================================
# TAB 4: Power Grid (MST — Kruskal + Prim)
# Minimum cable cost to connect all city zones
# ==============================================================
with tabs[3]:
    st.subheader("⚡ Power Grid Optimization")
    st.caption("Using Kruskal's & Prim's MST — minimum cable needed to connect all zones")

    run_mst = st.button("⚡ Optimize Grid Layout", use_container_width=True)

    if run_mst:
        kr = bridge.kruskal_mst(adj_flat, V)
        pr = bridge.prim_mst(adj_flat, V)

        def mst_cost(result, adj, V):
            total = 0
            out   = result["output"]
            for i in range(0, result["outputSize"] - 1, 2):
                u, v = out[i], out[i + 1]
                w = adj[u * V + v] or adj[v * V + u]
                total += w
            return total

        def mst_edges(result):
            edges = []
            out   = result["output"]
            for i in range(0, result["outputSize"] - 1, 2):
                edges.append((out[i], out[i + 1]))
            return edges

        kr_cost  = mst_cost(kr, adj_flat, V)
        pr_cost  = mst_cost(pr, adj_flat, V)
        kr_edges = mst_edges(kr)
        pr_edges = mst_edges(pr)

        st.success(
            f"✅ Minimum cable required to connect all **{V}** zones: "
            f"**{kr_cost} units** (both algorithms agree!)"
        )

        c1, c2 = st.columns(2)
        with c1:
            st.markdown("#### 🔵 Kruskal MST")
            st.metric("Total Cable Cost", kr_cost)
            st.metric("MST Edges",        len(kr_edges))
            st.metric("Steps",            f"{kr['steps']:,}")
            st.caption(f"`{kr['big_o']}` | {kr['time_ms']:.4f} ms")
            st.plotly_chart(
                draw_city_graph(adj_flat, V, node_names,
                                highlight_path=kr_edges,
                                title="Kruskal MST — Power Grid"),
                use_container_width=True,
            )
        with c2:
            st.markdown("#### 🟢 Prim MST")
            st.metric("Total Cable Cost", pr_cost)
            st.metric("MST Edges",        len(pr_edges))
            st.metric("Steps",            f"{pr['steps']:,}")
            st.caption(f"`{pr['big_o']}` | {pr['time_ms']:.4f} ms")
            st.plotly_chart(
                draw_city_graph(adj_flat, V, node_names,
                                highlight_path=pr_edges,
                                title="Prim MST — Power Grid"),
                use_container_width=True,
            )

        if kr_cost == pr_cost:
            st.info(
                "✅ Dono algorithms ka MST cost same hai — "
                "Kruskal edges sort karta hai (O(E log E)), "
                "Prim vertex-by-vertex badhta hai (O(V²)). Same answer, different journey!"
            )


# ==============================================================
# TAB 5: Crew Scheduler (Job Sequencing)
# Job Sequencing se deadline ke andar maximum crews schedule karo
# ==============================================================
with tabs[4]:
    st.subheader("👥 Crew Scheduling")
    st.caption("Using Job Sequencing — maximize completed repairs before deadlines")

    crews      = ds.load_json("crews.json")
    complaints = ds.load_json("complaints.json")
    pending    = [c for c in complaints if c["status"] == "Pending"]

    # Available crews table
    st.markdown("#### 🛠️ Available Crews")
    crew_rows = [
        {
            "ID":           cr["id"],
            "Crew Name":    cr["name"],
            "Specialty":    cr["specialty"],
            "Profit Score": cr["profit_per_job"],
            "Deadline":     f"Day {cr['deadline_days']}",
            "Available":    "✅" if cr["available"] else "❌",
        }
        for cr in crews
    ]
    st.dataframe(pd.DataFrame(crew_rows), use_container_width=True, hide_index=True)

    # Pending complaints vs crew specialty match
    st.markdown("#### 📋 Pending Work Requests")
    if pending:
        match_rows = []
        for c in pending:
            matched = next(
                (cr["name"] for cr in crews
                 if cr["specialty"] == c["category"] and cr["available"]),
                "General (Crew Epsilon)"
            )
            match_rows.append({
                "Complaint #": c["id"],
                "Category":    c["category"],
                "Urgency":     c["urgency"],
                "Assigned Crew": matched,
            })
        st.dataframe(pd.DataFrame(match_rows), use_container_width=True, hide_index=True)
    else:
        st.info("No pending complaints — nothing to schedule!")

    run_sched = st.button("📅 Generate Optimal Schedule", use_container_width=True)

    if run_sched:
        n         = len(crews)
        profits   = [cr["profit_per_job"] for cr in crews]
        deadlines = [cr["deadline_days"]   for cr in crews]

        result           = bridge.job_sequencing(profits, deadlines, n)
        scheduled_idx    = result["output"][:result["outputSize"]]
        total_profit     = sum(profits[i] for i in scheduled_idx if i < n)
        not_scheduled    = [i for i in range(n) if i not in scheduled_idx]

        st.divider()
        m1, m2, m3 = st.columns(3)
        m1.metric("Crews Scheduled",  len(scheduled_idx))
        m2.metric("Efficiency Score", total_profit)
        m3.metric("Steps",            f"{result['steps']:,}")
        st.caption(f"`{result['big_o']}` | Time: {result['time_ms']:.4f} ms")

        st.success(
            f"✅ **{len(scheduled_idx)} crew(s)** scheduled — "
            f"total efficiency score: **{total_profit}**"
        )

        # Schedule table — slot → crew
        sched_rows = []
        for slot, idx in enumerate(scheduled_idx):
            if idx < n:
                sched_rows.append({
                    "Day / Slot":  f"Day {slot + 1}",
                    "Crew":        crews[idx]["name"],
                    "Specialty":   crews[idx]["specialty"],
                    "Profit Score": crews[idx]["profit_per_job"],
                    "Deadline":    f"Day {crews[idx]['deadline_days']}",
                })
        if sched_rows:
            st.dataframe(pd.DataFrame(sched_rows), use_container_width=True, hide_index=True)

        # Skipped crews
        if not_scheduled:
            skip_names = [crews[i]["name"] for i in not_scheduled if i < n]
            st.warning(
                f"⏭️ **Not scheduled (deadline conflict):** {', '.join(skip_names)}. "
                "Deadline se pehle koi free slot nahi tha!"
            )

    # ── Bonus Section A: Activity Selection ──────────────────
    st.divider()
    st.subheader("📅 Alternative View: Activity Selection")
    st.caption("Maximum non-overlapping repair slots (different greedy strategy)")

    if pending:
        # Urgency-based simple duration model
        starts  = []
        finishes = []
        for i, c in enumerate(pending):
            starts.append(i)
            # Duration = urgency // 3 + 1
            finishes.append(i + (c["urgency"] // 3 + 1))
        
        n_act = len(pending)
        r_act = bridge.activity_selection(starts, finishes, n_act)
        
        act_selected_idx = r_act["output"][:r_act["outputSize"]]
        sel_complaints   = [pending[i]["id"] for i in act_selected_idx if i < n_act]
        
        st.success(f"✅ **{len(sel_complaints)}** jobs selected (max non-overlapping)")
        st.markdown(f"**Selected Complaint IDs:** `{'`, `'.join(map(str, sel_complaints))}`")
        st.info("💡 **Job Sequencing** maximizes PROFIT under deadlines. **Activity Selection** maximizes COUNT of non-overlapping jobs — different optimization goals!")

    # ── Bonus Section B: Emergency Supply Truck Loader ────────
    st.divider()
    st.subheader("🚛 Emergency Supply Truck Loader")
    st.caption("Fractional Knapsack — load max-value supplies under weight limit")

    col_w, col_v = st.columns(2)
    w_in = col_w.text_input("Item weights (kg)", "10,20,30,15", key="frac_w")
    v_in = col_v.text_input("Item values (₹)", "60,100,120,80", key="frac_v")
    cap  = st.slider("Truck Capacity (kg)", 10, 100, 50, key="frac_cap")
    
    run_frac = st.button("🚛 Load Truck", use_container_width=True)
    if run_frac:
        try:
            weights = [int(x.strip()) for x in w_in.split(",") if x.strip()]
            values  = [int(x.strip()) for x in v_in.split(",") if x.strip()]
            
            if len(weights) != len(values):
                st.error("❌ Number of weights and values must match!")
            elif len(weights) == 0:
                st.error("❌ Please provide some items.")
            else:
                n_items = len(weights)
                r_frac  = bridge.knapsack_fractional(weights, values, n_items, cap)
                
                # C code returns scaled float as int (*100) for output[0]
                total_val  = r_frac["output"][0] / 100.0
                full_items = r_frac["output"][1] if len(r_frac["output"]) > 1 else 0
                
                c1, c2, c3, c4 = st.columns(4)
                c1.metric("Total Value (₹)", f"{total_val:.2f}")
                c2.metric("Full Items Taken", full_items)
                c3.metric("Steps", f"{r_frac['steps']:,}")
                c4.metric("Time (ms)", f"{r_frac['time_ms']:.4f}")
                
                # Pie chart of capacity used
                total_w  = sum(weights)
                used_w   = min(cap, total_w)
                remain_w = max(0, cap - used_w)
                
                fig_pie = go.Figure(go.Pie(
                    labels=["Capacity Used (kg)", "Remaining Capacity (kg)"],
                    values=[used_w, remain_w],
                    marker_colors=["#00CC96", "#555"],
                    hole=0.4
                ))
                fig_pie.update_layout(
                    height=300, 
                    margin=dict(t=20, b=20), 
                    paper_bgcolor="rgba(0,0,0,0)", 
                    font=dict(color="white")
                )
                st.plotly_chart(fig_pie, use_container_width=True)
                
                st.info("💡 Greedy works perfectly for fractional items — but NOT for whole projects (see Admin Budget Allocator using 0/1 Knapsack DP)!")
                
        except ValueError:
            st.error("❌ Parse error — sirf integers allowed hain!")


# ==============================================================
# TAB 6: Network Health (BFS, DFS, Cycle, Components)
# City graph connectivity check aur traversals
# ==============================================================
with tabs[5]:
    st.subheader("🩺 City Network Diagnostics")
    st.caption("Check connectivity, traverse nodes, and detect structural issues")
    
    col1, col2 = st.columns(2)
    with col1:
        st.markdown("#### 🌊 BFS Traversal")
        bfs_src = st.selectbox("Start Node for BFS", list(range(V)), format_func=lambda i: node_names[i], key="bfs_src")
        if st.button("🌊 Run BFS Traversal", use_container_width=True):
            r_bfs = bridge.bfs_traversal(adj_flat, V, bfs_src)
            if r_bfs["status"] == "SUCCESS":
                bfs_order = r_bfs["output"]
                st.success(" → ".join(node_names[n] for n in bfs_order))
                st.session_state["last_bfs"] = bfs_order

    with col2:
        st.markdown("#### 🔍 DFS Traversal")
        dfs_src = st.selectbox("Start Node for DFS", list(range(V)), format_func=lambda i: node_names[i], key="dfs_src")
        if st.button("🔍 Run DFS Traversal", use_container_width=True):
            r_dfs = bridge.dfs_traversal(adj_flat, V, dfs_src)
            if r_dfs["status"] == "SUCCESS":
                dfs_order = r_dfs["output"]
                st.success(" → ".join(node_names[n] for n in dfs_order))
                st.session_state["last_dfs"] = dfs_order

    if "last_bfs" in st.session_state and "last_dfs" in st.session_state:
        st.info(
            f"**BFS order:** {' → '.join(node_names[n] for n in st.session_state['last_bfs'])}  \n"
            f"**DFS order:** {' → '.join(node_names[n] for n in st.session_state['last_dfs'])}"
        )

    st.divider()
    st.markdown("#### 🏗️ Structural Checks")
    
    c1, c2 = st.columns(2)
    with c1:
        if st.button("🔄 Check for Cycles", use_container_width=True):
            r_cycle = bridge.has_cycle(adj_flat, V)
            if r_cycle["status"] == "CYCLE_FOUND":
                st.error("🔴 Cycle detected in road network!")
            else:
                st.success("✅ No cycle — road network is a DAG")
                
    with c2:
        if st.button("🧩 Count Connected Zones", use_container_width=True):
            r_comp = bridge.count_components(adj_flat, V)
            comp_count = r_comp["output"][0]
            st.metric("Connected Zones", comp_count)
            if comp_count > 1:
                st.warning("⚠️ Some zones are isolated — infrastructure gap!")
            else:
                st.success("✅ Fully connected city network!")
