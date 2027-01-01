"""Independent reader for the reference raw file. Write input data outside the distribution."""
import hashlib, os, re, struct, json, sys
from pathlib import Path
from collections import defaultdict

here = Path(__file__).resolve().parents[1]
out = Path(os.environ['BUILD']).resolve()
if out == here or here in out.parents: raise ValueError('private build directory required')
out.mkdir(exist_ok=True,parents=True)
data = Path(os.environ['CARD']).read_bytes()
if hashlib.sha256(data).hexdigest()!='c9ed2e513523c57a76912a35b2860cb85e4aaa3402b69757d84efa9cc2fb8410':
    raise ValueError('review uses the reference raw card')
fields = """toxe toxp epsrox wint lint xl vth0 k1 k2 dvt1 dvt2 dsub minv dvtp0 dvtp1
xj ngate ndep nsd voff nfactor eta0 vfb u0 ua ub vsat ags keta pclm pdiblc1
pdiblc2 pdiblcb drout pvag delta pscbe1 pscbe2 fprout pdits pditsd pditsl
rdsw alpha0 alpha1 beta0 agidl bgidl egidl aigc bigc cigc aigsd bigsd cigsd
cgdo cgdl ckappad moin voffcv jsd jswd jswgd cjd cjswd cjswgd mjswd acde
cgbo aigbacc bigbacc cigbacc aigbinv bigbinv cigbinv nigbacc nigbinv eigbinv
cjs cjsws cjswgs kt1 kt1l kt2 ute ua1 ub1 uc1 at prt tpb tcj tpbsw tcjsw xtid cgidl""".split()
pairs = {k:[] for k in fields}
raw = re.sub(r'(?m)^\s*\*.*$', '', data.decode('latin1').lower())
_, *parts = raw.split('.model')
assert len(parts)==2
for kind, part in zip(('nmos','pmos'),parts):
    assert part.split()[1]==kind
    vals = dict(kt1l=0.,prt=0.)
    for key,number in re.findall(r'\b(\w+)\s*=\s*([-+.\de]+)',part):
        if key in pairs: vals[key]=float(number)
    for k in pairs: pairs[k].append(vals[k])
pin=hashlib.sha256(b''.join(k.encode()+b' '+struct.pack('!dd',*p) for k,p in pairs.items())).hexdigest()
if pin!='5195855754712d5c41e39fcaeb9f3ef411c1b2d2fccbd6dd5df715be7bd06f1f':
    raise ValueError('parameter identity')
print('96 pairs match',pin)
with (out/'input.hpp').open('w') as f:
    print('struct Params { double '+','.join(fields)+'; };',file=f)
    print('constexpr Params model[2]={',file=f)
    for i in (0,1): print('{'+','.join(p[i].hex() for p in pairs.values())+'},',file=f)
    print('};',file=f)
limits=defaultdict(list)
for name in ('inv','nand2','nor2','tg','read6'):
    for b in map(json.loads,(here/'evidence'/(name+'.jsonl')).read_text().splitlines()):
        for row in b['bounds']:
            limits[tuple(b['band']+row[:10])].append(row[-1])
with (out/'requests').open('w') as f:
    for k,v in sorted(limits.items()):print(*k,min(v),len(v),file=f)
print(len(limits),'distinct boxes and functionals for',sum(map(len,limits.values())),'rows')
