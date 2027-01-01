"""Check consistency of the recorded results and the reporting thresholds."""
from check import coverage,need
from pathlib import Path
import json,csv
from decimal import Decimal as Num
from itertools import product
r=Path('results')
def read(name):
    return json.loads((r/(name+'.json')).read_text(),parse_float=Num)
def signs(rows):
    need(all(max(f)<0<min(p) for f,p in rows))
def main():
    with (r/'summary.csv').open() as f:rows=list(csv.DictReader(f))
    coverage([[int(v) for v in list(a.values())[:5]] for a in rows])
    need(len(rows)==18 and max(int(a['from_fs']) for a in rows)==90000)
    need([min(int(a['margin_mV']) for a in rows if a['data']==bit) for bit in '01']==[3,62])
    need([sum(int(a[k]) for a in rows) for k in ('steps','requests','leaves','kernel_checks')]==
         [3313,2896514,54212707,94141])
    need((r/'lean.log').read_text().count('does not depend on any axioms')==len(rows))
    c=read('confirmed')
    d=read('detail')
    f=read('fine')
    a=read('closer')
    inputs=read('search')
    for k in ['setup','hold','cq','pair']:
        for x in [c[k],d[k]['recheck']]:
            signs(zip(x['fail_margin'][1:],x['pass_margin'][1:]))
            need(min(x['atClaim'])>0)
        need(len(f[k])==8)
        for x in f[k]:
            need(x['margin_mV']<0 if x['label']=='fail' else x['margin_mV']>0)
        corners=f['corners'][k]
        need({tuple(x[:2]) for x in corners['all_pass']}==set(product(range(2),range(8))))
        signs((corners['one_fail'],x[2:]) for x in corners['all_pass'])
        signs([(d[k]['earlier'],d[k]['later'])])
        need(min(v for _,v in inputs[k]['probes'])>0)
    for k in ('hold','pair'):
        x=a[k]['confirmed']
        signs(zip(x['fail_margin'][1:],x['pass_margin'][1:]))
        signs((low,high) for _,low,high in a[k]['extra'])
        need(min(min(y) for _,y in a[k]['later'])>0)
    for i,(k,t) in enumerate(zip(['setup','hold','cq'],[62,6,90])):
        times=(a[k]['confirmed'] if k=='hold' else c[k])['fail']
        need(all(v==u for j,(v,u) in enumerate(zip(times,[62,6,90])) if i!=j))
        gap=t-times[i]
        need(0<gap<=40)
        print(k,t,times[i],gap)
    s,h,l=a['pair']['confirmed']['fail']
    need(abs((62-s)-(6-h))<Num('1e-12') and l==90)
    print('pair',s,h,62-s)
    for x in d['control']['all_nominal']:need(min(x[2:])>0)
    for x in d['control']['shifted_failures']:
        need(max(max(g) for g in x['gaps'])<0)
        q=x['input'][1]
        need(q[:14]==[0,1,1,0,1,0,1,0]+[x['corner']%2]*6)
        need(q[14:]==inputs['setup']['input'][1][14:] and x['bit']==0)
    need(all(min(x['nominal'])>0 for x in f['control_2ps']))
    need(any(x['bit']==0 and x['index']==3 and max(x['refined'])<0 for x in f['control_2ps']))
    print('recorded checks agree')
if __name__=='__main__':main()
