"""Late output or wrong bit? Q at L and at 100 ps for the failing pulses, both solvers.
Simulation only. Reads the supplied records, needs the simulation build."""
from sim import *
def main():
    r=lambda n:json.loads((Path('results')/(n+'.json')).read_text())
    s,k,c=r('search'),r('confirmed'),r('closer')
    first={g:(s[g]['input'],k[g]['fail']) for g in ('setup','cq')}
    first.update({g:(c[g]['input'],c[g]['confirmed']['fail']) for g in ('hold','pair')})
    rows=[(g,*first[g]) for g in ('setup','hold','cq','pair')]
    # The same inputs with a slightly larger relaxation.
    rows+=[('setup',first['setup'][0],t) for t in ([22.,6,90],[21.5,6,90])]
    rows+=[('hold',first['hold'][0],[62,-7.32,90]),('pair',first['pair'][0],[48.6,-7.4,90])]
    for g,(b,z,a),t in rows:
        for mode in ('rk','trap'):
            ts,y=sim(b,z,*t,.015625,mode,a)
            q=[1000*v for v in y[4::6]]
            print(f'{g:6s} data {b} S,H,L = {t[0]:.3f} {t[1]:.3f} {t[2]:.3f} {mode:4s} Q(L) {q[ts.index(t[2])]:8.2f}  Q(100) {q[-1]:8.2f} mV',flush=True)
if __name__=='__main__':main()
