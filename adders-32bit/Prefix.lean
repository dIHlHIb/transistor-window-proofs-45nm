import Adder
namespace Addition.Tree
open Addition
def w (d i : Nat) := 1000 + 512*d + 14*i

/-- Explicit fanout-two circuit. Each interval starts at bit i, has 2^d
    bits and receives an incoming wire z in the downward pass. -/
def build : Nat → Nat → Wire → List Gate
  | 0, i, z =>
    let k := w 0 i
    let a := 2*i
    let b := 2*i+1
    [.inv a (k+2), .inv b (k+3), .nand (k+2) (k+3) k,
     .nand a b (k+4), .inv (k+4) (k+1),
     .nand (k+2) (k+3) (k+5), .nand (k+5) (k+4) (k+6),
     .inv (k+6) (k+7), .inv z (k+8), .nand z (k+6) (k+9),
     .nand (k+8) (k+7) (k+10), .nand (k+9) (k+10) (k+11)]
  | d+1, i, z =>
    let k := w (d+1) i
    let l := w d i
    let h := w d (i+2^d)
    [.nand l h (k+2), .inv (k+2) k, .nand h (l+1) (k+3),
     .inv (h+1) (k+4), .nand (k+3) (k+4) (k+1),
     .inv z (k+5), .inv (k+5) (k+6),
     .nand z l (k+7), .inv (l+1) (k+8), .nand (k+7) (k+8) (k+9)] ++
    build d i (k+6) ++ build d (i+2^d) (k+9)

def P (a b : BitStream) : Nat → Nat → Bool
 | 0, i => prop (a i) (b i)
 | d+1, i => !negAnd (P a b d i) (P a b d (i+2^d))
def G (a b : BitStream) : Nat → Nat → Bool
 | 0, i => !ng (a i) (b i)
 | d+1, i => negAnd (negAnd (P a b d (i+2^d)) (G a b d i)) (!(G a b d (i+2^d)))
def send (p g x : Bool) := negAnd (negAnd x p) (!g)

theorem combine (l g h r x : Bool) :
   send (!negAnd l h) (negAnd (negAnd h g) (!r)) x =
     send h r (send l g x) := by decide +revert

theorem prefixCarry (a b : BitStream) (d i : Nat) :
    send (P a b d i) (G a b d i) (carry a b i) = carry a b (i+2^d) := by
  induction d generalizing i with
  | zero => simp [send,P,G,carry,step]
  | succ d ih =>
    rw [P,G,combine,ih i,ih (i+2^d),Nat.pow_succ]
    congr 1
    omega

variable (p : Timing) (v : Wave) (a b : BitStream)

def upTime : Nat → Nat
 | 0 => p.start+2*p.small
 | d+1 => upTime d + 2*p.small

def left : Nat → Nat
 | 0 => 3*p.small
 | d+1 => left d + 2*p.small

structure Result (d i : Nat) (z : Wire) : Prop where
  pass : Stable v (w d i) (P a b d i) (upTime p d)
  gen : Stable v (w d i+1) (G a b d i) (upTime p d)
  down : ∀ t, p.start + 3*p.small ≤ t → upTime p d ≤ t+2*p.small → Stable v z (carry a b i) t →
    ∀ j, i ≤ j → j < i+2^d → Stable v (w 0 j+11) (digit a b j) (t+left p d)

theorem visit (A : ∀ i, i < 32 → Stable v (2*i) (a i) p.start)
    (B : ∀ i, i < 32 → Stable v (2*i+1) (b i) p.start)
    (d i z : Nat) (fit : i+2^d ≤ 32)
    (ok : ∀ g ∈ build d i z, Applies p v g) : Result p v a b d i z := by
  induction d generalizing i z with
  | zero =>
    simp only [build,List.forall_mem_cons,List.not_mem_nil,false_implies,implies_true,and_true,Applies] at ok
    obtain ⟨na,nb,hp,hg,ig,cp,hn,hx,hc,hl,hr,hs⟩ := ok
    have pa := A i fit
    have pb := B i fit
    have ua := na _ _ pa
    have ub := nb _ _ pb
    have ngate := hg _ _ _ pa pb
    have n := hn _ _ _ (cp _ _ _ ua ub) (delay ngate (by omega))
    have x := hx _ _ n
    constructor
    · exact delay (hp _ _ _ ua ub) (by simp [upTime]; omega)
    · exact delay (ig _ _ ngate) (by simp [upTime]; omega)
    · intro t ht top cin j lo hi
      simp only [upTime] at top
      have same : j = i := by simp at hi; omega
      subst j
      have l := hl _ _ (t+p.small) (delay cin (by omega)) (delay n (by omega))
      have r := hr _ _ (t+p.small) (delay (hc _ _ cin) (by omega)) (delay x (by omega))
      exact delay (hs _ _ _ (delay l (by omega)) r) (by rw [left]; omega)
  | succ d ih =>
    rw [Nat.pow_succ] at fit
    simp only [build,List.forall_mem_append,List.forall_mem_cons,List.not_mem_nil,
      false_implies,implies_true,and_true,Applies] at ok
    obtain ⟨⟨⟨np,hp,nx,ngt,hg,ci,cl,nd,nl,cr⟩,low⟩,high⟩ := ok
    have l := ih i _ (by omega) low
    have h := ih (i+2^d) _ (by omega) high
    constructor
    · exact delay (hp _ _ (np _ _ _ l.pass h.pass)) (by rw [upTime]; omega)
    · exact delay (hg _ _ _ (nx _ _ _ h.pass l.gen) (ngt _ _ h.gen)) (by rw [upTime]; omega)
    · intro t ht top cin j lo hi
      rw [upTime] at top
      rw [Nat.pow_succ] at hi
      rw [left]
      by_cases q : j < i+2^d
      · have dd := cl _ _ (ci _ _ cin)
        rw [Bool.not_not] at dd
        have call := l.down _ (by omega) (by omega) dd j lo q
        exact delay call (by omega)
      · have mid := cr _ _ _ (nd _ _ _ cin (delay l.pass (by omega)))
                    (delay (nl _ _ l.gen) (by omega))
        have m : Stable v (w (d+1) i+9) (carry a b (i+2^d)) (t+p.small+p.small) := by
          rw [← prefixCarry]
          exact mid
        have call := h.down _ (by omega) (by omega) m j (by omega) (by omega)
        exact delay call (by omega)

theorem all33 (A : ∀ i, i < 32 → Stable v (2*i) (a i) p.start)
    (B : ∀ i, i < 32 → Stable v (2*i+1) (b i) p.start)
    (ground : Stable v 64 false p.start)
    (ok : ∀ g ∈ build 5 0 64, Applies p v g) :
    value (digit a b) 32 + 2^32 * (carry a b 32).toNat = value a 32 + value b 32 ∧
    ∀ t, p.start + 23*p.small ≤ t →
      (∀ i, i<32 → v (w 0 i+11) t (digit a b i) ≤ 60) ∧
      v (w 5 0+1) t (carry a b 32) ≤ 60 := by
  have r := visit p v a b A B 5 0 64 (by decide) ok
  have pass : G a b 5 0 = carry a b 32 := by
    have eq := prefixCarry a b 5 0
    simpa [send,negAnd,carry] using eq
  refine ⟨arithmetic a b 32, ?_⟩
  intro t ht
  constructor
  · intro i hi
    have call := r.down (upTime p 4) (by simp [upTime]; omega) (by rw [upTime]; omega) (delay ground (by simp [upTime]; omega))
      i (Nat.zero_le _) hi
    exact call t (by simp [upTime,left]; omega)
  · rw [← pass]
    exact r.gen t (by simp [upTime]; omega)
#print axioms all33
end Addition.Tree
