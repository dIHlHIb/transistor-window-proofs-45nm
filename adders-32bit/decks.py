"""Read the graph exported by Lean. Check loading and expand MOS stamps."""
from pathlib import Path
from collections import Counter
import random,sys
def require(q,why):
    if not q:raise ValueError(why)
def read(text):
    ans={}
    for row in text.splitlines():
        f=row.split()
        if f[0] in ['tree','ripple']:
            name=f[0]
            require(name not in ans,'duplicate')
            gates={}
        elif f[0]=='outputs':
            pins=list(map(int,f[1:]))
            require(len(pins)==len(set(pins))==33 and all(p in gates for p in pins),'outputs')
            ans[name]=topo(name,gates,pins),pins
        else:
            y,op,a,b=f
            y,a,b=map(int,(y,a,b))
            require(y>=65 and y not in gates and 0<=a and op in ('I','N','L') and
                    (b==-1 if op=='I' else 0<=b!=a),'gate')
            gates[y]=(op,a,b)
    require(list(ans)==['ripple','tree'],'networks')
    return ans
def topo(name,g,pins):
    wires=set(range(65))
    order=[]
    fan=Counter(i for op,a,b in g.values() for i in [a,b] if i!=-1)
    while len(order)<len(g):
        n=len(order)
        for y,(op,a,b) in g.items():
            if y in wires or a not in wires or (b!=-1 and b not in wires):continue
            if op=='L':
                require(name=='ripple' and fan[y] in (1,3),'link load')
            else:require(fan[y]<=2,'small load')
            wires.add(y)
            order.append((y,op,a,b,fan[y]))
        require(len(order)>n,'cycle or missing driver')
    if name=='ripple':
        # Names used by the point certificates. Verify pin order on every slice.
        for i in range(32):
            a=2*i;b=a+1;k=64+12*i
            expected=[('I',a,-1),('I',b,-1),('N',k+1,k+2),('N',a,b),
                      ('N',k+3,k+4),('I',k+5,-1),('I',k,-1),('N',k,k+5),
                      ('N',k+7,k+6),('N',k+8,k+9),('N' if i==31 else 'L',k,k+3),
                      ('N',k+4,k+11) if i==31 else ('L',k+11,k+4)]
            require(all(g[k+j+1]==r for j,r in enumerate(expected)),'ripple pins')
            require([fan[k+j] for j in [1,2,3,4,11,12]]==[1,1,2,2,1,3 if i<31 else 0],'witness load')
        require(pins==[74+12*i for i in range(32)]+[448] and len(g)==384,'ripple endpoints')
    return order
def boolean(net,a,b):
    x={64:0}
    for j in range(32):
        x[j*2]=a>>j&1
        x[j*2+1]=b>>j&1
    for y,op,i,j,_ in net[0]:
        x[y]=1-x[i]*(1 if op=='I' else x[j])
    require(sum(x[y]<<j for j,y in enumerate(net[1]))==a+b,'addition')
    return x
def emit(text,path):
    for name,net in read(text).items():
        order,pins=net
        rng=random.Random(2718)
        for a,b in [(0,0),(2**32-1,2**32-1),(2**32-2,0),(2**32-1,1),(2**31,2**31)]+[
               (rng.getrandbits(32),rng.getrandbits(32)) for _ in range(256)]:
            boolean(net,a,b)
        mid=max(y for y,*_ in order)
        mos=[]
        cap=[]
        for y,op,a,b,_ in order:
            cap.append((y,960 if op=='L' else 240))
            mos.append(('P',y,a,'VDD'))
            if op=='I':mos.append(('N',y,a,64))
            else:
                mid+=1
                mos.extend([('P',y,b,'VDD'),('N',y,a,mid),('N',mid,b,64)])
                cap.append((mid,50))
        lines=['# gate: output op A B fanout','gates '+str(len(order))]
        lines+=[' '.join(map(str,r)) for r in order]
        lines+=['outputs '+' '.join(map(str,pins)),'# shunts: node fF','caps '+str(len(cap))]
        lines+=['%d %d'%r for r in cap]
        lines+=['# MOS: polarity D G S','mos '+str(len(mos))]
        lines+=[' '.join(map(str,r)) for r in mos]
        (path/(name+'.net')).write_text('\n'.join(lines)+'\n')
        print(name,len(order),'gates',len(mos),'devices',len(cap),'dynamic nodes',
              'fanout',dict(sorted(Counter(z[-1] for z in order).items())))
if __name__=='__main__':emit(Path(sys.argv[1]).read_text(),Path(sys.argv[2]))
