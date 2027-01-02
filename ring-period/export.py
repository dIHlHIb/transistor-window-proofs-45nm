"""Translate event enclosures to small Lean theorems. Uses no float rounding."""
from finish import *
import sys

def up(x):
    return int(-(-x//1))

def emit(folder,tag,sign):
    file=folder/(tag+'.hex')
    h,(time,y,z)=datafile(file)
    rail,temp,sec,c1,c2,H,r1,r2,dv,dt=h
    *_,(k1,k2,m1,m2)=certify(file,False,sign)
    V=Q('.17')+sign*Q('.000008')
    T=sign*Q('.004')
    def error(row):
        return row[0].mag()+row[3].mag()*abs(rail-V)+row[4].mag()*abs(temp-T)
    # Nat ticks for absolute coordinate errors, rounded up (10^-15 V)
    # and for 3*tau, rounded down (10^-6 ps).
    D=10**6
    a,b,c,d=[up(t.mag()*D) for t in (y[1],y[2],z[1],z[2])]
    Y,Z=[up(error(t)*10**15)+1 for t in (y,z)]
    U,W=invsolve(*[iv(Q(i,D)) for i in (a,b,c,d)],iv(Y),iv(Z))
    u,v=up(U.b)+1,up(W.b)+1
    lo=int((3*(H-error(time))*D)//1)
    hi=up(3*(H+error(time))*D)
    e,f=[3*up(t.mag()) for t in time[1:3]]
    q=10**9
    extra=up(Q(e*u+f*v,q))+2
    low,high=lo-extra,hi+extra
    A,B,E,F=[up(i*D) for i in (k1,k2,m1,m2)]
    print(f'''
namespace {tag.capitalize()}

def low : Nat := {low}
def high : Nat := {high}

-- Premises (in order) are the two mean-value row bounds for the
-- fixed point, then the lower and upper bounds for the clock.
def receipt (y z t : Nat) : Prop :=
  {D} * y ≤ {D*Y} + {a} * y + {b} * z ∧
  {D} * z ≤ {D*Z} + {c} * y + {d} * z ∧
  {q*lo} ≤ {q} * (t+1) + {e} * y + {f} * z ∧
  {q} * t ≤ {q*hi} + {e} * y + {f} * z

theorem clock (y z t : Nat) (h : receipt y z t) :
    low ≤ t ∧ t + 1 ≤ high := by
  unfold receipt at h
  have hy : y ≤ {u} := by omega
  have hz : z ≤ {v} := by omega
  unfold low high
  omega

-- Section X includes its boundary. The bridge must identify the
-- enclosed map with f there and transfer the scaled row estimates.
theorem viaMap {{X : Type}} (s : Section X) (x : X) (f : X → X)
    (bridge : {A} + {E} < {D} → {B} + {F} < {D} →
              2 * {A} ≤ {D} → 2 * {B} ≤ {D} → Contracts s f)
    (y z t : X → Nat)
    (trace : ∀ p, f p = p → receipt (y p) (z p) (t p)) :
    ∃ p, Conclusion s f p ∧ low ≤ t p ∧ t p + 1 ≤ high := by
  obtain ⟨p,hp⟩ := fixed s f x (bridge (by decide) (by decide) (by decide) (by decide))
  exact ⟨p,hp,clock _ _ _ (trace p hp.1)⟩

theorem width : 1000 * (high - low) < low := by decide
#print axioms viaMap
end {tag.capitalize()}''')

if __name__=='__main__':
    folder=Path(sys.argv[1])
    allcases(folder,False)
    print('import Return\nopen Return\nnamespace Oscillator')
    for tag,sign in [('family',0),('fast',1),('slow',-1)]: emit(folder,tag,sign)
    print('''
-- Monotone ordering of the three actual floor values is external.
theorem rectangle (fast slow t : Nat) (hf : Fast.low ≤ fast)
    (hs : slow + 1 ≤ Slow.high) (a : fast ≤ t) (b : t ≤ slow) :
    Fast.low ≤ t ∧ t + 1 ≤ Slow.high ∧
    1000 * (Slow.high - Fast.low) < Fast.low :=
  ⟨Nat.le_trans hf a, Nat.le_trans (Nat.succ_le_succ b) hs, by decide⟩

#print axioms rectangle
end Oscillator''')
