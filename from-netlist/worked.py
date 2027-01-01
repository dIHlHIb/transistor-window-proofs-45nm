"""Inspect an existing proof, with and without its neighbor constraints."""
import json
from pathlib import Path
import net
from bounds import Circuit,Slab,oracle

def example():
    z,h=net.read('cases/NOR3.json')
    p=json.loads(Path('proofs/NOR3.json').read_text())
    net.need(p['net']==h,'deck')
    V,rows=p['bands'][0]
    c=Circuit(z,V,tuple(z['temp']),oracle(26000,3000,40))
    print('rail',V,'temperature',z['temp'],'signed set order', [sorted(a) for a in c.sets])
    index=next(i for i,r in enumerate(rows) if r[0]>100000)
    t,_,k=rows[index-1]
    u,g,n=rows[index]
    print('time fs',t,u,'voltage walls',g,'charge at start',k,'charge at end',n)
    i=c.nodes.index('Y')*2+1
    b=Slab(c,t,u,g)
    for neighbors in [False,True]:
        cut=g.copy()
        for j,r in c.relative[i]:
            if r is not None and not neighbors: continue
            cap=max((k[r]+1 if r is not None else 0)-k[i],(n[r] if r is not None else 0)-n[i]+1)
            cut[j]=b.upper(j,cap)
        rate=c.total(c.volt(cut,t,u),i,False)
        print('neighbors',neighbors,'normalized voltage walls',cut,
              'upper inflow for -Y',rate,'slack',(n[i]-k[i]-1)*1000-(u-t)*rate)
    net.need(b.rate(i,k,n)==rate,'reconstruction')
    net.need((n[i]-k[i]-1)*1000>=(u-t)*rate,'inequality')

if __name__=='__main__':example()
