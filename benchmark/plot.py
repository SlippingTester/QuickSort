import argparse
from pathlib import Path
import pandas as pd
import matplotlib.pyplot as plt

parser = argparse.ArgumentParser()
parser.add_argument('directory', type=Path)
parser.add_argument('--threshold', type=int, default=None)
parser.add_argument('--interactive', action='store_true', help='Also save zoomable offline HTML graphs')
args = parser.parse_args()
labels = {-1: 'InsertionSort', -2: 'Baseline QuickSort', -3: 'std::sort', 0: 'QuickSort (pure)'}

if args.interactive:
    import plotly.graph_objects as go
    from plotly.colors import qualitative


def save_interactive(path, group, mode, title, main_cross):
    fig = go.Figure()
    is_tune = mode == 'tune'
    key = 'size' if is_tune else 'algorithm'
    x_key = 'algorithm' if is_tune else 'size'
    for index, (value, series) in enumerate(group.groupby(key)):
        color = qualitative.Plotly[index % len(qualitative.Plotly)]
        name = f'n={value}' if is_tune else labels.get(value, str(value))
        if not is_tune:
            for quartile, fill in [('q1', None), ('q3', 'tonexty')]:
                fig.add_scatter(x=series[x_key], y=series[quartile], mode='lines',
                                line=dict(width=0, color=color), fill=fill,
                                legendgroup=name, showlegend=False, hoverinfo='skip')
        fig.add_scatter(x=series[x_key], y=series['median'],
                        mode='lines+markers' if is_tune else 'lines',
                        line=dict(color=color), name=name, legendgroup=name,
                        customdata=series[['q1', 'q3']].to_numpy(),
                        hovertemplate='%{x}: %{y:.2f} ns/array<br>IQR: %{customdata[0]:.2f}–%{customdata[1]:.2f}')
    if mode == 'cross' and args.threshold is not None:
        fig.add_vline(x=args.threshold, line_dash='dash', annotation_text=f'Threshold {args.threshold}')
    if main_cross:
        fig.add_vrect(x0=27, x1=29, line_width=0, fillcolor='gray', opacity=.2,
                      annotation_text='Crossover 27–29', annotation_position='top left')
        fig.update_xaxes(range=[2, 64])
    if mode == 'compare':
        fig.update_xaxes(type='log')
        fig.update_yaxes(type='log')
    fig.update_layout(title=title, xaxis_title='Insertion threshold' if is_tune else 'Array size',
                      yaxis_title='Median time per array, ns', dragmode='zoom')
    fig.write_html(path, include_plotlyjs='directory', config={'scrollZoom': True})


for path in sorted(args.directory.glob('*.csv')):
    if path.stem.endswith('_summary'):
        continue
    raw = pd.read_csv(path)
    if not {'mode','type','pattern','size','algorithm','repeat','ns'}.issubset(raw.columns):
        continue
    keys = ['pattern','size','algorithm']
    summary = raw.groupby(keys).ns.agg(median='median', q1=lambda x: x.quantile(.25), q3=lambda x: x.quantile(.75)).reset_index()
    summary.to_csv(path.with_name(path.stem+'_summary.csv'), index=False)
    mode = raw['mode'].iloc[0]
    for pattern, group in summary.groupby('pattern'):
        main_cross = (mode == 'cross' and raw['type'].iloc[0] == 'int'
                      and pattern == 'reverse' and group['size'].max() == 512)
        if main_cross:
            group = group[group['size'].between(2, 64)]
        title = f'{path.stem}: {pattern}'
        output = path.with_name(f'{path.stem}_{pattern}')
        fig, ax = plt.subplots(figsize=(9,5))
        if mode == 'tune':
            for n, g in group.groupby('size'):
                ax.plot(g.algorithm, g['median'], marker='.', label=f'n={n}')
            ax.set_xlabel('Insertion threshold')
        else:
            for a, g in group.groupby('algorithm'):
                ax.plot(g['size'], g['median'], label=labels.get(a, str(a)))
                ax.fill_between(g['size'].to_numpy(), g.q1.to_numpy(), g.q3.to_numpy(), alpha=.12)
            ax.set_xlabel('Array size')
            if mode == 'compare':
                ax.set_xscale('log'); ax.set_yscale('log')
            if mode == 'cross':
                p = group.pivot(index='size', columns='algorithm', values='median')
                wins = (p[0] < p[-1]).to_numpy()
                candidates = [int(p.index[i]) for i in range(len(wins)-4) if all(wins[i:i+5])]
                if main_cross:
                    ax.set_xlim(2, 64)
                    ax.axvspan(27, 29, color='gray', alpha=.2, label='Crossover: 27–29')
                elif candidates:
                    ax.axvline(candidates[0], linestyle=':', color='gray', label=f'First 5 wins: {candidates[0]}')
                if args.threshold is not None:
                    ax.axvline(args.threshold, linestyle='--', color='black', label=f'Chosen: {args.threshold}')
        ax.set_ylabel('Median time per array, ns')
        ax.set_title(title)
        ax.grid(alpha=.25); ax.legend(); fig.tight_layout()
        fig.savefig(output.with_suffix('.png'), dpi=160)
        plt.close(fig)
        if args.interactive:
            save_interactive(output.with_suffix('.html'), group, mode, title, main_cross)
