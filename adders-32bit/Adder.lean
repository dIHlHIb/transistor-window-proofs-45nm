import Std
/- All numbers below are natural numbers, in ps and mV. A reading is a
   bound on signed distance from a rail over the WHOLE closed 1 ps slab,
   clamped below at 0 and rounded up. A waveform can be very nonmonotone. -/
namespace Addition
abbrev Wire := Nat
abbrev BitStream := Nat → Bool
abbrev Wave := Wire → Nat → Bool → Nat

def negAnd (a b : Bool) := !(a && b)
def prop (a b : Bool) := negAnd (!a) (!b)
def ng (a b : Bool) := negAnd a b
def nx (a b : Bool) := negAnd (prop a b) (ng a b)
def sum (a b c : Bool) :=
  negAnd (negAnd c (nx a b)) (negAnd (!c) (!(nx a b)))
def step (a b c : Bool) := negAnd (negAnd c (prop a b)) (ng a b)
def carry (a b : BitStream) : BitStream
  | 0 => false
  | i+1 => step (a i) (b i) (carry a b i)
def digit (a b : BitStream) (i : Nat) := sum (a i) (b i) (carry a b i)

def value (x : BitStream) : Nat → Nat
  | 0 => 0
  | i+1 => value x i + 2^i * (x i).toNat

theorem full (a b c : Bool) :
    (sum a b c).toNat + 2 * (step a b c).toNat =
      a.toNat + b.toNat + c.toNat := by decide +revert

theorem arithmetic (a b : BitStream) (n : Nat) :
    value (digit a b) n + 2^n * (carry a b n).toNat =
      value a n + value b n := by
  induction n with
  | zero => rfl
  | succ n ih =>
    have f := congrArg (fun m => 2^n * m) (full (a n) (b n) (carry a b n))
    simp only [Nat.mul_add, ← Nat.mul_assoc, ← Nat.pow_succ] at f
    simp only [value, digit, carry]
    rw [Nat.add_assoc, f]
    omega

structure Timing where
  start : Nat
  small : Nat
  fast : Nat
  recovery : Nat
  shape : Bool → Nat → Nat
  settled (b : Bool) {i : Nat} : recovery ≤ i → shape b i ≤ 60
  duration : 2*small ≤ recovery

variable (p : Timing) (v : Wave)
def Stable (v : Wave) (w : Wire) (bit : Bool) (t : Nat) :=
  ∀ u, t ≤ u → v w u bit ≤ 60
def Holds (w : Wire) (bit : Bool) (t : Nat) :=
  ∀ u, t ≤ u → v w u bit ≤ p.shape bit (u-t)

theorem delay {v : Wave} {w : Wire} {b : Bool} {i j : Nat}
    (h : Stable v w b i) (d : i ≤ j) : Stable v w b j :=
  fun u l => h u (Nat.le_trans d l)
theorem read {p : Timing} {v : Wave} {w : Wire} {b : Bool} {i : Nat}
    (h : Holds p v w b i) : Stable v w b (i+p.recovery) := by
  intro u l
  exact Nat.le_trans (h u (by omega)) (p.settled b (by omega))

inductive Gate where
 | inv (a y : Wire)
 | nand (a b y : Wire)
 | link (a b y : Wire)
deriving Repr

def Applies : Gate → Prop
 | .inv a y => ∀ x t, Stable v a x t → Stable v y (!x) (t+p.small)
 | .nand a b y =>
    ∀ x z t, Stable v a x t → Stable v b z t → Stable v y (negAnd x z) (t+p.small)
 | .link a b y =>
    ∀ x z t, Holds p v a x t → Stable v b z t → Holds p v y (negAnd x z) (t+p.fast)

def c (i : Nat) := 64 + 12*i
def out (i : Nat) := c i+10

def block (i : Nat) : List Gate :=
  let a := 2*i
  let b := 2*i+1
  let k := c i
  [.inv a (k+1), .inv b (k+2), .nand (k+1) (k+2) (k+3), .nand a b (k+4),
   .nand (k+3) (k+4) (k+5), .inv (k+5) (k+6), .inv k (k+7),
   .nand k (k+5) (k+8), .nand (k+7) (k+6) (k+9),
   .nand (k+8) (k+9) (out i),
   if i = 31 then .nand k (k+3) (k+11) else .link k (k+3) (k+11),
   if i = 31 then .nand (k+4) (k+11) (c (i+1)) else .link (k+11) (k+4) (c (i+1))]

def graph := (List.range 32).flatMap block
def clock (i : Nat) := p.start + 2*p.small + i*(2*p.fast)
def stop := clock p 31 + p.recovery + 3*p.small

structure Launch (a b : BitStream) : Prop where
  A : ∀ i, i < 32 → Stable v (2*i) (a i) p.start
  B : ∀ i, i < 32 → Stable v (2*i+1) (b i) p.start
  zero : Holds p v (c 0) false (clock p 0)

theorem slice {a b : BitStream} {i : Nat} (hi : i < 32)
    (source : Launch p v a b) (cells : ∀ g ∈ graph, Applies p v g)
    (cin : Holds p v (c i) (carry a b i) (clock p i)) :
    Stable v (out i) (digit a b i) (clock p i+p.recovery+3*p.small) ∧
    (i ≠ 31 → Holds p v (c (i+1)) (carry a b (i+1)) (clock p (i+1))) ∧
    (i = 31 → Stable v (c (i+1)) (carry a b (i+1)) (clock p i+p.recovery+2*p.small)) := by
  have law : ∀ g ∈ block i, Applies p v g :=
    fun g h => cells g (List.mem_flatMap.mpr ⟨i,List.mem_range.mpr hi,h⟩)
  simp only [block, List.forall_mem_cons, List.not_mem_nil, false_implies, implies_true, and_true] at law
  obtain ⟨na,nb,hp,hg,hn,hx,hc,hl,hr,hs,ht,hu⟩ := law
  simp only [Applies] at na nb hp hg hn hx hc hl hr hs
  have A := source.A i hi
  have B := source.B i hi
  have P := hp _ _ _ (na _ _ A) (nb _ _ B)
  have G := hg _ _ _ A B
  have N := hn _ _ _ P (delay G (by omega))
  have X := hx _ _ N
  have J := p.duration
  have C := read cin
  have L := hl _ _ _ C (delay N (by unfold clock; omega))
  have R := hr _ _ _ (hc _ _ C) (delay X (by unfold clock; omega))
  refine ⟨delay (hs _ _ _ (delay L (by omega)) R) (by omega), ?_, ?_⟩
  · intro m
    simp only [if_neg m, Applies] at ht hu
    have T := ht _ _ _ cin (delay P (by unfold clock; omega))
    have U := hu _ _ _ T (delay G (by unfold clock; omega))
    rw [show clock p (i+1) = clock p i + p.fast + p.fast by
      simp only [clock, Nat.succ_mul]; omega]
    exact U
  · intro m
    simp only [if_pos m, Applies] at ht hu
    have T := ht _ _ _ C (delay P (by unfold clock; omega))
    rw [carry,step,show ∀ x y, negAnd x y = negAnd y x by decide]
    exact delay (hu _ _ _ (delay G (by unfold clock; omega)) T) (by omega)

theorem all33 {a b : BitStream} (source : Launch p v a b)
    (cells : ∀ g ∈ graph, Applies p v g) :
    value (digit a b) 32 + 2^32 * (carry a b 32).toNat = value a 32 + value b 32 ∧
    ∀ u, stop p ≤ u →
      (∀ i, i < 32 → v (out i) u (digit a b i) ≤ 60) ∧
      v (c 32) u (carry a b 32) ≤ 60 := by
  have chain (i : Nat) (hi : i < 32) : Holds p v (c i) (carry a b i) (clock p i) := by
    induction i with
    | zero => exact source.zero
    | succ i ih =>
      exact (slice p v (by omega) source cells (ih (by omega))).2.1 (by omega)
  refine ⟨arithmetic a b 32, ?_⟩
  intro u hu
  unfold stop at hu
  constructor
  · intro i hi
    have l := (slice p v hi source cells (chain i hi)).1
    have h : clock p i ≤ clock p 31 :=
      Nat.add_le_add_left (Nat.mul_le_mul_right _ (show i ≤ 31 by omega)) _
    exact l u (by omega)
  · have l := (slice p v (i:=31) (by decide) source cells (chain 31 (by decide))).2.2 rfl
    exact l u (by omega)

#print axioms arithmetic
#print axioms all33
end Addition
