import streamlit as st
import pandas as pd
import numpy as np
import plotly.graph_objects as go
import plotly.express as px
from datetime import datetime, timedelta

# ---------------------------------------------------------
# 1. Page Configuration
# ---------------------------------------------------------
st.set_page_config(
    page_title="Smart Classroom Analytics",
    page_icon="🎓",
    layout="wide"
)

# ---------------------------------------------------------
# 2. Simulated Data Generator (Mock Telemetry)
# ---------------------------------------------------------
def generate_mock_data(periods=30):
    """Generates simulated classroom sensor telemetry over the last 30 minutes."""
    now = datetime.now()
    timestamps = [now - timedelta(minutes=i) for i in range(periods)][::-1]
    
    np.random.seed(int(now.timestamp()) % 100)
    data = {
        "Timestamp": timestamps,
        "Temperature (°C)": np.round(np.random.normal(21.5, 0.8, periods), 1),
        "Humidity (%)": np.round(np.random.normal(48.0, 2.5, periods), 1),
        "Light (Lux)": np.round(np.random.normal(420, 35, periods), 0),
        "Noise (dB)": np.round(np.random.normal(52.0, 6.0, periods), 1),
        "Occupancy": np.random.randint(24, 32, periods)
    }
    return pd.DataFrame(data)

# ---------------------------------------------------------
# 3. Sidebar Controls
# ---------------------------------------------------------
st.sidebar.title("🎓 Classroom Control")
selected_room = st.sidebar.selectbox(
    "Select Classroom",
    ["Room A-101 (Engineering)", "Room B-204 (CS Lab)", "Amphitheater C"]
)

st.sidebar.markdown("---")
st.sidebar.info("🟡 **Mode:** Simulated Telemetry\n\n*(Waiting for physical PCB & camera integration)*")

if st.sidebar.button("🔄 Refresh Telemetry"):
    st.rerun()

# ---------------------------------------------------------
# 4. Main Dashboard Header
# ---------------------------------------------------------
st.title(f"📊 {selected_room} — Live Monitoring")
st.markdown("Real-time environmental conditions and student occupancy overview.")

df = generate_mock_data()
latest = df.iloc[-1]
previous = df.iloc[-2]

# ---------------------------------------------------------
# 5. Live KPI Metric Cards
# ---------------------------------------------------------
col1, col2, col3, col4, col5 = st.columns(5)

with col1:
    st.metric(
        label="🌡️ Temperature",
        value=f"{latest['Temperature (°C)']} °C",
        delta=f"{round(latest['Temperature (°C)'] - previous['Temperature (°C)'], 1)} °C"
    )

with col2:
    st.metric(
        label="💧 Humidity",
        value=f"{latest['Humidity (%)']} %",
        delta=f"{round(latest['Humidity (%)'] - previous['Humidity (%)'], 1)} %"
    )

with col3:
    st.metric(
        label="💡 Light Intensity",
        value=f"{int(latest['Light (Lux)'])} Lux",
        delta=f"{int(latest['Light (Lux)'] - previous['Light (Lux)'])} Lux"
    )

with col4:
    st.metric(
        label="🔊 Noise Level",
        value=f"{latest['Noise (dB)']} dB",
        delta=f"{round(latest['Noise (dB)'] - previous['Noise (dB)'], 1)} dB",
        delta_color="inverse"
    )

with col5:
    st.metric(
        label="👥 Occupancy",
        value=f"{int(latest['Occupancy'])} Students",
        delta=f"{int(latest['Occupancy'] - previous['Occupancy'])}"
    )

st.markdown("---")

# ---------------------------------------------------------
# 6. Interactive Visualizations (Plotly)
# ---------------------------------------------------------
chart_col1, chart_col2 = st.columns([1, 2])

with chart_col1:
    st.subheader("🎯 Thermal Comfort Gauge")
    fig_gauge = go.Figure(go.Indicator(
        mode="gauge+number",
        value=latest["Temperature (°C)"],
        title={"text": "Room Temperature (°C)"},
        gauge={
            "axis": {"range": [10, 35]},
            "bar": {"color": "#2ecc71"},
            "steps": [
                {"range": [10, 18], "color": "#3498db"},
                {"range": [18, 25], "color": "#2ecc71"},
                {"range": [25, 35], "color": "#e74c3c"}
            ],
            "threshold": {
                "line": {"color": "white", "width": 3},
                "thickness": 0.75,
                "value": 24
            }
        }
    ))
    fig_gauge.update_layout(height=320, margin=dict(l=20, r=20, t=50, b=20))
    st.plotly_chart(fig_gauge, use_container_width=True)

with chart_col2:
    st.subheader("📈 Real-Time Environmental Trends (Last 30 Min)")
    fig_line = px.line(
        df,
        x="Timestamp",
        y=["Temperature (°C)", "Noise (dB)"],
        markers=True
    )
    fig_line.update_layout(
        height=320,
        xaxis_title="Time",
        yaxis_title="Value",
        legend_title="Metrics",
        margin=dict(l=20, r=20, t=30, b=20)
    )
    st.plotly_chart(fig_line, use_container_width=True)

# ---------------------------------------------------------
# 7. Recent Data Stream Table (Data Analyst View)
# ---------------------------------------------------------
st.subheader("📋 Recent Telemetry Log")
st.dataframe(df.tail(10).sort_values(by="Timestamp", ascending=False), use_container_width=True)