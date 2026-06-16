import streamlit as st
import sys
import os
sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))
import bridge
import data_store as ds
import time
from datetime import datetime
import plotly.graph_objects as go
# ──────────────────────────────────────────────────────────────
# Page config aur sidebar nav hide
# ──────────────────────────────────────────────────────────────
st.set_page_config(page_title="Citizen Portal", page_icon="👤", layout="wide")
st.markdown(
    "<style>[data-testid='stSidebarNav'] {display: none;}</style>",
    unsafe_allow_html=True,
)

# ──────────────────────────────────────────────────────────────
# Guard: agar login nahi kiya toh wapas login page pe bhejo
# ──────────────────────────────────────────────────────────────
if st.session_state.get("role") != "citizen":
    st.warning("⚠️ Please login first to access the Citizen Portal.")
    if st.button("🏠 Go to Login"):
        st.switch_page("app.py")
    st.stop()

# ──────────────────────────────────────────────────────────────
# Sidebar — user info aur logout button
# ──────────────────────────────────────────────────────────────
with st.sidebar:
    st.write(f"👤 Logged in as: **{st.session_state.user_name}**")
    st.write("Role: Citizen")
    st.divider()
    if st.button("🚪 Logout", use_container_width=True):
        st.session_state.role = None
        st.session_state.user_name = ""
        st.switch_page("app.py")

# ──────────────────────────────────────────────────────────────
# Main title
# ──────────────────────────────────────────────────────────────
st.title("👤 Citizen Portal")
st.caption(f"Welcome, {st.session_state.user_name}! Apni complaints file karo ya track karo.")

tabs = st.tabs(["📝 Report a Problem", "🔍 Track My Complaints", "📢 Announcements"])


# ==============================================================
# TAB 1: Report a Problem
# Naya complaint file karo — operator priority queue mein add hoga
# ==============================================================
with tabs[0]:
    st.subheader("📝 Report a New Complaint")

    # City graph load karo — location chooser ke liye
    city_graph = ds.load_json("city_graph.json")

    with st.form("complaint_form"):
        category = st.selectbox(
            "Category",
            ["Road", "Water", "Electricity", "Garbage", "Other"]
        )
        description = st.text_area("Describe the problem", placeholder="e.g. Large pothole near the main market...")
        location_node = st.selectbox(
            "Your Location (nearest city node)",
            options=list(range(city_graph["num_nodes"])),
            format_func=lambda i: city_graph["node_names"][i]
        )
        urgency = st.slider("Urgency (1 = low, 10 = emergency)", min_value=1, max_value=10, value=5)
        submit = st.form_submit_button("🚨 Submit Complaint", use_container_width=True)

    if submit:
        if not description.strip():
            st.error("❌ Problem description empty hai — kuch toh likho!")
        else:
            # Complaints load karo, nayi entry add karo, save karo
            complaints = ds.load_json("complaints.json")
            new_id = ds.get_next_id(complaints)
            new_complaint = {
                "id":            new_id,
                "citizen_name":  st.session_state.user_name,
                "category":      category,
                "description":   description,
                "location_node": location_node,
                "urgency":       urgency,
                "timestamp":     int(time.time()),
                "status":        "Pending",
            }
            complaints.append(new_complaint)
            ds.save_json("complaints.json", complaints)

            st.success(
                f"✅ Complaint **#{new_id}** submitted successfully! "
                "Our operators will respond based on urgency priority."
            )
            st.balloons()

    # What happens next — algorithm education
    st.info(
        "**What happens next?**\n"
        "- Your complaint is added to the operator's priority queue "
        "(sorted by urgency using **Heap Sort**)\n"
        "- Operators use **Dijkstra's algorithm** to find the fastest "
        "route to your location from City Hall"
    )


# ==============================================================
# TAB 2: Track My Complaints
# ID se search karo (Linear Search) ya apni saari complaints dekho
# ==============================================================
with tabs[1]:
    st.subheader("🔍 Track Your Complaints")

    # ── Search by ID ─────────────────────────────────────────
    st.write("**Search by Complaint ID:**")
    col1, col2 = st.columns([3, 1])
    search_id  = col1.number_input("Complaint ID", min_value=1, step=1, value=1, key="search_id_input")
    search_btn = col2.button("🔍 Search", use_container_width=True)

    if search_btn:
        complaints = ds.load_json("complaints.json")
        ids = [c["id"] for c in complaints]

        # Linear search — IDs may not be sorted (naye complaints baad mein add hote hain)
        result = bridge.linear_search(ids, int(search_id))

        if result["status"] == "FOUND":
            idx = result["output"][0]
            c   = complaints[idx]

            # Complaint card
            status_color = "#00CC96" if c["status"] == "Resolved" else "#FFA15A"
            st.markdown(
                f"<div style='border:1px solid {status_color}; border-radius:8px; padding:16px; margin-bottom:12px;'>"
                f"<h3 style='color:{status_color};'>Complaint #{c['id']} — {c['status']}</h3>"
                f"<b>Category:</b> {c['category']}<br>"
                f"<b>Description:</b> {c['description']}<br>"
                f"<b>Location:</b> Node {c['location_node']}<br>"
                f"<b>Urgency:</b> {c['urgency']}/10<br>"
                f"<b>Filed by:</b> {c['citizen_name']}<br>"
                f"<b>Submitted:</b> {datetime.fromtimestamp(c['timestamp']).strftime('%d %b %Y, %I:%M %p')}"
                f"</div>",
                unsafe_allow_html=True,
            )
            st.caption(
                f"🔎 Found in **{result['steps']}** step(s) using Linear Search "
                f"({result['big_o']}) | Time: {result['time_ms']:.4f} ms"
            )
        else:
            st.error(f"❌ No complaint found with ID **#{search_id}**")

        # ── Bonus: Search Speed Showdown ─────────────────────────
        st.divider()
        st.subheader("⚡ Search Speed Showdown")
        st.caption("Same search, 4 different algorithms")
        
        sorted_ids = sorted([c["id"] for c in complaints])
        
        r_lin   = bridge.linear_search(ids, int(search_id))
        r_sen   = bridge.linear_search_sentinel(ids, int(search_id))
        r_bin_i = bridge.binary_search_iterative(sorted_ids, int(search_id))
        r_bin_r = bridge.binary_search_recursive(sorted_ids, int(search_id))
        
        fig_search = go.Figure(go.Bar(
            x=["Linear", "Linear (Sentinel)", "Binary (Iter)", "Binary (Rec)"],
            y=[r_lin["steps"], r_sen["steps"], r_bin_i["steps"], r_bin_r["steps"]],
            text=[r_lin["steps"], r_sen["steps"], r_bin_i["steps"], r_bin_r["steps"]],
            textposition='auto',
            marker_color=['#FFA15A', '#FF97FF', '#00CC96', '#00A08B']
        ))
        fig_search.update_layout(
            height=300, 
            margin=dict(t=20, b=20),
            paper_bgcolor="rgba(0,0,0,0)", 
            plot_bgcolor="rgba(0,0,0,0)",
            font=dict(color="white")
        )
        st.plotly_chart(fig_search, use_container_width=True)
        st.info("💡 Binary search needs SORTED data — IDs sorted by binary search internally for this demo!")

    st.divider()

    # ── All MY complaints ─────────────────────────────────────
    st.subheader("📋 All My Complaints")
    all_complaints = ds.load_json("complaints.json")
    my_complaints  = [c for c in all_complaints if c["citizen_name"] == st.session_state.user_name]

    if not my_complaints:
        st.info("You haven't filed any complaints yet. Go to **Report a Problem** to file one!")
    else:
        import pandas as pd
        rows = [
            {
                "ID":          c["id"],
                "Category":    c["category"],
                "Description": c["description"][:60] + ("…" if len(c["description"]) > 60 else ""),
                "Urgency":     c["urgency"],
                "Status":      c["status"],
                "Date Filed":  datetime.fromtimestamp(c["timestamp"]).strftime("%d %b %Y"),
            }
            for c in my_complaints
        ]
        st.dataframe(pd.DataFrame(rows), use_container_width=True, hide_index=True)


# ==============================================================
# TAB 3: Announcements
# Quick Sort se priority ke hisaab se sort karke dikhao
# ==============================================================
with tabs[2]:
    st.subheader("📢 City Announcements")
    st.caption("Highest-priority announcements pehle dikhenge (sorted by Quick Sort)")

    announcements = ds.load_json("announcements.json")

    if not announcements:
        st.info("Abhi koi announcements nahi hain.")
    else:
        # Quick Sort call — sirf priority list sort karte hain for algorithm demo
        priorities = [a["priority"] for a in announcements]
        qs_result  = bridge.quick_sort(priorities)

        st.caption(
            f"⚡ Sorted {len(announcements)} announcements in "
            f"**{qs_result['steps']}** steps using **Quick Sort** "
            f"({qs_result['big_o']}) | Time: {qs_result['time_ms']:.4f} ms"
        )

        # Python sort descending — highest priority first
        sorted_ann = sorted(announcements, key=lambda a: a["priority"], reverse=True)

        for ann in sorted_ann:
            p = ann["priority"]
            # Priority badge — colour coding
            if p >= 7:
                badge = "🔴 **High Priority**"
            elif p >= 4:
                badge = "🟡 **Medium Priority**"
            else:
                badge = "🟢 **Low Priority**"

            with st.expander(f"{badge} — {ann['title']}  *(Priority: {p}/10)*"):
                st.write(f"📅 **Date:** {ann['date']}")
                st.write(ann["content"])

        # ── Bonus: Sorting Algorithm Race ────────────────────────
        st.divider()
        st.subheader("🏁 Sorting Algorithm Race")
        st.caption("All 7 sorts racing on the same priority list")
        
        # Priorities list already exists from above
        r_bub = bridge.bubble_sort(priorities.copy())
        r_ins = bridge.insertion_sort(priorities.copy())
        r_sel = bridge.selection_sort(priorities.copy())
        r_cou = bridge.counting_sort(priorities.copy())
        r_mer = bridge.merge_sort(priorities.copy())
        r_qui = bridge.quick_sort(priorities.copy())
        r_hea = bridge.heap_sort(priorities.copy())
        
        sort_names = ["Bubble", "Insertion", "Selection", "Counting", "Merge", "Quick", "Heap"]
        sort_steps = [r_bub["steps"], r_ins["steps"], r_sel["steps"], r_cou["steps"], r_mer["steps"], r_qui["steps"], r_hea["steps"]]
        
        winner = sort_names[sort_steps.index(min(sort_steps))]
        
        fig_sort = go.Figure(go.Bar(
            x=sort_names,
            y=sort_steps,
            text=sort_steps,
            textposition='auto',
            marker_color='#636EFA'
        ))
        fig_sort.update_layout(
            height=300, 
            margin=dict(t=20, b=20),
            paper_bgcolor="rgba(0,0,0,0)", 
            plot_bgcolor="rgba(0,0,0,0)",
            font=dict(color="white")
        )
        st.plotly_chart(fig_sort, use_container_width=True)
        st.success(f"🏆 Fewest steps: **{winner}**")
