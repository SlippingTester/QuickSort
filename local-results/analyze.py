from pathlib import Path
import pandas as pd

root = Path(__file__).resolve().parent
for folder in ('full', 'repeat'):
    cross = pd.read_csv(root / folder / 'cross_int.csv')
    tune = pd.read_csv(root / folder / 'tune_int.csv')
    for raw, rows in ((cross, 61320), (tune, 5400)):
        groups = raw.groupby(['pattern', 'size', 'algorithm']).repeat
        assert len(raw) == rows and groups.agg(lambda r: sorted(r) == list(range(15))).all()
        assert raw.notna().all().all() and raw.ns.gt(0).all()
    reverse = cross[cross.pattern == 'reverse']
    stats = reverse.groupby(['size', 'algorithm']).ns.quantile([.25, .5, .75]).unstack()
    med = stats[.5].unstack()
    wins = med[0].lt(med[-1])
    first = next(n for n in wins.index[:-4] if wins.loc[n:n+4].all())
    start = wins.index[~wins].max() + 1
    print(folder, 'first five wins', first, 'uninterrupted wins through n=512 from', start)
    print(stats.loc[first-2:first+3].round(2))
    grouped = tune.groupby(['pattern', 'size', 'algorithm']).ns
    med = grouped.median()
    regret = med / med.groupby(level=[0, 1]).transform('min')
    print('Mean ratio to fastest, equal weight per int case:')
    print(regret.groupby(level=2).mean().sort_values().head(8).round(4))
    print('Reverse tune medians:')
    print(med.loc['reverse'].unstack()[[16, 24, 28, 32, 40, 48, 64, 128]].round(1))
    print('Reverse tune IQR, candidates:')
    print(grouped.quantile([.25, .75]).unstack().loc['reverse'].loc[(slice(None), [28,32,40,48]), :].round(1))

for kind in ('int', 'string', 'record'):
    compare = pd.read_csv(root / 'full' / f'compare_{kind}.csv')
    med = compare.groupby(['pattern', 'size', 'algorithm']).ns.median().unstack()
    ratio = med[-2] / med[0]
    print(kind, 'baseline/new median ratio and range:', ratio.median(), ratio.min(), ratio.max())
    if kind == 'int':
        print(pd.concat([med, ratio.rename('old/new')], axis=1).loc['reverse'].round(2))
    tune = pd.read_csv(root / 'full' / f'tune_{kind}.csv')
    med = tune.groupby(['pattern', 'size', 'algorithm']).ns.median()
    ratios = med / med.groupby(level=[0, 1]).transform('min')
    print(kind, 'mean ratio to fastest by threshold:', ratios.groupby(level=2).mean().sort_values().round(4).to_dict())
