import os
import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
from matplotlib.colors import ListedColormap
from matplotlib.patches import Patch

df = pd.read_csv("./summary.csv")
df['Time_ms'] = df['AvgTime_us'] / 1000
df['FreeCells'] = df['GridSize']**2 * (1 - df['Density'] / 100)
df['PctFreeVisited'] = df['AvgNodesVisited'] / df['FreeCells'] * 100
df['TimePerNode_ns'] = df['AvgTime_us'] * 1000 / df['AvgNodesVisited']

ALGOS = ['BFS', 'Dijkstra', 'A*']
COLORS = {'BFS': '#1f77b4', 'Dijkstra': '#d62728', 'A*': '#2ca02c'}
MARKERS = {'BFS': 'o', 'Dijkstra': 's', 'A*': '^'}
SIZES = [50, 100, 250, 500, 1000]

plt.rcParams.update({
    'font.size': 16, 'axes.titlesize': 20, 'axes.titleweight': 'bold',
    'axes.labelsize': 16, 'legend.fontsize': 14, 'lines.linewidth': 3,
    'lines.markersize': 9, 'axes.spines.top': False, 'axes.spines.right': False,
    'axes.grid': True, 'grid.alpha': 0.3,
})

def line(ax, data, x, y, **kw):
    for a in ALGOS:
        s = data[data['Algorithm'] == a].sort_values(x)
        ax.plot(s[x], s[y], label=a, color=COLORS[a], marker=MARKERS[a], **kw)

def save(fig, name):
    fig.tight_layout()
    fig.savefig(f'{name}.png', dpi=200, bbox_inches='tight', transparent=False)

# grid size vs density vs runtime
fig, axes = plt.subplots(1, 3, figsize=(21, 6), sharex=True)
for ax, n in zip(axes.flat, [50, 250, 1000]):
    line(ax, df[df['GridSize'] == n], 'Density', 'Time_ms')
    ax.set_title(f'{n} × {n}')
for ax in axes: ax.set_xlabel('Obstacle density (%)')
for ax in axes: ax.set_ylabel('Time (ms)')
axes[0].legend()
fig.suptitle('Execution time vs. obstacle density', fontsize=22, fontweight='bold')

#generate tables to show fastest runtime algo per config
tbl = (df.pivot_table(index=['GridSize', 'Density'], columns='Algorithm', values='Time_ms')
         [ALGOS])

def fmt(v):
    return f'{v:.3f}' if v < 1 else f'{v:.2f}' if v < 10 else f'{v:.1f}'

def render_table(sub, title, fname):
    """sub: DataFrame indexed by (GridSize, Density) with one column per algorithm."""
    multi = sub.index.nlevels > 1
    col_labels = (['Grid', 'Density'] if multi else ['Density (%)']) + [f'{a} (ms)' for a in ALGOS]
    rows = []
    for idx, r in sub.iterrows():
        lead = [f'{idx[0]}×{idx[0]}', f'{idx[1]}%'] if multi else [f'{idx}%']
        rows.append(lead + [fmt(r[a]) for a in ALGOS])

    fig, ax = plt.subplots(figsize=(10, 0.55 * (len(rows) + 1) + 1.2))
    ax.axis('off')
    t = ax.table(cellText=rows, colLabels=col_labels, loc='center', cellLoc='center')
    t.auto_set_font_size(False)
    t.set_fontsize(15)
    t.scale(1, 1.8)

    n_lead = len(col_labels) - len(ALGOS)
    for j in range(len(col_labels)):                     
        c = t[0, j]
        c.set_facecolor('#333333')
        c.get_text().set_color('white')
        c.get_text().set_fontweight('bold')
    for i, (_, r) in enumerate(sub.iterrows(), start=1):
        best = r[ALGOS].idxmin()
        for j, a in enumerate(ALGOS):
            if a == best:
                cell = t[i, n_lead + j]
                cell.get_text().set_fontweight('bold')
                cell.set_facecolor('#d5f0d5')
        for j in range(len(col_labels)):
            t[i, j].set_edgecolor('#cccccc')

#     ax.set_title(title, fontsize=20, fontweight='bold', pad=14)

# One table per grid size (best for slides)
# for n in [1000]:
#     render_table(tbl.loc[n], f'Average running time, {n}×{n} grid\n(bold = fastest)',
#                  f'5_table_{n}x{n}.png')

# # Combined table (appendix)
# render_table(tbl, 'Average running time by configuration (bold = fastest)',
#              '5_table_all.png')

fig, axes = plt.subplots(1, 2, figsize=(14, 6), sharey=True)

for ax, d in zip(axes, [0, 35]):
    sub = df[df['Density'] == d]

    for a in ALGOS:
        s = sub[sub['Algorithm'] == a].sort_values('GridSize')
        if a == 'Dijkstra':
            ax.plot(s['GridSize'], s['AvgNodesVisited'], label='Dijkstra (same as BFS)',
                    color=COLORS[a], marker=MARKERS[a], markerfacecolor='white',
                    linestyle='--', linewidth=2.5, zorder=3)
        else:
            ax.plot(s['GridSize'], s['AvgNodesVisited'], label=a, color=COLORS[a], marker=MARKERS[a], zorder=2)

    ax.set_xticks(SIZES)
    ax.set_title(f'{d}% obstacles')
    ax.set_xlabel('Grid size (N × N)')

axes[0].set_ylabel('Nodes visited')
axes[0].legend(loc='upper left')
fig.suptitle('Search effort vs. grid size', fontsize=22, fontweight='bold')


#grid generation visualizations
VIS_SIZE, VIS_DENSITY = 1000, 30

VIS_COLORS = ['#f0f0f0', 'black', '#ff9f1c', '#1f77b4']   # free, wall, discovered, visited
vis_cmap = ListedColormap(VIS_COLORS)
VIS_ALGOS = [('bfs', 'BFS'), ('dijkstra', 'Dijkstra'), ('astar', 'A*')]
vis_files = [f"vis_{k}_{VIS_SIZE}_{VIS_DENSITY}.csv" for k, _ in VIS_ALGOS]

if all(os.path.exists(f) for f in vis_files):
    fig, axes = plt.subplots(1, 3, figsize=(18, 7))
    for ax, (key, title), fname in zip(axes, VIS_ALGOS, vis_files):
        m = np.loadtxt(fname, delimiter=",", dtype=int)
        ax.imshow(m, cmap=vis_cmap, vmin=0, vmax=3, interpolation='none')

        pct = (m == 3).sum() / (m != 1).sum() * 100
        ax.set_title(f'{title}\n{pct:.0f}% of free cells visited', fontsize=20, fontweight='bold')

        ax.scatter([0], [0], s=250, c='lime', edgecolors='black', linewidths=2, zorder=5)
        ax.scatter([VIS_SIZE - 1], [VIS_SIZE - 1], s=250, c='red', marker='*', edgecolors='black', linewidths=1.5, zorder=5)
        ax.grid(False)
        ax.axis('off')

    legend_items = [
        Patch(facecolor=VIS_COLORS[3], label='Visited (expanded)'),
        Patch(facecolor=VIS_COLORS[2], label='Discovered, not expanded'),
        Patch(facecolor=VIS_COLORS[0], edgecolor='gray', label='Never reached'),
        Patch(facecolor=VIS_COLORS[1], label='Obstacle'),
    ]

    fig.legend(handles=legend_items, loc='lower center', ncol=4, fontsize=15, frameon=False)
    fig.suptitle(f'{VIS_SIZE}×{VIS_SIZE} grid, {VIS_DENSITY}% obstacles', fontsize=24, fontweight='bold')
    fig.tight_layout(rect=[0, 0.06, 1, 0.95])
    fig.savefig(f'exploration_comparison_{VIS_SIZE}_{VIS_DENSITY}.png', dpi=200, bbox_inches='tight')
else:
    print("Skipping exploration map: vis_*.csv files not found. Rerun the C++ benchmark first.")

plt.show()