from pathlib import Path
import matplotlib.pyplot as plt
import pandas as pd

root = Path(__file__).resolve().parent
fig, panels = plt.subplots(1, 2, figsize=(10, 4), sharey=True, layout='constrained')
for ax, folder, title in zip(panels, ('full', 'repeat'), ('First run', 'Repeat')):
    raw = pd.read_csv(root / folder / 'cross_int.csv')
    for algorithm, label in ((-1, 'InsertionSort'), (0, 'Pure QuickSort')):
        rows = raw[(raw.pattern == 'reverse') & (raw.algorithm == algorithm) & raw['size'].between(16, 42)]
        stats = rows.groupby('size').ns.quantile([.25, .5, .75]).unstack()
        line, = ax.plot(stats.index, stats[.5], marker='.', label=label)
        ax.fill_between(stats.index, stats[.25], stats[.75], color=line.get_color(), alpha=.18)
    ax.set(title=title, xlabel='Array size')
    ax.grid(alpha=.25)
panels[0].set_ylabel('Time per array, ns')
panels[0].legend()
fig.suptitle('Reverse int: median and interquartile range')
fig.savefig(root / 'cross_int_reverse_zoom.png', dpi=160)
