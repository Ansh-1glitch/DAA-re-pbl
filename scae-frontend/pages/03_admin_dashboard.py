import streamlit as st
import sys
import os
sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))
import bridge
import data_store as ds
import plotly.graph_objects as go
import plotly.express as px
import pandas as pd
from datetime import datetime
from collections import Counter

# ──────────────────────────────────────────────────────────────
# Page config aur sidebar nav hide
# ──────────────────────────────────────────────────────────────
st.set_page_config(page_title="Admin Panel", page_icon="🛠️", layout="wide")
st.markdown(
    "<style>[data-testid='stSidebarNav'] {display: none;}</style>",
    unsafe_allow_html=True,
)

# ──────────────────────────────────────────────────────────────
# Guard: sirf admin role allowed hai
# ──────────────────────────────────────────────────────────────
if st.session_state.get("role") != "admin":
    st.warning("⚠️ Please login as Admin to access the Control Panel.")
    if st.button("🏠 Go to Login"):
        st.switch_page("app.py")
    st.stop()

# ──────────────────────────────────────────────────────────────
# Sidebar — admin info aur logout
# ──────────────────────────────────────────────────────────────
with st.sidebar:
    st.write(f"🛠️ Logged in as: **{st.session_state.user_name}**")
    st.write("Role: Admin")
    st.divider()
    if st.button("🚪 Logout", use_container_width=True):
        st.session_state.role = None
        st.session_state.user_name = ""
        st.switch_page("app.py")

# ──────────────────────────────────────────────────────────────
# Shared data — sabhi tabs use karte hain
# ──────────────────────────────────────────────────────────────
city_graph = ds.load_json("city_graph.json")
V          = city_graph["num_nodes"]
node_names = city_graph["node_names"]
adj_2d     = city_graph["adjacency_matrix"]
adj_flat   = [adj_2d[i][j] for i in range(V) for j in range(V)]
INF        = 1_073_741_823   # C mein INT_MAX/2 — infinity sentinel

st.title("🛠️ Admin Control Panel")
st.caption("City-wide analytics, resource allocation, and system management")

tabs = st.tabs([
    "📊 City Analytics",
    "💰 Budget Allocator",
    "🔍 Complaint Search",
    "🆔 Citizen Lookup",
    "🗜️ Data Compression",
    "✅ Feasibility Checker",
    "🧪 Algorithm Lab",
])


# ==============================================================
# TAB 1: City Analytics (Floyd-Warshall)
# Poore city ka all-pairs shortest distance nikalo
# ==============================================================
with tabs[0]:
    st.subheader("📊 City-Wide Connectivity Analysis")
    st.caption("Using Floyd-Warshall — all-pairs shortest distances in one pass")

    run_fw = st.button("📊 Run Full Analysis", use_container_width=True)

    if run_fw:
        result = bridge.floyd_warshall(adj_flat, V)
        status = result["status"]

        if status == "NEGATIVE_CYCLE":
            st.error("🔴 Negative cycle detected in city graph!")
        elif status == "SUCCESS":
            raw    = result["output"]        # flat V*V array of distances
            m1, m2, m3 = st.columns(3)
            m1.metric("Zones Analysed",  V)
            m2.metric("Steps (V³)",      f"{result['steps']:,}")
            m3.metric("Time (ms)",       f"{result['time_ms']:.4f}")

            # V×V distance matrix reconstruct karo
            matrix = []
            z_plot = []
            text_m = []
            finite_vals = []
            for i in range(V):
                row_m, row_z, row_t = [], [], []
                for j in range(V):
                    val = raw[i * V + j] if len(raw) > i * V + j else INF
                    row_m.append(None if val >= INF else val)
                    row_z.append(0    if val >= INF else val)
                    row_t.append("∞"  if val >= INF else str(val))
                    if val < INF and i != j:
                        finite_vals.append(val)
                matrix.append(row_m)
                z_plot.append(row_z)
                text_m.append(row_t)

            # Distance heatmap
            fig_heat = go.Figure(go.Heatmap(
                z=z_plot,
                x=node_names,
                y=node_names,
                text=text_m,
                texttemplate="%{text}",
                colorscale="Blues",
                showscale=True,
                hovertemplate="From: %{y}<br>To: %{x}<br>Distance: %{text}<extra></extra>",
            ))
            fig_heat.update_layout(
                title="Distance Matrix — Travel time between all zones (minutes)",
                height=400,
                margin=dict(t=50, b=50, l=100, r=20),
                xaxis=dict(side="top"),
                paper_bgcolor="rgba(0,0,0,0)",
                plot_bgcolor="rgba(0,0,0,0)",
                font=dict(color="white"),
            )
            st.plotly_chart(fig_heat, use_container_width=True)

            # Summary stats — most/least connected zones
            if finite_vals:
                avg_overall = sum(finite_vals) / len(finite_vals)
                zone_avgs   = {}
                for i in range(V):
                    vals = [matrix[i][j] for j in range(V) if matrix[i][j] is not None and i != j]
                    zone_avgs[node_names[i]] = (sum(vals) / len(vals)) if vals else float("inf")

                most_isolated  = max(zone_avgs, key=zone_avgs.get)
                best_connected = min(zone_avgs, key=zone_avgs.get)

                sa1, sa2, sa3 = st.columns(3)
                sa1.metric("Avg Zone Distance",  f"{avg_overall:.1f}")
                sa2.metric("Most Isolated Zone",  most_isolated,     delta=f"avg {zone_avgs[most_isolated]:.1f}")
                sa3.metric("Best Connected Zone", best_connected,    delta=f"avg {zone_avgs[best_connected]:.1f}")

        else:
            st.warning(f"Status: {status}")

    st.divider()

    # Complaint distribution — kaunse zone mein complaints zyada hain
    st.markdown("#### 🗺️ Complaint Distribution by Zone")
    complaints = ds.load_json("complaints.json")
    zone_counts = Counter(c["location_node"] for c in complaints)
    bar_x = [node_names[n] if n < V else f"Node {n}" for n in zone_counts]
    bar_y = list(zone_counts.values())

    if bar_x:
        fig_bar = go.Figure(go.Bar(
            x=bar_x, y=bar_y,
            marker_color="#636EFA",
            text=bar_y,
            textposition="outside",
        ))
        fig_bar.update_layout(
            title="Complaints per Zone",
            xaxis_title="Zone", yaxis_title="Complaint Count",
            height=300, margin=dict(t=40, b=40),
            paper_bgcolor="rgba(0,0,0,0)",
            font=dict(color="white"),
        )
        st.plotly_chart(fig_bar, use_container_width=True)
    else:
        st.info("Koi complaints nahi hain abhi.")

    # ── Bonus: Patrol Route Optimizer (TSP) ──────────────────
    st.divider()
    st.subheader("🚓 Patrol Route Optimizer (TSP)")
    st.caption("Find the optimal route to patrol all zones and return to HQ")

    col_t1, col_t2 = st.columns(2)
    
    if "brute_tsp" not in st.session_state: st.session_state.brute_tsp = None
    if "greedy_tsp" not in st.session_state: st.session_state.greedy_tsp = None

    with col_t1:
        if V <= 10:
            if st.button("🐢 Optimal Route (Brute Force)", use_container_width=True):
                r_brute = bridge.tsp_brute(adj_flat, V)
                if r_brute["status"] == "SUCCESS":
                    st.session_state.brute_tsp = r_brute
                    cost = r_brute["output"][0]
                    path = r_brute["output"][1:]
                    path_str = " → ".join(node_names[n] for n in path)
                    st.success(f"**Route:** {path_str}")
                    st.metric("Total Cost", cost)
                    st.metric("Steps", f"{r_brute['steps']:,}")
        else:
            st.warning("⚠️ Too many zones for brute force — use Greedy")
            
    with col_t2:
        if st.button("⚡ Fast Route (Greedy)", use_container_width=True):
            r_greedy = bridge.tsp_greedy(adj_flat, V)
            if r_greedy["status"] == "SUCCESS":
                st.session_state.greedy_tsp = r_greedy
                cost = r_greedy["output"][0]
                path = r_greedy["output"][1:]
                path_str = " → ".join(node_names[n] for n in path)
                st.info(f"**Route:** {path_str}")
                st.metric("Total Cost", cost)
                st.metric("Steps", f"{r_greedy['steps']:,}")
                
    b_tsp = st.session_state.brute_tsp
    g_tsp = st.session_state.greedy_tsp
    if b_tsp and g_tsp:
        b_steps = b_tsp["steps"]
        g_steps = max(g_tsp["steps"], 1)
        b_cost = b_tsp["output"][0]
        g_cost = g_tsp["output"][0]
        speedup = b_steps // g_steps
        cost_diff = g_cost - b_cost
        st.success(f"🏆 **Greedy is ~{speedup:,}x faster**, route cost difference: {cost_diff}")


# ==============================================================
# TAB 2: Budget Allocator (0/1 Knapsack)
# Pending complaints ke liye limited budget optimally allocate karo
# ==============================================================
with tabs[1]:
    st.subheader("💰 Maintenance Budget Allocator")
    st.caption("Using 0/1 Knapsack DP — maximize impact within budget constraints")

    complaints = ds.load_json("complaints.json")
    pending    = [c for c in complaints if c["status"] == "Pending"]

    if not pending:
        st.success("✅ No pending complaints — nothing to allocate!")
    else:
        # Cost model: cost = urgency (in ₹ thousands), benefit = urgency * 10
        costs    = [c["urgency"]      for c in pending]
        benefits = [c["urgency"] * 10 for c in pending]
        n        = len(pending)

        st.markdown("#### 📋 Pending Projects")
        preview_rows = [
            {
                "ID":          c["id"],
                "Category":    c["category"],
                "Urgency":     c["urgency"],
                "Est. Cost (₹k)": c["urgency"],
                "Impact Score":   c["urgency"] * 10,
            }
            for c in pending
        ]
        st.dataframe(pd.DataFrame(preview_rows), use_container_width=True, hide_index=True)

        total_cost = sum(costs)
        budget = st.slider(
            "Total Budget Available (₹ thousands)",
            min_value=1,
            max_value=max(total_cost, 1),
            value=max(total_cost // 2, 1),
        )

        run_kp = st.button("💰 Optimize Allocation", use_container_width=True)

        if run_kp:
            result = bridge.knapsack_01(costs, benefits, n, budget)
            status = result["status"]
            st.divider()

            if status == "TOO_LARGE":
                st.warning("⚠️ Problem too large — scale down budget or complaints!")
            elif status in ("SUCCESS", "OOM"):
                if status == "OOM":
                    st.warning("⚠️ Memory pressure — results may be partial!")

                max_impact   = result["output"][0] if result["output"] else 0
                num_selected = result["output"][1] if len(result["output"]) > 1 else 0
                sel_idx      = list(result["output"][2:2 + num_selected])

                m1, m2, m3, m4 = st.columns(4)
                m1.metric("Max Impact Score",    max_impact)
                m2.metric("Projects Selected",   num_selected)
                m3.metric("Budget Used (₹k)",    sum(costs[i] for i in sel_idx if i < n))
                m4.metric("Steps",               f"{result['steps']:,}")

                st.success(
                    f"✅ Maximum impact score: **{max_impact}** "
                    f"using **{num_selected}** project(s)"
                )

                sel_set = set(sel_idx)

                # Selected projects
                sel_rows = [
                    {
                        "ID": pending[i]["id"],
                        "Category": pending[i]["category"],
                        "Cost (₹k)": costs[i],
                        "Impact": benefits[i],
                        "Status": "✅ Selected",
                    }
                    for i in range(n) if i in sel_set
                ]
                if sel_rows:
                    st.markdown("#### ✅ Selected Projects")
                    st.dataframe(pd.DataFrame(sel_rows), use_container_width=True, hide_index=True)

                # NOT selected
                skip_rows = [
                    {
                        "ID": pending[i]["id"],
                        "Category": pending[i]["category"],
                        "Cost (₹k)": costs[i],
                        "Impact": benefits[i],
                        "Status": "❌ Skipped",
                    }
                    for i in range(n) if i not in sel_set
                ]
                if skip_rows:
                    st.markdown("#### ❌ Deferred Projects (over budget)")
                    st.dataframe(pd.DataFrame(skip_rows), use_container_width=True, hide_index=True)

                # Budget pie chart
                used   = sum(costs[i] for i in sel_idx if i < n)
                remain = max(budget - used, 0)
                fig_pie = go.Figure(go.Pie(
                    labels=["Budget Used", "Remaining"],
                    values=[used, remain],
                    marker_colors=["#00CC96", "#555"],
                    hole=0.4,
                ))
                fig_pie.update_layout(
                    title=f"Budget Utilisation — ₹{used}k / ₹{budget}k",
                    height=300,
                    margin=dict(t=40, b=20),
                    paper_bgcolor="rgba(0,0,0,0)",
                    font=dict(color="white"),
                )
                st.plotly_chart(fig_pie, use_container_width=True)
            else:
                st.info(f"Status: {status}")


# ==============================================================
# TAB 3: Complaint Search (KMP)
# Description mein keyword dhundho — KMP pattern matching
# ==============================================================
with tabs[2]:
    st.subheader("🔍 Search Complaints by Keyword")
    st.caption("Using KMP Algorithm — O(n+m) pattern matching, faster than naive for repeated patterns")

    kw = st.text_input("Search keyword", "water", key="kmp_kw")
    run_kmp = st.button("🔍 Search", use_container_width=True)

    if run_kmp:
        complaints = ds.load_json("complaints.json")

        if not kw.strip():
            # Keyword nahi hai toh sab dikhao
            st.info("No keyword entered — showing all complaints.")
            st.dataframe(
                pd.DataFrame([
                    {"ID": c["id"], "Citizen": c["citizen_name"],
                     "Category": c["category"], "Description": c["description"],
                     "Urgency": c["urgency"], "Status": c["status"]}
                    for c in complaints
                ]),
                use_container_width=True, hide_index=True,
            )
        else:
            # KMP ke liye ASCII encoding — each char → its ord() value
            pat_encoded  = [ord(ch) for ch in kw.lower()]
            matches      = []
            total_steps  = 0

            for c in complaints:
                text_encoded = [ord(ch) for ch in c["description"].lower()]
                result       = bridge.kmp_search(text_encoded, pat_encoded)
                total_steps += result["steps"]
                if result["status"] == "FOUND":
                    matches.append(c)

            st.divider()
            st.metric(
                "Complaints Found",
                len(matches),
                delta=f"{total_steps:,} total KMP steps across {len(complaints)} descriptions",
            )

            if matches:
                for c in matches:
                    u      = c["urgency"]
                    badge  = "🔴" if u >= 8 else ("🟠" if u >= 5 else "🟡")
                    status_color = "#00CC96" if c["status"] == "Resolved" else "#FFA15A"
                    st.markdown(
                        f"<div style='border:1px solid {status_color}; border-radius:8px; "
                        f"padding:12px; margin-bottom:10px;'>"
                        f"{badge} <b>#{c['id']} — {c['category']}</b> "
                        f"<span style='color:{status_color};'>({c['status']})</span><br>"
                        f"{c['description']}<br>"
                        f"<small>Urgency: {u}/10 | Filed by: {c['citizen_name']}</small>"
                        f"</div>",
                        unsafe_allow_html=True,
                    )
            else:
                st.warning(f"No complaints found containing **\"{kw}\"**")

            st.caption(
                f"🔢 KMP total steps: **{total_steps:,}** | "
                f"Searched {len(complaints)} descriptions — "
                "O(n+m) per description"
            )

            # ── Bonus: String Matching Algorithm Showdown ─────────────
            st.divider()
            st.subheader("⚔️ String Matching Algorithm Showdown")
            st.caption("All 3 string search algorithms racing on the same text")
            
            naive_steps = 0
            rk_steps = 0
            
            for c in complaints:
                text_encoded = [ord(ch) for ch in c["description"].lower()]
                r_naive = bridge.naive_string_match(text_encoded, pat_encoded)
                naive_steps += r_naive["steps"]
                
                r_rk = bridge.rabin_karp_search(text_encoded, pat_encoded)
                rk_steps += r_rk["steps"]
                
            algo_names = ["Naive", "KMP", "Rabin-Karp"]
            algo_steps = [naive_steps, total_steps, rk_steps]  # total_steps is KMP's total
            
            winner = algo_names[algo_steps.index(min(algo_steps))]
            
            fig_str = go.Figure(go.Bar(
                x=algo_names, y=algo_steps, text=algo_steps, textposition='auto', marker_color='#EF553B'
            ))
            fig_str.update_layout(height=300, margin=dict(t=20, b=20), paper_bgcolor="rgba(0,0,0,0)", font=dict(color="white"))
            st.plotly_chart(fig_str, use_container_width=True)
            st.success(f"🏆 Most efficient across all descriptions: **{winner}**")

    # ── Bonus: Complaint Similarity Detector (LCS) ────────────
    st.divider()
    st.subheader("🔗 Complaint Similarity Detector (LCS)")
    st.caption("Longest Common Subsequence — detect duplicate complaints")
    
    complaints_all = ds.load_json("complaints.json")
    if len(complaints_all) >= 2:
        lc1, lc2 = st.columns(2)
        c1_id = lc1.selectbox("Complaint 1", [c["id"] for c in complaints_all], index=0, key="lcs_c1")
        c2_id = lc2.selectbox("Complaint 2", [c["id"] for c in complaints_all], index=1, key="lcs_c2")
        
        if st.button("🔗 Compare Descriptions", use_container_width=True):
            if c1_id == c2_id:
                st.warning("Please select two different complaints!")
            else:
                desc1 = next(c["description"] for c in complaints_all if c["id"] == c1_id).lower()
                desc2 = next(c["description"] for c in complaints_all if c["id"] == c2_id).lower()
                
                seq1 = [ord(ch) for ch in desc1]
                seq2 = [ord(ch) for ch in desc2]
                
                r_lcs = bridge.lcs(seq1, seq2)
                if r_lcs["status"] == "SUCCESS":
                    lcs_len = r_lcs["output"][0]
                    lcs_chars = [chr(x) for x in r_lcs["output"][1:1 + lcs_len]]
                    lcs_str = "".join(lcs_chars)
                    
                    st.markdown(f"**LCS Output:** `{lcs_str}`")
                    st.info(f"💡 Common pattern length: **{lcs_len}** characters — higher similarity may mean duplicate complaints!")
                    
                    m1, m2, m3 = st.columns(3)
                    m1.metric("Desc 1 Length", len(desc1))
                    m2.metric("Desc 2 Length", len(desc2))
                    m3.metric("Similarity", f"{(lcs_len / max(len(desc1), len(desc2), 1) * 100):.1f}%")


# ==============================================================
# TAB 4: Citizen Lookup (Hash Table — Open Addressing)
# Citizen ID → O(1) average lookup using linear probing
# ==============================================================
with tabs[3]:
    st.subheader("🆔 Citizen Database Lookup")
    st.caption("Using Hash Table (Open Addressing) — O(1) average citizen lookup")

    citizens   = ds.load_json("citizens.json")
    search_cid = st.number_input("Citizen ID", min_value=1, value=1001, step=1, key="cid_input")
    run_lookup = st.button("🔍 Lookup Citizen", use_container_width=True)

    if run_lookup:
        citizen_ids = [c["id"] for c in citizens]
        n           = len(citizen_ids)
        # Table size = prime-ish next odd number above 2*n — reduce clustering
        table_size  = 2 * n + 1

        result = bridge.hash_open_search(citizen_ids, table_size, int(search_cid))
        status = result["status"]
        st.divider()

        if status == "FOUND":
            slot = result["output"][0]
            # Matching citizen dhundho
            found_citizen = next((c for c in citizens if c["id"] == int(search_cid)), None)
            st.success(f"✅ Found in slot **{slot}** — **{result['steps']}** probe(s) needed")

            if found_citizen:
                d1, d2 = st.columns(2)
                d1.markdown(f"**Name:** {found_citizen['name']}")
                d1.markdown(f"**Phone:** {found_citizen['phone']}")
                d2.markdown(f"**Zone:** {node_names[found_citizen['zone']] if found_citizen['zone'] < V else found_citizen['zone']}")
                d2.markdown(f"**Complaints Filed:** {found_citizen['complaints_filed']}")

            st.caption(
                f"Hash table size: {table_size} | "
                f"Probes: {result['steps']} | {result['big_o']} | "
                f"Time: {result['time_ms']:.4f} ms"
            )
        elif status == "NOT_FOUND":
            st.error(f"❌ Citizen ID **{search_cid}** not found in database")
        elif status == "TABLE_OVERFLOW":
            st.error("Table overflow — more keys than slots!")
        else:
            st.warning(f"Status: {status}")

        # ── Bonus: Compare Chaining vs Open Addressing ─────────────
        st.divider()
        st.subheader("⛓️ Compare: Chaining vs Open Addressing")
        st.caption("How both handle the same collision scenarios")
        
        r_chain_build  = bridge.hash_chain_build(citizen_ids, table_size)
        r_chain_search = bridge.hash_chain_search(citizen_ids, table_size, int(search_cid))
        r_open_build   = bridge.hash_open_build(citizen_ids, table_size)
        
        hc1, hc2 = st.columns(2)
        with hc1:
            st.markdown("#### ⛓️ Chaining")
            st.metric("Search Steps", r_chain_search["steps"])
            
            # Bucket visualization from hash_chain_build output
            out = r_chain_build["output"]
            idx = 0
            chain_str = ""
            while idx < len(out):
                b = out[idx]
                l = out[idx+1]
                idx += 2
                vals = out[idx:idx+l]
                idx += l
                if l > 0:
                    chain_str += f"**B{b}:** {' → '.join(map(str, vals))} \n\n"
            if not chain_str:
                chain_str = "All buckets empty"
            st.markdown(chain_str)
                
        with hc2:
            st.markdown("#### 🔓 Open Addressing")
            st.metric("Search Steps (Probes)", result["steps"])
            
            # Slot grid visualization from hash_open_build output
            slots = r_open_build["output"]
            slot_str = ""
            for i, val in enumerate(slots):
                if val == -1:
                    slot_str += f"[{i}:_] "
                else:
                    slot_str += f"[{i}:{val}] "
            st.markdown(f"`{slot_str}`")
        
        st.info("💡 **Chaining** handles collisions with linked lists — **Open Addressing** finds the next free slot. Both average O(1)!")

    st.divider()
    st.markdown("#### 👥 Full Citizen Registry")
    cit_rows = [
        {
            "ID":    c["id"],
            "Name":  c["name"],
            "Phone": c["phone"],
            "Zone":  node_names[c["zone"]] if c["zone"] < V else c["zone"],
            "Complaints Filed": c["complaints_filed"],
        }
        for c in citizens
    ]
    st.dataframe(pd.DataFrame(cit_rows), use_container_width=True, hide_index=True)


# ==============================================================
# TAB 5: Data Compression (Huffman)
# Sensor log data compress karo — bandwidth bachao
# ==============================================================
with tabs[4]:
    st.subheader("🗜️ Sensor Log Compression")
    st.caption("Using Huffman Encoding — optimal prefix-free compression, reduces transmission cost")

    sensor_text = st.text_area(
        "Sample sensor log text",
        "TEMP NORMAL TEMP NORMAL TEMP HIGH TEMP NORMAL ALERT TEMP NORMAL",
        key="sensor_text",
        height=100,
    )
    run_huff = st.button("🗜️ Compress Log", use_container_width=True)

    if run_huff:
        if not sensor_text.strip():
            st.error("❌ Log empty hai — kuch toh daalo!")
        else:
            freq_counter = Counter(sensor_text)
            chars        = list(freq_counter.keys())
            freqs        = [freq_counter[ch] for ch in chars]
            n            = len(chars)

            result = bridge.huffman_encode(freqs, n)
            status = result["status"]
            st.divider()

            if status == "SUCCESS":
                code_lengths   = result["output"][:n]
                total_bits     = result["output"][n] if len(result["output"]) > n else 0
                original_bits  = len(sensor_text) * 8   # 8-bit ASCII assumption
                savings_pct    = (1 - total_bits / original_bits) * 100 if original_bits > 0 else 0

                m1, m2, m3, m4 = st.columns(4)
                m1.metric("Original Size",    f"{original_bits} bits")
                m2.metric("Compressed Size",  f"{total_bits} bits")
                m3.metric("Space Saved",      f"{savings_pct:.1f}%")
                m4.metric("Steps",            f"{result['steps']:,}")

                if savings_pct > 0:
                    st.success(
                        f"✅ Compression saves **{savings_pct:.1f}%** space — "
                        "useful for transmitting sensor data over limited bandwidth!"
                    )
                else:
                    st.warning(
                        "Choti ya uniform strings mein Huffman overhead zyada hota hai. "
                        "Longer, repetitive logs pe better compression milti hai!"
                    )

                # Character code-length table
                rows = sorted(
                    [{"Character": repr(ch), "Frequency": freqs[i], "Code Length": code_lengths[i]}
                     for i, ch in enumerate(chars)],
                    key=lambda r: r["Code Length"]
                )
                st.markdown("#### 📏 Huffman Code Lengths")
                st.dataframe(pd.DataFrame(rows), use_container_width=True, hide_index=True)

                # Bar chart
                fig_bar = go.Figure(go.Bar(
                    x=[r["Character"] for r in rows],
                    y=[r["Code Length"] for r in rows],
                    marker=dict(
                        color=[r["Frequency"] for r in rows],
                        colorscale="Blues",
                        showscale=True,
                        colorbar=dict(title="Freq"),
                    ),
                ))
                fig_bar.update_layout(
                    title="Code Lengths (Darker = More Frequent = Shorter Code)",
                    xaxis_title="Character", yaxis_title="Bits",
                    height=300, margin=dict(t=40, b=40),
                    paper_bgcolor="rgba(0,0,0,0)",
                    font=dict(color="white"),
                )
                st.plotly_chart(fig_bar, use_container_width=True)
            else:
                st.error(f"Status: {status}")


# ==============================================================
# TAB 6: Feasibility Checker (Subset Sum)
# Available funds ka koi subset exactly target amount cover karta hai?
# ==============================================================
with tabs[5]:
    st.subheader("✅ Project Feasibility Checker")
    st.caption("Using Subset Sum — can available funds exactly cover a required project cost?")

    col1, col2 = st.columns([3, 1])
    with col1:
        funds_input = st.text_input(
            "Available fund amounts (comma separated, in ₹ thousands)",
            "3,34,4,12,5,2",
            key="ss_funds",
        )
    with col2:
        ss_target = st.number_input(
            "Target amount needed (₹k)", min_value=1, value=9, step=1, key="ss_target"
        )

    run_ss = st.button("✅ Check Feasibility", use_container_width=True)

    if run_ss:
        try:
            arr = [int(x.strip()) for x in funds_input.split(",") if x.strip()]

            if not arr:
                st.error("❌ Fund amounts empty hain!")
            else:
                n      = len(arr)
                result = bridge.subset_sum(arr, int(ss_target))
                status = result["status"]
                st.divider()

                if status == "SUBSET_FOUND":
                    num_sel = result["output"][0] if result["output"] else 0
                    indices = list(result["output"][1:1 + num_sel]) if len(result["output"]) > 1 else []
                    sel_vals = [arr[i] for i in indices if i < n]
                    total    = sum(sel_vals)

                    st.success(
                        f"✅ **FEASIBLE!** Combine funds: "
                        f"`{' + '.join(map(str, sel_vals))} = {total}` ₹k"
                    )

                    m1, m2, m3 = st.columns(3)
                    m1.metric("Funds Used",  f"₹{total}k")
                    m2.metric("Fund Sources", len(sel_vals))
                    m3.metric("Steps",        f"{result['steps']:,}")

                elif status == "NO_SUBSET":
                    st.error(
                        f"❌ **NOT FEASIBLE** — no combination of available funds "
                        f"equals exactly ₹{ss_target}k"
                    )
                    m1, m2 = st.columns(2)
                    m1.metric("Steps taken",  f"{result['steps']:,}")
                    m2.metric("Time (ms)",    f"{result['time_ms']:.4f}")

                else:
                    st.warning(f"Status: {status}")

                st.caption(
                    f"Algorithm: `{result['big_o']}` | "
                    f"Time: {result['time_ms']:.4f} ms | "
                    f"Status: {status}"
                )

                st.info(
                    "🧠 **NP-Complete problem:** Verification is O(n) — just add the numbers! "
                    "But finding the subset is O(2ⁿ) in worst case. "
                    "SCAE uses pseudo-polynomial DP for small inputs."
                )
        except ValueError:
            st.error("❌ Parse error — sirf integers allowed hain!")


# ==============================================================
# TAB 7: Algorithm Lab (Hanoi, Fibonacci, Matrix Chain)
# ==============================================================
with tabs[6]:
    # ── Section A: Crane Relocation Simulator (Tower of Hanoi) ──
    st.subheader("🏗️ Crane Relocation Simulator")
    st.caption("How many moves to relocate construction materials between 3 sites?")
    
    n_hanoi = st.slider("Number of material stacks", 1, 10, 3)
    if st.button("🏗️ Calculate Moves", use_container_width=True):
        r_hanoi = bridge.tower_hanoi(n_hanoi)
        total_moves = 2**n_hanoi - 1
        
        m1, m2, m3 = st.columns(3)
        m1.metric("Total Moves", total_moves)
        m2.metric("Algorithm Steps", r_hanoi["steps"])
        m3.metric("Time (ms)", f"{r_hanoi['time_ms']:.4f}")
        
        st.info("💡 **Complexity: O(2^n)** — every extra stack DOUBLES the work!")
        
        moves_flat = r_hanoi["output"]
        rows = []
        site_names = {0: "Site A", 1: "Site B", 2: "Site C"}
        # Show first 20 moves
        limit = min(20, len(moves_flat) // 2)
        for i in range(limit):
            f_site = moves_flat[i * 2]
            t_site = moves_flat[i * 2 + 1]
            rows.append({
                "Move #": i + 1,
                "From Site": site_names.get(f_site, f"Site {f_site}"),
                "To Site": site_names.get(t_site, f"Site {t_site}")
            })
            
        if rows:
            st.markdown("#### First 20 Moves")
            st.dataframe(pd.DataFrame(rows), use_container_width=True, hide_index=True)

    # ── Section B: Sensor Cascade Predictor (Fibonacci) ───────
    st.divider()
    st.subheader("📡 Sensor Cascade Predictor")
    st.caption("How many sensors trigger after n cascade steps?")
    
    fib_n = st.slider("Cascade steps", 1, 35, 15, key="fib_n")
    if st.button("📡 Predict Cascade", use_container_width=True):
        r_naive = bridge.fibonacci_naive(fib_n)
        r_memo  = bridge.fibonacci_memo(fib_n)
        
        ans_naive = r_naive["output"][0] if r_naive["output"] else 0
        ans_memo  = r_memo["output"][0] if r_memo["output"] else 0
        
        speedup = r_naive["steps"] // max(1, r_memo["steps"])
        
        c1, c2, c3 = st.columns(3)
        c1.metric("Predicted Sensors", ans_memo)
        c2.metric("Naive Steps", f"{r_naive['steps']:,}")
        c3.metric("Memoized Steps", f"{r_memo['steps']:,}")
        
        st.success(f"🏆 Memoization is **{speedup:,}x** faster!")
        
        fig_fib = go.Figure(go.Bar(
            x=["Naive (O(2^n))", "Memoized (O(n))"],
            y=[r_naive["steps"], r_memo["steps"]],
            text=[r_naive["steps"], r_memo["steps"]],
            textposition="auto",
            marker_color=["#EF553B", "#00CC96"]
        ))
        fig_fib.update_layout(
            title="Steps Comparison (Log Scale)",
            yaxis_type="log",
            height=300, 
            margin=dict(t=40, b=20),
            paper_bgcolor="rgba(0,0,0,0)",
            plot_bgcolor="rgba(0,0,0,0)",
            font=dict(color="white")
        )
        st.plotly_chart(fig_fib, use_container_width=True)

    # ── Section C: Report Generation Optimizer (Matrix Chain) ──
    st.divider()
    st.subheader("📊 Report Generation Optimizer")
    st.caption("Find the cheapest order to combine data tables for the dashboard")
    
    dims_input = st.text_input("Table dimensions (n+1 values)", "1,2,3,4")
    if st.button("📊 Optimize Order", use_container_width=True):
        try:
            dims = [int(x.strip()) for x in dims_input.split(",") if x.strip()]
            if len(dims) < 2:
                st.error("❌ Invalid! Minimum 2 dimensions needed (for 1 matrix).")
            else:
                n_mat = len(dims) - 1
                r_mcm = bridge.matrix_chain_order(dims, n_mat)
                
                status = r_mcm["status"]
                if status == "TOO_LARGE":
                    st.warning("⚠️ Dimensions array is too large for the allocated buffer.")
                elif status == "INVALID_INPUT":
                    st.error("❌ Invalid input dimensions.")
                elif status == "SUCCESS":
                    min_cost = r_mcm["output"][0]
                    flat_table = r_mcm["output"][1:]
                    
                    st.success(f"✅ Minimum scalar multiplications needed: **{min_cost}**")
                    st.caption(f"Steps: {r_mcm['steps']:,} | Time: {r_mcm['time_ms']:.4f} ms | `O(n³)`")
                    
                    # Reshape into n x n matrix
                    dp_table = []
                    for i in range(n_mat):
                        row = flat_table[i * n_mat : (i + 1) * n_mat]
                        # Replace 0s with None for Plotly heatmap? Or leave 0.
                        dp_table.append(row)
                        
                    fig_mcm = go.Figure(go.Heatmap(
                        z=dp_table,
                        colorscale="Viridis",
                        showscale=True,
                        text=dp_table,
                        texttemplate="%{text}",
                    ))
                    fig_mcm.update_layout(
                        title="DP Table — min cost to combine tables i..j",
                        height=400,
                        margin=dict(t=40, b=20),
                        paper_bgcolor="rgba(0,0,0,0)",
                        plot_bgcolor="rgba(0,0,0,0)",
                        font=dict(color="white")
                    )
                    st.plotly_chart(fig_mcm, use_container_width=True)
                else:
                    st.error(f"Status: {status}")
        except ValueError:
            st.error("❌ Parse error — sirf integers allowed hain!")
