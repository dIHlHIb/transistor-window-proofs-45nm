"""Check identities, compare both ends, and generate Markdown from all 12 rows."""
import json,math
from pathlib import Path
from net import read,frozen,need

def records(name):
    rows=[json.loads(l) for l in Path(name+'.log').read_text().splitlines()]
    ix={r['case']:r for r in rows}
    need(len(rows)==len(ix),'duplicate row')
    return ix

def report():
    generation=records('generate')
    replay=records('replay')
    audit=records('audit')
    stress=records('stress')
    alternative=[]
    passes=0
    found=0
    hworst=lworst=change=intermesh=elapsed=repeat=0
    count=rates=steps=boxes=pts=0
    text=['# First crossings measured from ramp start',
      '', 'Time in ps. L and U are proof endpoints. Fast and slow come from the',
      'finest implicit simulation of the two selected witnesses for each',
      'level. Ratios use unrounded times. Thresholds are absolute mV.',
      '', '| Cell | mV | L | Fast | Slow | U | Fast / L | U / Slow |',
      '|---|---:|---:|---:|---:|---:|---:|---:|']
    detail=['','## Serial costs in seconds and evidence counts','',
      '| Cell | Proof | Recheck | Trials | Search | RK4 | Slabs | Rate tests | Device boxes | Probes |',
      '|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|']
    search={l.split()[0]:l.split() for l in Path('search.log').read_text().splitlines()}
    for f in frozen():
        name=f.stem
        z,h=read(f)
        a=generation[name]
        w=json.loads((Path('witnesses')/f.name).read_text())
        need(h==w['sha256'] and int(search[name][1])==w['count'],'wrong search')
        count+=w['count']
        ok=a['status']=='PROVED'
        if ok:
            y=replay[name]
            need(y['status']=='PROVED' and a['fs']==y['fs'],'fresh replay')
            need(all(a[k]==y[k] for k in ('steps','rates','min_margin','min_gap')),'replay audit')
            s=stress[name]
            need(min(s['current_slack'],s['charge_slack'])>=0,'port disagreement')
            need(json.loads((Path('proofs')/f.name).read_text())['net']==h,'net')
            rates+=a['rates'];steps+=a['steps'];pts+=s['calls'];boxes+=s['boxes']
            elapsed=max(elapsed,a['seconds']);repeat=max(repeat,y['seconds'])
            found+=1
            detail.append(f"| {name} | {a['seconds']:.3f} | {y['seconds']:.3f} | {w['count']} | {search[name][-2]} | {audit[name]['seconds']:.3f} | {a['steps']} | {a['rates']} | {s['boxes']} | {s['calls']} |")
        else:
            detail.append(f"| {name} | {a['seconds']:.3f} | — | {w['count']} | {search[name][-2]} | {audit[name]['seconds']:.3f} | — | — | — | — |")
        good=ok and a['seconds']<900
        for level in z['outputs']['Y'][1:]:
            witnesses=[next(b for b in w['bounds'] if b['output']==['Y',level] and b['goal']==t) for t in ('fast','slow')]
            fast,slow=[b['trap'][-1] for b in witnesses]
            need(0<fast<=slow,'ordering')
            for b in witnesses:
                change=max(change,abs(b['rk'][-1]-b['trap'][-1]))
                for key in ('rk','trap'):intermesh=max(intermesh,abs(b[key][-1]-b[key][-2]))
            if not ok:
                text.append(f"| {name} | {level} | UNKNOWN | {fast:.4f} | {slow:.4f} | {a['step']} {a['reason']} | — | — |")
                continue
            _,_,l,u=next(r for r in a['fs'] if r[:2]==['Y',level])
            l/=1000;u/=1000
            for b in witnesses:
                need(all(l<t<u for t in b['trap']+b['rk']),'simulation escape')
            alternative.append((name,level,slow/l,slow/fast))
            good=good and fast/l<=1.6 and u/slow<=1.6
            hworst=max(hworst,u/slow);lworst=max(lworst,fast/l)
            text.append(f'| {name} | {level} | {l:g} | {fast:.4f} | {slow:.4f} | {u:g} | {fast/l:.4f} | {u/slow:.4f} |')
        passes+=good
    print('\n'.join(text+detail))
    print(f'''
{found}/12 proved, {passes}/12 met both ratio tests and the time limit.
Largest upper ratio {hworst:.6f}, largest lower ratio {lworst:.6f}.
The largest individual proof cost was {elapsed:.4f} s and the largest
standalone recheck time was {repeat:.4f} s. Counts exclude extra.json.
The proofs contain {steps:,} slabs and {rates:,} signed current rate tests.

The search evaluated {count:,} distinct parameter settings, counted
separately per circuit. Maximum final mesh change across either method
was {intermesh:.7f} ps. Finest solver disagreement was at most
{change:.7f} ps on the retained witnesses. Independent port challenges
tested {pts:,} points over {boxes:,} boxes (unique within each cell,
including terminal, sign and quantity in the key).
''')

    fail={name for name,level,a,b in alternative if a>1.6}
    span={name for name,level,a,b in alternative if b>1.6}
    print(f"""## What if the slowest trace is also used to grade the floor?

The predeclared score compares the early limit to the fastest trace and
the late limit to the slowest. All late limits pass when just the
slowest trace is used for deadline scoring. The stronger separate
requirement L ≥ Slow / 1.6 would leave {found-len(fail)}/{found} cells.
The observed spread itself exceeds 1.6 at one or more thresholds in
{len(span)} cells. If the simulations are accurate, no valid universal
floor can satisfy that stronger requirement on those arcs.

| Cell | mV | Slow / L | Slow / Fast |
|---|---:|---:|---:|""")
    for name,level,a,b in alternative:print(f"| {name} | {level} | {a:.4f} | {b:.4f} |")

if __name__=='__main__':report()
