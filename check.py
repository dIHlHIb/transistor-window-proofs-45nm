"""The proof rules. Only integer mV, micro-fC, micro-mA and fs."""
from dataclasses import dataclass
from pathlib import Path
import re

def need(p,why):
    if not p: raise ValueError(why)

def rows(text, lengths):
    for line in text.splitlines():
        w=line.partition('#')[0].split()
        if not w: continue
        need(w[0] in lengths and len(w)==lengths[w[0]],'syntax '+line)
        yield w

def number(s):
    need(re.fullmatch('-?[0-9]{1,6}',s),'integer '+s)
    return int(s)

def bounds(a,b):
    need(a<=b,'reversed interval')
    return a,b

def reflect(s,p):
    return p if s==1 else (-p[1],-p[0])

def add(a,b):
    return (a[0]+b[0],a[1]+b[1])

@dataclass(frozen=True)
class Node:
    launch: int
    start: tuple
    load: tuple

class Deck:
    def __init__(self,text):
        self.nodes,self.ramps,self.devices,self.tests={},{},[],[]
        settings={}
        names={'0','V'}
        for w in rows(text,dict(rail=3,temp=3,offset=2,ramp=4,node=7,mos=6,below=5,above=5)):
            tag=w[0]
            if tag in ['rail','temp','offset']:
                need(tag not in settings,'duplicate '+tag)
                settings[tag]=tuple(map(number,w[1:]))
            elif tag in ('node','ramp'):
                name=w[1]
                need(re.fullmatch('[a-zA-Z][a-zA-Z0-9_]*',name) and name not in names,'bad node')
                names.add(name)
                if tag=='node':
                    a,b,c,d=map(number,w[3:])
                    need(c>0 and w[2] in ('low','high'),'node')
                    self.nodes[name]=Node(1 if w[2]=='low' else -1,bounds(a,b),bounds(c,d))
                else:
                    t=number(w[3])
                    need(w[2] in ('up','down') and t>0,'ramp')
                    self.ramps[name]=(w[2]=='up',t)
            elif tag=='mos':
                n=number(w[5])
                need(w[1] in ('n','p') and n>0,'mos')
                self.devices.append((int(w[1]=='p'),w[2:5],n))
            else:
                k,t,u=map(number,w[2:])
                need(0<=t<=u,'window')
                self.tests.append((w[1],1 if tag=='below' else -1,k,t,u))
        self.rail=bounds(*settings['rail'])
        self.temp=bounds(*settings['temp'])
        self.offset,=settings['offset']
        need(0<self.rail[0]<=self.rail[1]<=1200 and 0<=self.temp[0]<=self.temp[1]<=85
             and 0<=self.offset<=100,'parameter domain')
        need(self.tests and self.devices and all(p in names for _,pins,_ in self.devices for p in pins)
             and all(k in self.nodes for k,*_ in self.tests),'unknown pin or missing test')
        self.end=max(z[-1] for z in self.tests)
        self.ready=max((t for _,t in self.ramps.values()),default=0)

class Plan:
    def __init__(self,deck,text):
        self.guard={}
        self.stages=[]
        for w in rows(text,dict(guard=7,drop=4)):
            name=w[1]
            node=deck.nodes[name]
            if w[0]=='guard':
                need(name not in self.guard and w[2] in ('+','-'),'duplicate/bad guard')
                s=1 if w[2]=='+' else -1
                a,b,c,d=map(number,w[3:])
                init=node.start if node.launch==s else add(deck.rail,reflect(-1,node.start))
                need(-500<=a<b<=init[0]<=init[1]<=c<d<=1700,'launch '+name)
                self.guard[name]=(s,a,b,c,d)
            else:
                self.stages.append((name,number(w[2]),number(w[3])))
        need(self.guard.keys()==deck.nodes.keys(),'missing guard')

def certify(deck,plan,device,trace):
    # s=+1 means x=voltage, s=-1 means x=rail minus voltage.
    guard=plan.guard
    ranges={n:(a,d) for n,(_,a,b,c,d) in guard.items()}
    def normalized(name,pol,late,own,span):
        if name in ('V','0') or name in deck.ramps:
            if name in deck.ramps:
                if not late: return (0,deck.rail[1])
                high=deck.ramps[name][0]
            else: high=name=='V'
            return deck.rail if high!=pol else (0,0)
        u=span if name==own else ranges[name]
        return u if guard[name][0]==1-2*pol else add(deck.rail,reflect(-1,u))

    def total(name,span,sign,q,late,precision=0):
        result=0
        for pol,pins,count in deck.devices:
            if name not in pins: continue
            ports=[normalized(p,pol,late,name,span) for p in pins]
            ports[1]=add(ports[1],(-deck.offset,deck.offset))
            ds=sign*guard[name][0]*(1-2*pol)
            for j,pin in enumerate(pins):
                if pin==name:
                    key=(pol,j,ds,q,*ports[0],*ports[1],*ports[2],precision)
                    result+=count*device(key)
        return result

    def wall(name,inner,outer,late,rate=None):
        sign=1 if outer>inner else -1
        span=(min(inner,outer),max(inner,outer))
        gain=deck.nodes[name].load[0]*abs(outer-inner)*1000
        for level in range(3):
            debit=total(name,(inner,inner),sign,1,late,level)
            debit+=total(name,(outer,outer),-sign,1,late,level)
            flow=rate if late else total(name,span,sign,0,False,level)
            spare=gain-debit-max(flow,0)*deck.end
            if spare>0: break
        trace.append(['return' if late else 'guard',name,inner,outer,gain,debit,flow,spare])
        need(spare>0,'charge wall '+str(trace[-1]))

    for name,(s,a,b,c,d) in guard.items():
        wall(name,b,a,False)
        wall(name,c,d,False)

    times={n:0 for n in guard}
    for name,inner,cap in plan.stages:
        low,old=ranges[name]
        need(low<inner<cap<old,'stage order')
        span=(inner,old)
        rate=0
        for level in range(3):
            rate=total(name,span,1,0,True,level)
            if rate<0 and (level>=1 or rate < -500000): break
        need(rate<0,'stage current '+str([name,inner,old,rate]))
        wall(name,inner,cap,True,rate)
        # If x never reaches inner, both endpoints still belong to span.
        cost=deck.nodes[name].load[1]*(old-inner)*1000
        cost+=total(name,span,1,1,True)+total(name,span,-1,1,True)
        need(cost>0,'inconsistent charge bounds')
        dt=(1000*cost)//(-rate)+1
        # Later stages use the tightened guards of all earlier stages.
        start=max(deck.ready*1000,max(times.values()))
        times[name]=start+dt
        trace.append(['drop',name,old,inner,cap,cost,rate,start,dt,times[name]])
        ranges[name]=low,cap
    for name,sgn,k,t,u in deck.tests:
        s,a,_,_,d=guard[name]
        cap=ranges[name][1] if times[name]<=t*1000 else d
        out=(a,cap) if s==1 else add(deck.rail,(-cap,-a))
        slack=sgn*k-reflect(sgn,out)[1]
        trace.append(['test',name,sgn,k,t,u,slack])
        need(slack>=0,'readout '+str(trace[-1])) # all outer walls are strict
