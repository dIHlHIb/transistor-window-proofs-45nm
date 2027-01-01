"""Two more step halvings on the witnesses, and a slower-edge control."""
from confirm import *
def fine(src):
    search=json.loads((src/'search.json').read_text())
    checks=json.loads((src/'confirmed.json').read_text())
    out={}
    for goal in jobs:
        b,v,s=search[goal]['input']
        rows=[]
        for tag in ['fail','pass_near']:
            times=checks[goal][tag]
            for h in (.015625,.0078125):
                for solver in ['rk','trap']:
                    t,y=sim(b,v,*times,h,solver,s)
                    m=lambda u:1000*u-800 if b else 200-1000*u
                    d,i=min((m(y[6*k+4]),k) for k in range(t.index(times[2]),len(t)))
                    rows.append(dict(label=tag,step=h,solver=solver,margin_mV=d,when_ps=t[i],
                                     volts=list(y[6*i:6*i+6])))
        out[goal]=rows
        print(goal,'fine mV',*[round(r['margin_mV'],6) for r in rows],flush=True)
        (w/'fine.json').write_text(json.dumps(out,indent=1)+'\n')
    if (src/'detail.json').exists():
        detail=json.loads((src/'detail.json').read_text())
        table={}
        for goal in jobs:
            d=detail[goal]
            r=d['recheck']
            i=dict(setup=0,hold=1,cq=2,pair=0)[goal]
            # Outward rounding to one hundredth of a ps. Check the
            # worst corner on the left and all 16 traces on the right.
            off=62 if goal=='pair' else 0
            low=math.floor((r['fail'][i]-off)*100)/100
            high=math.ceil((r['pass_near'][i]-off)*100)/100
            for _ in range(10):
                left=compare(base(*d['coarse'][2:]),goal,low,.0625)
                if max(left)<0:break
                low=round(low-.01,2)
            for _ in range(10):
                right=[[b,k,*compare(base(b,k),goal,high,.0625)]
                       for b in (0,1) for k in range(8)]
                if min(min(row[2:]) for row in right)>0:break
                high=round(high+.01,2)
            need(max(left)<0<min(min(row[2:]) for row in right))
            table[goal]=dict(left=low,right=high,one_fail=left,all_pass=right)
            print('corners',goal,low,high,flush=True)
        out['corners']=table
    z=search['setup']['input']
    rows=[]
    for b in (0,1):
        for i in range(8):
            p=corner(b,i)
            a=compare([b,p,[2.,2.]],'setup',21,.125)
            r=dict(bit=b,index=i,nominal=a)
            if b==z[0]:
                q=[b,p[:14]+z[1][14:],[2.,2.]]
                r['shifted']=compare(q,'setup',21,.125)
                if max(r['shifted'])<0:r['refined']=compare(q,'setup',21,.03125)
            rows.append(r)
    out['control_2ps']=rows
    (w/'fine.json').write_text(json.dumps(out,indent=1)+'\n')
if __name__=='__main__':fine(Path(sys.argv[1]) if len(sys.argv)>1 else w)
