# AI generated python script to visualize the LIDAR measurement output. 
import re
import numpy as np
import matplotlib.pyplot as plt

def parse_rplidar_log(filepath):
    with open(filepath, "r") as f:
        text = f.read()

    # Match lines of format: i = <idx> <b0> <b1> <b2> <b3> <b4>
    pattern = re.compile(
        r"i\s*=\s*(\d+)\s+([0-9a-fA-F]+)\s+([0-9a-fA-F]+)\s+([0-9a-fA-F]+)\s+([0-9a-fA-F]+)\s+([0-9a-fA-F]+)"
    )

    angles_deg = []
    distances_mm = []
    qualities = []

    for _, b0_s, b1_s, b2_s, b3_s, b4_s in pattern.findall(text):
        b0, b1, b2, b3, b4 = [int(x, 16) for x in (b0_s, b1_s, b2_s, b3_s, b4_s)]

        # Decode 5-byte Standard SCAN packet (RPLIDAR Protocol Figure 4-4 & 4-5)
        s_bit = b0 & 0x01
        s_inv = (b0 >> 1) & 0x01
        quality = (b0 >> 2) & 0x3F
        c_bit = b1 & 0x01

        angle_q6 = (b2 << 7) | (b1 >> 1)
        angle_deg = angle_q6 / 64.0

        distance_q2 = (b4 << 8) | b3
        distance_mm = distance_q2 / 4.0

        # Verify packet check bits (C == 1, S != ~S) and discard invalid 0-distance points
        if c_bit == 1 and (s_bit != s_inv) and distance_mm > 0:
            angles_deg.append(angle_deg)
            distances_mm.append(distance_mm)
            qualities.append(quality)

    return np.array(angles_deg), np.array(distances_mm), np.array(qualities)

def plot_lidar_2d(angles_deg, distances_mm, qualities):
    theta_rad = np.deg2rad(angles_deg)
    dist_m = distances_mm / 1000.0

    # Clockwise angle convention: 0 deg = +Y (Forward), 90 deg = +X (Right)
    x_m = dist_m * np.sin(theta_rad)
    y_m = dist_m * np.cos(theta_rad)

    fig, axes = plt.subplots(1, 2, figsize=(13, 6), dpi=150)

    # 1. 2D Cartesian Top-Down Map
    ax = axes[0]
    sc = ax.scatter(x_m, y_m, c=dist_m, cmap="viridis", s=28, edgecolors="black", linewidths=0.3, zorder=3)
    ax.scatter([0], [0], color="red", marker="^", s=110, label="RPLIDAR A1 (0,0)", zorder=5)
    ax.annotate("", xy=(0, 0.55), xytext=(0, 0),
                arrowprops=dict(arrowstyle="->", color="red", lw=1.8), zorder=4)
    ax.text(0.06, 0.52, "0° Heading", color="red", fontsize=9, fontweight="bold")

    max_r = np.ceil(dist_m.max())
    for r in np.arange(1.0, max_r + 1.0, 1.0):
        circle = plt.Circle((0, 0), r, color="gray", fill=False, linestyle="--", linewidth=0.7, alpha=0.5)
        ax.add_patch(circle)
        ax.text(r * np.sin(np.deg2rad(45)), r * np.cos(np.deg2rad(45)), f"{r:.0f} m",
                fontsize=8, color="gray", alpha=0.8)

    ax.axhline(0, color="lightgray", lw=0.8, zorder=1)
    ax.axvline(0, color="lightgray", lw=0.8, zorder=1)
    ax.set_aspect("equal", adjustable="box")
    ax.set_xlim(-max_r - 0.2, max_r + 0.2)
    ax.set_ylim(-max_r - 0.2, max_r + 0.2)
    ax.set_xlabel("X (meters) — Right (+90°)")
    ax.set_ylabel("Y (meters) — Forward (0°)")
    ax.set_title("2D Cartesian Scan Map (Top-Down View)", fontweight="bold")
    ax.legend(loc="lower right")
    plt.colorbar(sc, ax=ax, shrink=0.82, pad=0.03, label="Distance (m)")

    # 2. Polar Scan View
    axes[1].remove()
    ax_pol = fig.add_subplot(122, polar=True)
    ax_pol.set_theta_zero_location("N")   # 0° at top
    ax_pol.set_theta_direction(-1)        # Clockwise rotation
    sc_pol = ax_pol.scatter(theta_rad, dist_m, c=qualities, cmap="plasma", s=28, edgecolors="black", linewidths=0.3)
    ax_pol.set_rmax(max_r + 0.2)
    ax_pol.set_title("Polar Scan View (Clockwise 0°–360°)", fontweight="bold", pad=15)
    plt.colorbar(sc_pol, ax=ax_pol, shrink=0.82, pad=0.08, label="Signal Quality (0–63)")

    plt.tight_layout()
    plt.show()

if __name__ == "__main__":
    angles, distances, quals = parse_rplidar_log("Printf_Lidar.txt")
    print(f"Decoded {len(distances)} valid scan points.")
    plot_lidar_2d(angles, distances, quals)