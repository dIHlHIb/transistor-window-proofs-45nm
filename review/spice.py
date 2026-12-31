"""Raw-card sensitivity check with ngspice. No comparison-model overrides."""
from attack import Circuit, cases, out, space
from pathlib import Path
import json, os, re, sys, subprocess
card=Path(os.environ['CARD']).resolve()
def deck(c,z,dt,edit=None):
    rail,temp,initial,cap,shift=z
    launch=dict(zip(c.nodes,initial))
    launch.update({'V':rail,'0':0})
    loads=dict(zip(c.nodes,cap))
    if edit:loads[c.target]=edit['load']
    rows=['PTM raw input sensitivity test',f'.include "{card}"',f'.temp {temp}',
          '.option reltol=1e-5 vntol=1e-8 abstol=1e-12 chgtol=1e-17 method=trap',
          f'Vdd V 0 {rail/1000}']
    for u,(down,t) in c.ramps.items():
        launch[u]=rail if down else 0
        rows.append(f'Vdrive{u} {u} 0 PWL(0 {launch[u]/1000} {t}p {(rail-launch[u])/1000})')
    for u in c.nodes:rows.append(f'C{u} {u} 0 {loads[u]}f')
    for i,((kind,d,g,s),mv) in enumerate(zip(c.mos,shift)):
        body='0' if kind=='n' else 'V'
        launch[f'pin{i}']=launch[g]+mv
        rows.extend([f'Vshift{i} pin{i} {g} {mv/1000}',
                     f'M{i} {d} pin{i} {s} {body} {kind}mos W=1u L=45n AD=1e-13 AS=1.1e-13 PD=1.3u PS=1.2u'])
    rows.extend(f'.ic V({u})={v/1000}' for u,v in launch.items() if u in c.nodes)
    rows.append(f'.tran {dt}p {c.end}p 0 {dt}p')
    for i,(u,s,k,a,b) in enumerate(c.tests):
        if edit and u==c.target:a=edit['time']
        mode='max' if s==1 else 'min'
        rows.append(f'.meas tran result{i} {mode} v({u}) from={a}p to={b}p')
        if a:rows.append(f'.meas tran result{10+i} find v({u}) at={a}p')
        rows.append(f'.meas tran result{20+i} find v({u}) at={b}p')
    rows.append('.end')
    return '\n'.join(rows)+'\n'
def run(c,z,dt,edit=None):
    space()
    source=out/'raw.cir'
    source.write_text(deck(c,z,dt,edit))
    job=subprocess.run(['ngspice','-n','-b',source.name],cwd=out,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
    (out/'raw.log').write_text(job.stdout)
    vals=dict(re.findall(r'(?mi)^result(\d+)\s*=\s*([-+.\de]+)',job.stdout))
    if job.returncode or len(vals)!=sum(2+int(a>0) for _,_,_,a,b in c.tests) or 'aborted' in job.stdout.lower():
        raise RuntimeError('check raw.log')
    margins=[min(s*(k-1000*float(vals[str(i+j)])) for j in ([0,10,20] if a else [0,20]))
             for i,(_,s,k,a,b) in enumerate(c.tests)]
    if c.name=='read6':
        # Include the specified launch.
        for i,(u,s,k,a,b) in enumerate(c.tests):
            if a==0:margins[i]=min(margins[i],s*(k-z[2][c.index[u]]))
    return margins
def check(name):
    c=Circuit(name)
    result=json.loads((out/(name+'.attack')).read_text())
    samples=list(c.settings())
    chosen=sorted(set([1,14,25,39,49,64,73,94,96,111,132,159,result['worst']]))
    tests=[]
    for i in chosen:
        tests.append([i,'original',*[run(c,samples[i],dt) for dt in (.25,.125)]])
    for tag,edit in result['changes'].items():
        tests.append([result['worst'],tag,*[run(c,result['settings'],dt,edit) for dt in (.25,.125)]])
    (out/(name+'.spice')).write_text(json.dumps(tests,indent=2)+'\n')
    print(name,len(chosen),'originals min mV',list(map(min,zip(*(t[-1] for t in tests[:-2])))),
          'edit mV',[t[-1][c.which] for t in tests[-2:]],flush=True)
if __name__=='__main__':
    for name in sys.argv[1:] or cases:check(name)
