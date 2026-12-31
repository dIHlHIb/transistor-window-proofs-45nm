"""Bind the second calculation to every original recorded upper limit."""
import json, sys, math
from pathlib import Path
from collections import defaultdict
from fractions import Fraction

directory=Path(__file__).resolve().parent
root=directory.parent
names=('inv','nand2','nor2','tg','read6')

def require(ok,text):
    if not ok:raise ValueError(text)

def verify(folder=directory/'data'):
    req=defaultdict(list)
    traces={}
    for case in names:
        traces[case]=list(map(json.loads,(root/'evidence'/(case+'.jsonl')).read_text().splitlines()))
        for band in traces[case]:
            for row in band['bounds']:
                req[tuple(band['band']+row[:10])].append(row[-1])
    def records(name):
        return [s.split() for s in (folder/name).read_text().splitlines()]
    calls=leaves=points=matched=0
    small=[math.inf,math.inf];distance=[math.inf,math.inf]
    req_file,upper,probes=('requests.txt','upper.txt','probes.txt') if (folder/'upper.txt').is_file() else ('requests','upper','probes')
    for idx,(key,rr,vals,bias) in enumerate(zip(sorted(req),records(req_file),records(upper),records(probes),strict=True),1):
        q=key[5];lim=min(req[key]);n=len(req[key])
        require(tuple(map(int,rr))==(*key,lim,n),'wrong request')
        i,k,ok,count,segments,top,limit,copies=vals
        require(tuple(map(int,(i,k,ok,limit,copies)))==(idx,q,1,lim,n),'uncovered request')
        v=Fraction.from_float(float(top))
        require(0<int(segments)<=int(count) and all(v<=z for z in req[key]),'interval escape')
        calls+=int(count);leaves+=int(segments);matched+=n
        distance[q]=min(distance[q],float(lim-v)/1e6)
        require(list(map(int,bias[:2]))==[idx,q] and int(bias[2])>=80 and float(bias[3])>=0,'probe')
        points+=int(bias[2])
        small[q]=min(small[q],float(bias[3])/1e6)
    require(len(req)==4709 and matched==7404,'row count')
    print('Saved second bounds:',matched,'rows,',len(req),'distinct,',leaves,'leaves,',calls,'visits')
    print('Smallest interval slack in mA and fC',*distance)
    print(points,'point checks, smallest sampled slack in mA and fC',*small)

def false_decks():
    sys.path.insert(0,str(root))
    from check import Deck,Plan,certify
    count=spice_pairs=0
    for case in names:
        target='BL' if case=='read6' else 'Y'
        src=(root/'cases'/(case+'.net')).read_text()
        plan=(root/'cases'/(case+'.plan')).read_text()
        attack=json.loads((directory/'data'/(case+'.attack')).read_text())
        base=Deck(src)
        index=list(base.nodes).index(target)
        test=next(i for i,t in enumerate(base.tests) if t[0]==target)
        rail,temp,initial,caps,offsets=attack['settings']
        require(base.rail[0]<=rail<=base.rail[1] and base.temp[0]<=temp<=base.temp[1],'trial range')
        for node,x,c in zip(base.nodes.values(),initial,caps,strict=True):
            distance=x if node.launch==1 else rail-x
            require(node.start[0]<=distance<=node.start[1] and node.load[0]<=c<=node.load[1],'trial launch or load')
        require(len(offsets)==sum(n for _,_,n in base.devices) and max(map(abs,offsets))<=base.offset,'trial shifts')
        require(min(attack['margins'])>0 and attack['guard']>0,'reported violation')
        spice=json.loads((directory/'data'/(case+'.spice')).read_text())
        require([z[1] for z in spice[-2:]]==['early','heavy'],'simulator edits')
        for trial,tag,a,b in spice[:-2]:
            require(tag=='original' and min(a+b)>0,'simulator original')
            spice_pairs+=1
        for trial,tag,a,b in spice[-2:]:
            require(trial==attack['worst'] and max(a[test],b[test])<0,'simulator witness')
        for tag in ('early','heavy'):
            change=attack['changes'][tag]
            require(max(change['margin'])<0<min(change['neighbor']),'boundary witness')
            if tag=='early':
                require(change['load']==caps[index] and change['time']<base.tests[test][3],'time edit')
            else:
                require(change['time']==base.tests[test][3] and change['load']>base.nodes[target].load[1],'load edit')
            lines=[]
            for line in src.splitlines():
                w=line.split()
                if w[1]==target and tag=='early' and w[0] in ('above','below'):
                    w[-2]=str(change['time'])
                if w[1]==target and tag=='heavy' and w[0]=='node':
                    w[-1]=str(change['load'])
                lines.append(' '.join(w))
            deck=Deck('\n'.join(lines));levels=Plan(deck,plan)
            for r in map(json.loads,(root/'evidence'/(case+'.jsonl')).read_text().splitlines()):
                tape={tuple(row[:-1]):row[-1] for row in r['bounds']}
                trace=[]
                try:certify(deck,levels,tape.__getitem__,trace)
                except ValueError as e:
                    require(str(e).startswith('readout ') and trace[-1][1]==target and trace[-1][-1]<0,'unexpected failure')
                    count+=1
                else:raise RuntimeError('false positive '+case+' '+tag)
    require(count==170,'missing rejection')
    require(spice_pairs==61,'simulator count')
    print(spice_pairs,'original ngspice pairs and ten changed pairs checked from saved summaries')
    print(count,'changed-deck band checks refused on readout with unchanged device answers')

if __name__=='__main__':
    verify(Path(sys.argv[1])) if len(sys.argv)>1 else verify()
    false_decks()
