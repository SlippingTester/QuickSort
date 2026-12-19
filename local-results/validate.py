import itertools
from pathlib import Path
import pandas as pd

root = Path(__file__).resolve().parent
for folder, repeats in [('smoke', 3), ('full', 15)]:
	for kind, mode in itertools.product(['int', 'string', 'record'], ['cross', 'compare', 'tune']):
		path = root / folder / f'{mode}_{kind}.csv'
		raw = pd.read_csv(path)
		algorithms = {'cross': [-1, 0], 'compare': [-2, 0, -3], 'tune': [0,2,4,8,10,12,14,16,18,20,24,28,32,40,48,64,96,128]}[mode]
		sizes = range(2, 65 if folder == 'smoke' else 513) if mode == 'cross' else ([64,256] if folder == 'smoke' else [64,256,1024,4096,16384])
		keys = ['pattern','size','algorithm','repeat']
		expected = set(itertools.product(['reverse','random','sorted','duplicates'], sizes, algorithms, range(repeats)))
		actual = set(raw[keys].itertuples(index=False, name=None))
		assert actual == expected and len(raw) == len(expected), str(path)
		assert raw.notna().all().all() and (raw.ns > 0).all(), str(path)
		assert (raw['mode'] == mode).all() and (raw['type'] == kind).all()
		print(path.name, folder, len(raw), 'OK')
