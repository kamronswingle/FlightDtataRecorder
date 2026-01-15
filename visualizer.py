import pandas as pd
import matplotlib.pyplot as plt
import sys
import numpy as np
import os
from matplotlib.gridspec import GridSpec

def create_flight_visualization(csv_file, output_dir="visualizations"):
    # Create output directory if it doesn't exist
    os.makedirs(output_dir, exist_ok=True)
    
    print(f"Loading flight data from {csv_file}...")
    
    # Read CSV
    try:
        df = pd.read_csv(csv_file)
    except Exception as e:
        print(f"Error reading CSV: {e}")
        return
    
    print(f"Loaded {len(df)} data points")
    
    # Convert timestamp to minutes
    df['time_minutes'] = df['timestamp'] / 60.0
    
    # Create figure with subplots
    fig = plt.figure(figsize=(16, 12))
    gs = GridSpec(3, 2, figure=fig, hspace=0.3, wspace=0.3)
    
    # 1. Altitude Profile
    ax1 = fig.add_subplot(gs[0, :])
    ax1.plot(df['time_minutes'], df['altitude'], 'b-', linewidth=2)
    ax1.fill_between(df['time_minutes'], df['altitude'], alpha=0.3)
    ax1.set_xlabel('Time (minutes)', fontsize=12)
    ax1.set_ylabel('Altitude (ft)', fontsize=12)
    ax1.set_title('Altitude Profile', fontsize=14, fontweight='bold')
    ax1.grid(True, alpha=0.3)
    ax1.set_ylim(bottom=0)
    
    # 2. Speed Profile
    ax2 = fig.add_subplot(gs[1, 0])
    ax2.plot(df['time_minutes'], df['airspeed'], 'r-', label='Airspeed', linewidth=2)
    ax2.plot(df['time_minutes'], df['groundspeed'], 'g--', label='Groundspeed', linewidth=2)
    ax2.set_xlabel('Time (minutes)', fontsize=12)
    ax2.set_ylabel('Speed (kts)', fontsize=12)
    ax2.set_title('Speed Profile', fontsize=14, fontweight='bold')
    ax2.legend()
    ax2.grid(True, alpha=0.3)
    
    # 3. Vertical Speed
    ax3 = fig.add_subplot(gs[1, 1])
    colors = ['red' if vs < 0 else 'green' for vs in df['vertical_speed']]
    ax3.bar(df['time_minutes'], df['vertical_speed'], width=0.05, color=colors, alpha=0.6)
    ax3.axhline(y=0, color='black', linestyle='-', linewidth=0.5)
    ax3.set_xlabel('Time (minutes)', fontsize=12)
    ax3.set_ylabel('Vertical Speed (fpm)', fontsize=12)
    ax3.set_title('Vertical Speed', fontsize=14, fontweight='bold')
    ax3.grid(True, alpha=0.3)
    
    # 4. Engine Parameters
    ax4 = fig.add_subplot(gs[2, 0])
    ax4.plot(df['time_minutes'], df['engine_RPM'], 'purple', linewidth=2)
    ax4.set_xlabel('Time (minutes)', fontsize=12)
    ax4.set_ylabel('Engine RPM (%)', fontsize=12)
    ax4.set_title('Engine RPM', fontsize=14, fontweight='bold')
    ax4.grid(True, alpha=0.3)
    ax4.set_ylim(0, 100)
    
    # 5. Fuel Flow
    ax5 = fig.add_subplot(gs[2, 1])
    ax5.plot(df['time_minutes'], df['fuel_flow'], 'orange', linewidth=2)
    ax5.fill_between(df['time_minutes'], df['fuel_flow'], alpha=0.3, color='orange')
    ax5.set_xlabel('Time (minutes)', fontsize=12)
    ax5.set_ylabel('Fuel Flow (lbs/hr)', fontsize=12)
    ax5.set_title('Fuel Flow Rate', fontsize=14, fontweight='bold')
    ax5.grid(True, alpha=0.3)
    
    # Add overall title
    fig.suptitle('Flight Data Recorder Analysis', fontsize=16, fontweight='bold', y=0.995)
    
    # Save figure
    output_file = os.path.join(output_dir, "flight_analysis_overview.png")
    plt.savefig(output_file, dpi=300, bbox_inches='tight')
    print(f"Done! Saved overview chart: {output_file}")
    plt.close()
    
    # Create separate detailed charts
    create_3d_flight_path(df, output_dir)
    create_attitude_chart(df, output_dir)
    create_phase_detection_chart(df, output_dir)
    
    print(f"\nDone! All visualizations created successfully in '{output_dir}/' folder!")

def create_3d_flight_path(df, output_dir):
    """
    Creates a 3D flight path visualization
    """
    from mpl_toolkits.mplot3d import Axes3D
    
    fig = plt.figure(figsize=(14, 10))
    ax = fig.add_subplot(111, projection='3d')
    
    # Create color gradient based on altitude
    colors = plt.cm.viridis(df['altitude'] / df['altitude'].max())
    
    # Plot 3D path with line
    ax.plot(df['longitude'], df['latitude'], df['altitude'], 'b-', linewidth=2, alpha=0.8)
    
    # Add scatter points for color gradient
    ax.scatter(df['longitude'], df['latitude'], df['altitude'], c=colors, s=5, alpha=0.8)
    
    # Mark start and end
    ax.scatter(df['longitude'].iloc[0], df['latitude'].iloc[0], df['altitude'].iloc[0], c='green', s=400, marker='o', label='Start (Takeoff)', 
        edgecolors='black', linewidths=3, zorder=10)
    ax.scatter(df['longitude'].iloc[-1], df['latitude'].iloc[-1], df['altitude'].iloc[-1], c='red', s=400, marker='X', label='End (Landing/Impact)', 
        edgecolors='black', linewidths=3, zorder=10)
    
    ax.set_xlabel('Longitude (W)', fontsize=12, labelpad=10)
    ax.set_ylabel('Latitude (N)', fontsize=12, labelpad=10)
    ax.set_zlabel('Altitude (ft)', fontsize=12, labelpad=10)
    ax.set_title('3D Flight Path', fontsize=14, fontweight='bold', pad=20)
    ax.legend(loc='upper left', fontsize=11, frameon=True, markerscale=0.6)
    
    # Calculate ranges for aspect ratio
    x_range = df['longitude'].max() - df['longitude'].min()
    y_range = df['latitude'].max() - df['latitude'].min()
    z_range = df['altitude'].max() - df['altitude'].min()
    
    # Prevent division by zero for very short flights
    if x_range == 0:
        x_range = 0.1
    if y_range == 0:
        y_range = 0.1
    if z_range == 0:
        z_range = 100
    
    # Set aspect ratio to emphasize horizontal distance
    # This makes the flight path look more "flown" and less vertical
    scale_factor = 30
    ax.set_box_aspect([x_range * scale_factor, y_range * scale_factor * 7, z_range / 400])
    
    # elev = elevation angle (how high you're looking from)
    # azim = azimuth angle (horizontal rotation)
    ax.view_init(elev=15, azim=230)  # Side-ish view, good for seeing profile
    
    # Add grid for better depth perception
    ax.grid(True, alpha=0.3, linestyle='--')
    
    # Make the panes slightly transparent
    ax.xaxis.pane.fill = False
    ax.yaxis.pane.fill = False
    ax.zaxis.pane.fill = False
    ax.xaxis.pane.set_edgecolor('gray')
    ax.yaxis.pane.set_edgecolor('gray')
    ax.zaxis.pane.set_edgecolor('gray')
    ax.xaxis.pane.set_alpha(0.1)
    ax.yaxis.pane.set_alpha(0.1)
    ax.zaxis.pane.set_alpha(0.1)
    
    output_file = os.path.join(output_dir, "flight_analysis_3d_path.png")
    plt.savefig(output_file, dpi=300, bbox_inches='tight')
    print(f"✓ Saved 3D flight path: {output_file}")
    plt.close()

def create_attitude_chart(df, output_dir):
    """
    Creates aircraft attitude (pitch and roll) visualization
    """
    fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(14, 8))
    
    # Pitch
    ax1.plot(df['time_minutes'], df['pitch'], 'b-', linewidth=2)
    ax1.fill_between(df['time_minutes'], df['pitch'], alpha=0.3)
    ax1.axhline(y=0, color='black', linestyle='--', linewidth=1)
    ax1.set_ylabel('Pitch (degrees)', fontsize=12)
    ax1.set_title('Aircraft Pitch Angle', fontsize=14, fontweight='bold')
    ax1.grid(True, alpha=0.3)
    
    # Roll
    ax2.plot(df['time_minutes'], df['roll'], 'r-', linewidth=2)
    ax2.fill_between(df['time_minutes'], df['roll'], alpha=0.3, color='red')
    ax2.axhline(y=0, color='black', linestyle='--', linewidth=1)
    ax2.set_xlabel('Time (minutes)', fontsize=12)
    ax2.set_ylabel('Roll (degrees)', fontsize=12)
    ax2.set_title('Aircraft Roll Angle', fontsize=14, fontweight='bold')
    ax2.grid(True, alpha=0.3)
    
    plt.tight_layout()
    
    output_file = os.path.join(output_dir, "flight_analysis_attitude.png")
    plt.savefig(output_file, dpi=300, bbox_inches='tight')
    print(f"Done! Saved attitude chart: {output_file}")
    plt.close()

def create_phase_detection_chart(df, output_dir):
    """
    Creates a chart showing flight phases overlaid on altitude
    """
    fig, ax = plt.subplots(figsize=(16, 8))
    
    # Plot altitude
    ax.plot(df['time_minutes'], df['altitude'], 'b-', linewidth=2, label='Altitude')
    ax.fill_between(df['time_minutes'], df['altitude'], alpha=0.2)
    
    # Detect and mark phases based on altitude and vertical speed
    phases = []
    current_phase = None
    phase_start = 0
    
    for i in range(len(df)):
        alt = df['altitude'].iloc[i]
        vs = df['vertical_speed'].iloc[i]
        time = df['time_minutes'].iloc[i]
        
        # Simple phase detection
        if alt < 50:
            phase = 'Ground'
            color = 'gray'
        elif alt < 1500 and vs > 500:
            phase = 'Takeoff'
            color = 'green'
        elif alt > 1500 and alt < 30000 and vs > 300:
            phase = 'Climb'
            color = 'lightgreen'
        elif alt > 25000 and abs(vs) < 500:
            phase = 'Cruise'
            color = 'blue'
        elif alt > 2000 and vs < -300:
            phase = 'Descent'
            color = 'orange'
        elif alt < 2000 and alt > 50:
            phase = 'Landing'
            color = 'red'
        else:
            phase = 'Transition'
            color = 'yellow'
        
        if phase != current_phase:
            if current_phase is not None:
                phases.append((phase_start, time, current_phase, color))
            current_phase = phase
            phase_start = time
    
    # Add final phase
    if current_phase is not None:
        phases.append((phase_start, df['time_minutes'].iloc[-1], current_phase, color))
    
    # Draw phase backgrounds
    for start, end, phase_name, color in phases:
        ax.axvspan(start, end, alpha=0.2, color=color, label=phase_name)
    
    # Remove duplicate labels
    handles, labels = ax.get_legend_handles_labels()
    by_label = dict(zip(labels, handles))
    ax.legend(by_label.values(), by_label.keys(), loc='upper left')
    
    ax.set_xlabel('Time (minutes)', fontsize=12)
    ax.set_ylabel('Altitude (ft)', fontsize=12)
    ax.set_title('Flight Phases Detection', fontsize=14, fontweight='bold')
    ax.grid(True, alpha=0.3)
    
    output_file = os.path.join(output_dir, "flight_analysis_phases.png")
    plt.savefig(output_file, dpi=300, bbox_inches='tight')
    print(f"Done! Saved phase detection chart: {output_file}")
    plt.close()

def main():
    if len(sys.argv) < 2:
        print("Usage: python visualizer.py <flight_data.csv> [output_directory]")
        sys.exit(1)
    
    csv_file = sys.argv[1]
    output_dir = sys.argv[2] if len(sys.argv) > 2 else "visualizations"
    
    create_flight_visualization(csv_file, output_dir)

if __name__ == "__main__":
    main()