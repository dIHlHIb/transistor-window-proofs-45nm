"""A static data figure of the carry-out windows, derived from mis.log."""
from pathlib import Path
import re
src=Path('mis.log').read_text()
pairs={int(i):(int(a),int(b)) for i,a,b in re.findall(r'^carry (\d) 8000 half \[(\d+),(\d+)\]',src,re.M)}
sta,late,gap=map(int,re.search(r'STA upper (\d+) MIS lower (\d+) gap (\d+)',src).groups())
if gap<=0 or late!=pairs[1][0] or gap!=late-sta:raise ValueError('no gap')
ink='#12263a';muted='#526476';blue='#16647c';red='#ac4328'
svg=['<svg xmlns="http://www.w3.org/2000/svg" width="950" height="378" viewBox="0 0 950 378" role="img" aria-labelledby="title">',
     '<title id="title">Carry-out first half-supply contacts in ps. Both rising inputs are slower than either alone.</title>',
     '<rect width="950" height="378" fill="#f8fafb"/>']
def label(x,y,s,n=16,fill=ink,w=400,anchor='start'):
    svg.append(f'<text x="{x}" y="{y}" font-family="system-ui,sans-serif" font-size="{n}" font-weight="{w}" fill="{fill}" text-anchor="{anchor}">{s}</text>')
def line(x,y,z,t,color,width=1,style=''):
    svg.append(f'<line x1="{x}" y1="{y}" x2="{z}" y2="{t}" stroke="{color}" stroke-width="{width}" {style}/>')
def X(ps):return round(195+(ps-4800)*.58,2)
label(28,36,'When does carry-out first reach half supply?',23,ink,650)
label(28,63,'Ripple adder   /   lower 31 bits held at zero   /   8 ns rising ramps   /   time from launch in ps',15,muted)
for ps in range(4800,6001,200):
    line(X(ps),86,X(ps),307,'#d2dee3')
    label(X(ps),331,str(ps),14,muted,400,'middle')
for i,j in enumerate([0,2,1]):
    a,b=pairs[j];y=116+54*i;color=red if j==1 else blue
    label(28,y+6,['Only A rises','Only B rises','Both rise'][i],17,ink,550)
    line(X(a),y,X(b),y,color,22)
    label((X(a)+X(b))/2,y+5,f'{a} – {b}',15,'white',650,'middle')
line(X(sta),90,X(sta),298,ink,1.5,'stroke-dasharray="4 4"')
label(28,286,'Table prediction',17,ink,550)
line(X(5334.94),271,X(5334.94),293,ink,4)
label(X(5334.94)-10,287,'5334.94',15,ink,600,'end')
label(X(sta)+8,287,f'{sta} upper bound',15,ink,600)
label(28,361,f'Each bar encloses a first contact. The earliest double-switch time exceeds the table upper bound by {gap} ps.',15,muted)
Path('timing.svg').write_text('\n'.join(svg+['</svg>'])+'\n')
