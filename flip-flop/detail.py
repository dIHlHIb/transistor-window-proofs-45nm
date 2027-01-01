"""Retest corner summaries, failed coordinates and one shifted control."""
from confirm import *
def details(record,confirmed):
    out={}
    for goal,row in record.items():
        z=row['input']
        x=dict(setup=0,hold=1,cq=2,pair=0)[goal]
        delta=62 if goal=='pair' else 0
        a=confirmed[goal]['fail'][x]-delta
        b=confirmed[goal]['pass_near'][x]-delta
        low=compare(z,goal,a-.1,.0625)
        high=compare(z,goal,b+.1,.0625)
        need(max(low)<0<min(high),goal,low,high)
        # Recheck each worst coarse bracket. Keep all original coarse
        # rows, including the separate results for both transition directions.
        u,v,bit,idx=max(row['corners'])
        nominal=base(bit,idx)
        l,h=bracket(nominal,goal,.25,.000125)
        cc=confirm(dict(input=nominal,local=[l,h]),goal)
        close=confirmed[goal]['fail']
        distance=dict(setup=62,hold=6,cq=90,pair=62)[goal]-close[x]
        print(goal,'distance',distance,'coarse',u,v,'rechecked',cc['fail'],cc['pass_near'],flush=True)
        out[goal]=dict(coarse=[u,v,bit,idx],recheck=cc,distance=distance,
                       earlier=low,later=high)
    return out
def challenge(record):
    # Use identical data edges, supply, junction temperature, shunts
    # and launches. Change only the 22 offsets of one nominal corner.
    z=record['setup']['input']
    good=[[b,i,*compare(base(b,i),'setup',21,.125)] for b in (0,1) for i in range(8)]
    need(min(min(r[2:]) for r in good)>0)
    failed=[]
    for b in (z[0],):
        for i in range(8):
            nominal=base(b,i)
            shifted=[b,nominal[1][:14]+z[1][14:],nominal[2]]
            gap=compare(shifted,'setup',21,.125)
            if max(gap)<0:
                gaps=[gap,compare(shifted,'setup',21,.0625),compare(shifted,'setup',21,.03125)]
                need(max(max(row) for row in gaps)<0)
                failed.append(dict(bit=b,corner=i,input=shifted,gaps=gaps))
    print('21 ps setup experiment',min(min(r[2:]) for r in good),'shifted failures',len(failed),flush=True)
    return dict(all_nominal=good,shifted_failures=failed)
if __name__=='__main__':
    data=Path(sys.argv[1]) if len(sys.argv)>1 else w
    record=json.loads((data/'search.json').read_text())
    tested=json.loads((data/'confirmed.json').read_text())
    results=details(record,tested)
    results['control']=challenge(record)
    (w/'detail.json').write_text(json.dumps(results,indent=1)+'\n')
