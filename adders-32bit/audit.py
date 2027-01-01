"""Cross-check published numbers. No device proof can be inferred from logs alone."""
from fractions import Fraction
from pathlib import Path
import re

def check(ok, message):
    if not ok:
        raise ValueError(message)

def log(name):
    return Path(name+'.log').read_text()

def hit(pattern, data):
    m=re.search(pattern,data,re.M)
    if not m:
        raise ValueError(pattern)
    return tuple(map(int,m.groups()))

def transfers(rows,L,F,R):
    logic=set()
    link=set()
    for kind,f,pins,t,tail in re.findall(r'^(logic|link) (\d) (\d\d) (\d+) tail (-?\d+)$',rows,re.M):
        check(int(tail)<=60,'settled')
        if kind=='logic':
            check(int(t)<=L,'logic')
            logic.add((int(f),pins))
        else:
            check(int(t)<=F,'link')
            link.add((int(f),pins))
    check(logic=={(f,a+b) for f in range(3) for a in '01' for b in '012'},'logic coverage')
    check(link=={(f,a+b) for f in [1,3] for a in '01' for b in '01'},'link coverage')
    r,t,n=hit(r'^recovery (\d+) stop (\d+) steps \d+ loops (\d+)$',rows)
    check(n==38 and 2*L<=R and r<=R and t==8000+5*L+62*F+r,'timing')
    return 8000+5*L+62*F+R

ripple=transfers(log('upper'),1240,1880,4568)
check(ripple==135328,'ripple')
early,=hit(r'below 70% through (\d+) ps',log('early2'))
middle,=hit(r'below 70% through (\d+) ps',log('early'))
other,=hit(r'below 70% through (\d+) ps',log('early8'))
check((early,middle,other)==(90920,90716,90304) and 2*ripple<=3*min(early,middle,other),'ripple examples')
check(Fraction(ripple,early)<Fraction('1.489'),'ripple ratio')

text=log('forest8')
seen={}
for i,w,d0,l0,d1,l1 in re.findall(
        r'^output (\d+) wire (\d+) 0 mid \d+ stable (\d+) tail (\d+) 1 mid \d+ stable (\d+) tail (\d+)$',text,re.M):
    i,w,d0,l0,d1,l1=map(int,(i,w,d0,l0,d1,l1))
    check(i not in seen and w==(3561 if i==32 else 1011+14*i),'prefix output')
    check(max(l0,l1)<=60,'tail')
    seen[i]=max(d0,d1)
check(set(seen)==set(range(33)),'prefix coverage')
tree=max(seen.values())
t,lo=hit(r'sum31 above 30% through (\d+) ps \[(\d+),',log('treepoint8'))
check((tree,t)==(18144,13112) and 10*lo>3*970,'prefix example')
check(Fraction(tree,t)<Fraction('1.384') and early>5*tree,'prefix ratios')
print('All 33 outputs, ps. Ripple',early,ripple,'prefix',t,tree)

rows=log('wide-upper').split('supply ')[1:]
bands=list(range(970,1030,5))
check(len(rows)==len(bands),'bands')
for v,row in zip(bands,rows):
    check(row.startswith(f'[{v},{v+5}]\n'),'supply')
    check(transfers(row,1600,2200,5104)==157504,'wide ripple')
records=re.findall(r'^band (\d+) (\d+) logic (\d+) link (\d+) failures 0$',log('wide'),re.M)
check([(int(x),int(y)) for x,y,_,_ in records]==[(v,v+5) for v in bands],'wide checks')
check(max(int(t) for _,_,_,t in records)==3976,'wide links')
check(8000+23*max(int(t) for _,_,t,_ in records)==33576,'wide prefix')
print('All 12 wider supply bands and transfer times agree')

data=log('mis')
def rows_for(label):
    ans={}
    for i,s,lo,hi,dl,dh,sl,sh in re.findall(
        '^'+label+r' (\d) (\d+) half \[(\d+),(\d+)\] delay \[(-?\d+),(-?\d+)\] slew \[(-?\d+),(-?\d+)\]$',data,re.M):
        i,s,lo,hi,dl,dh,sl,sh=map(int,(i,s,lo,hi,dl,dh,sl,sh))
        check((lo,hi)==(s//2+dl,s//2+dh) and dl<=dh and sl<=sh,'interval')
        ans[i,s]=(lo,hi,dl,dh,sl,sh)
    return ans
for name,gap in [('loaded-G',232),('carry',176),('table',284)]:
    cols=rows_for(name)
    check(cols[1,8000][0]-max(cols[j,8000][1] for j in (0,2))==gap,name)
a,b=cols[0,8000],cols[2,8000]
first,last=min(a[4],b[4])//500,(max(a[5],b[5])+499)//500
pred=max(a[1],b[1])+max(cols[3,i*500][3] for i in range(first,last+1))
real=rows_for('carry')[1,8000][0]
check((pred,real,real-pred)==(5588,5604,16),'table separation')
print('Enclosed STA upper',pred,'simultaneous lower',real,'gap',real-pred,'ps')
