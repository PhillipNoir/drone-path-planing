import pandas as pd
import matplotlib.pyplot as plt
import os

# ==============================================================================
# VISUAL CONFIGURATION AND FILES
# ==============================================================================
# Hexadecimal colors Cyberpunk/Neon style
SYSTEMS = {
    "System 1 (Orthogonal)": {"file": "output_sys1_l5.csv", "color": "#00FFFF"}, # Cyan Neon
    "System 2 (Angular)":   {"file": "output_sys2_l5.csv", "color": "#FF00FF"}, # Magenta Neon
    "System 3 (Hybrid)":   {"file": "output_sys3_l5.csv", "color": "#39FF14"}  # Neon Green
}

# Directory where the C++ program leaves the CSV (assuming we run from the root)
BUILD_DIR = "build"
OUTPUT_IMG = f"{BUILD_DIR}/drone_paths_neon.png"

def plot_neon_segment(ax, x1, y1, x2, y2, color):
    """Draw a single line applying layers to create a neon glow effect."""
    # Outer glow layers (thicker, more transparent)
    ax.plot([x1, x2], [y1, y2], color=color, linewidth=7, alpha=0.05, solid_capstyle='round')
    ax.plot([x1, x2], [y1, y2], color=color, linewidth=5, alpha=0.15, solid_capstyle='round')
    ax.plot([x1, x2], [y1, y2], color=color, linewidth=3, alpha=0.40, solid_capstyle='round')
    # Solid bright core (white or almost white)
    ax.plot([x1, x2], [y1, y2], color="#FFFFFF", linewidth=0.8, alpha=0.9, solid_capstyle='round')

def main():
    # 1. Prepare the canvas with a dark background
    plt.style.use('dark_background')
    fig, ax = plt.subplots(figsize=(14, 14), dpi=300) # High resolution for the final PNG
    
    # Near-pure black background color
    bg_color = '#06060A'
    ax.set_facecolor(bg_color)
    fig.patch.set_facecolor(bg_color)
    
    # 2. Setup 100x100 grid
    ax.set_xlim(0, 100)
    ax.set_ylim(0, 100)
    
    # Faint radar-like grid
    ax.grid(color='#1A1A2E', linestyle='-', linewidth=1, alpha=0.8)
    
    # 3. Read and draw each system
    print("Starting path rendering...")
    
    for name, config in SYSTEMS.items():
        filepath = os.path.join(BUILD_DIR, config['file'])
        
        if not os.path.exists(filepath):
            print(f"[ ERROR ] File not found: {filepath}. Make sure you have run the C++ tests first.")
            continue
            
        print(f"[ OK ] Processing {name}...")
        df = pd.read_csv(filepath)
        
        # Trick for the legend: we draw an invisible normal line for Matplotlib to register it
        ax.plot([], [], color=config['color'], label=f"{name} ({len(df)} segments)", linewidth=2)
        
        # Draw each segment with the neon effect
        for _, row in df.iterrows():
            plot_neon_segment(ax, row['x1'], row['y1'], row['x2'], row['y2'], config['color'])

    # 4. Final aesthetics (Titles, Legends and Borders)
    ax.set_title("COVERAGE ANALYSIS: L-SYSTEMS (Level 5)", 
                 color='white', fontsize=22, fontweight='bold', pad=25)
    
    ax.set_xlabel("X Coordinate", color='#4A4A6A', fontsize=14, labelpad=10)
    ax.set_ylabel("Y Coordinate", color='#4A4A6A', fontsize=14, labelpad=10)
    
    # Color of the numbers on the axes
    ax.tick_params(axis='both', colors='#4A4A6A', labelsize=10)
    
    # Color of the square border
    for spine in ax.spines.values():
        spine.set_edgecolor('#1A1A2E')
        spine.set_linewidth(2)

    # Floating legend with dark style
    legend = ax.legend(loc='upper right', facecolor='#0A0A15', edgecolor='#1A1A2E', 
                       fontsize=12, framealpha=0.9, borderpad=1.5)
    for text in legend.get_texts():
        text.set_color('#E0E0E0')

    # 5. Export image
    plt.savefig(OUTPUT_IMG, bbox_inches='tight', facecolor=fig.get_facecolor())
    print(f"\nSuccess! Graph generated with photographic quality at: {OUTPUT_IMG}")

if __name__ == "__main__":
    main()