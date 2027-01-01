"""Small strict deck format. Boolean checks are a front-end filter only."""
from itertools import product
from pathlib import Path
import hashlib, json, re

class Invalid(ValueError): pass

def need(ok, why):
    if not ok: raise Invalid(why)

def unique(items):
    d = dict(items)
    need(len(d) == len(items), 'duplicate key')
    return d

def load(path, limit=65536):
    p = Path(path)
    need(p.stat().st_size <= limit, 'size')
    raw = p.read_bytes()
    return json.loads(raw.decode('ascii'), object_pairs_hook=unique), hashlib.sha256(raw).hexdigest()

def integer(n, lo, hi):
    need(type(n) is int and lo <= n <= hi, 'integer or range')
    return n

def array(a, n):
    need(type(a) is list and len(a) == n, 'array shape')
    return a

def endpoints(a, lo, hi):
    x,y = array(a, 2)
    return integer(x,lo,hi), integer(y,x,hi)

def read(path):
    z,h = load(path)
    need(type(z) is dict and set(z)==set('rail temp shift inputs nodes mos outputs limit'.split()), 'fields')
    endpoints(z['rail'],900,1100)
    endpoints(z['temp'],0,85)
    endpoints(z['shift'],-60,60)
    T = integer(z['limit'],1,2000)
    I,N,M,O = [z[k] for k in ('inputs','nodes','mos','outputs')]
    need(type(I) is type(N) is type(O) is dict and type(M) is list, 'collections')
    need(1<=len(I)<=3 and 1<=len(N)<=14 and 1<=len(M)<=14 and O, 'empty or size')
    need(not I.keys() & N.keys() and O.keys()<=N.keys(), 'name overlap or missing node')
    for k in [*I,*N]:
        need(re.fullmatch('[A-Za-z][A-Za-z0-9_]{0,23}', k) and k!='V','bad or reserved name')
    for v in I.values():
        a,b,t = array(v,3)
        integer(a,0,1);integer(b,0,1);integer(t,int(a!=b),T if a!=b else 0)
    for v in N.values():
        a,l,u,c = array(v,4)
        integer(a,0,1);integer(l,0,100);integer(u,l,100);integer(c,1,500)
    for row in O.values():
        need(type(row) is list and 2<=len(row)<=9, 'outputs')
        f,*levels = row
        need(type(f) is str and len(f)==2**len(I) and set(f)<=set('01Z'), 'truth string')
        for x in levels: integer(x,101,z['rail'][0]-101)
        need(levels==sorted(set(levels)), 'thresholds')
    used,chan,gates=set(),set(),set()
    names={'0','V',*I,*N}
    for part in M:
        p,d,g,s = array(part,4)
        need(all(type(x) is str for x in part) and p in ('p','n') and {d,g,s}<=names, 'device or pin')
        need(d!=s and (d in N or s in N), 'short or fixed link')
        used.update((d,g,s)); chan.update((d,s)); gates.add(g)
    need(N.keys()<=chan and I.keys()<=used, 'unused input or undriven node')
    cone=set(O)
    while True:
        larger=cone | {pin for _,d,g,s in M if d in cone or s in cone for pin in (d,g,s) if pin in N}
        if larger==cone: break
        cone=larger
    need(N.keys()<=cone, 'disconnected subcircuit')
    # Resolve switch connectivity for every possible assignment of internal controls.
    ctrls=sorted(gates & N.keys())
    need(len(ctrls)<=10, 'too many internal gates')
    for bits in product((0,1),repeat=len(I)):
        drives=dict(zip(sorted(I),bits));drives.update({'V':1,'0':0})
        solved=[]
        for guess in product((0,1),repeat=len(ctrls)):
            state=drives|dict(zip(ctrls,guess))
            groups={x:{x} for x in names}
            for p,d,g,s in M:
                if state[g]==(p=='n'):
                    link=groups[d]|groups[s]
                    for k in link:
                        if k in N: groups[k]=link  # stop at ideal voltage sources
            vec={k:{drives[w] for w in groups[k] if w in drives} for k in N}
            if any(state[k] not in vec[k] and vec[k] for k in ctrls): continue
            need(all(len(v)<=1 for v in vec.values()), 'switch contention')
            need(all(vec[k] for k in ctrls), 'floating control')
            solved.append({k:next(iter(v),'Z') for k,v in vec.items()})
        need(len(solved)==1,'ambiguous switch solution')
        sol=solved[0]
        for k,row in O.items():
            need(row[0][int(''.join(map(str,bits)),2)]==str(sol[k]), 'truth table '+k)
        if all(drives[k]==v[0] for k,v in I.items()):
            need(all(sol[k] in ('Z',v[0]) for k,v in N.items()),'launch')
        if all(drives[k]==v[1] for k,v in I.items()):
            need(all(sol[k]==1-N[k][0] for k in O),'target not switching')
    return z,h

def frozen():
    lines=Path('FROZEN.sha256').read_text().splitlines()
    paths=[]
    for line in lines:
        h,p=line.split('  ')
        need(hashlib.sha256(Path(p).read_bytes()).hexdigest()==h,'changed '+p)
        if p.startswith('cases/'): paths.append(Path(p))
    need(len(paths)==len(set(paths))==12,'suite')
    return paths

if __name__=='__main__':
    for f in frozen():print(f,read(f)[1])
