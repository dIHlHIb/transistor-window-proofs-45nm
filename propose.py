"""Untrusted starting levels for loaded static gates. Always checked from scratch."""
from check import Deck
from pathlib import Path
import sys

def suggest(deck):
    upper=deck.rail[1]
    lower=deck.rail[0]
    links={n:set() for n in deck.nodes}
    for _,(d,g,s),_ in deck.devices:
        if d in links and s in links and d!=s:
            links[d].add(s)
            links[s].add(d)
    limits={}
    for n,sgn,v,t,u in sorted(deck.tests,key=lambda z:z[3]):
        limits.setdefault(n,(sgn,v if sgn==1 else lower-v))
    guards=[]
    drops=[]
    for name,node in deck.nodes.items():
        s,cap=limits.get(name,(node.launch,125))
        symbol='+' if s>0 else '-'
        if s!=node.launch:
            left=(-235,-145) if links[name] else (-165,-25)
            right=(upper+40,upper+170)
            if cap<400:
                if not links[name]:
                    drops.append((name,460,490))
                else:
                    for mid in (510,340,245):
                        if mid>cap+45: drops.append((name,mid-15,mid))
                    for other in sorted(links[name]):
                        if other not in limits and deck.nodes[other].launch==s:
                            drops.append((other,55,85))
            drops.append((name,cap-min(25,max(14,cap//9)),cap))
        else:
            left=(-135,-80)
            right=(cap-min(70,max(31,cap//4)),cap)
        guards.append(f'guard {name} {symbol} '+' '.join(map(str,(*left,*right))))
    return '\n'.join(guards+[f'drop {n} {a} {b}' for n,a,b in drops])+'\n'

if __name__=='__main__':
    print(suggest(Deck(Path(sys.argv[1]).read_text())),end='')
