import Prefix
import Profile
namespace Addition
namespace Profile
def digitAt (s : String) (j : Nat) : Nat := (s.toUTF8[j]!).toNat - 48
def exact (b : Bool) (t : Nat) : Nat :=
  if t < 4568 then
    let s := if b then high else low
    let j := 4*(t/4)
    1000*digitAt s j + 100*digitAt s (j+1) + 10*digitAt s (j+2) + digitAt s (j+3)
  else 60
end Profile

def checked : Timing where
  start := 8000
  small := 1240
  fast := 1880
  recovery := 4568
  shape := Profile.exact
  settled := by intro b i h; simp [Profile.exact,Nat.not_lt.mpr h]
  duration := by decide

/-- supply in [970,975] mV. With the upper rail read as 975,
    the ≤60 error guarantee implies both logic thresholds. -/
theorem levels {x u : Int} (a : 970 ≤ u) (b : u ≤ 975) :
    (x ≤ 60 → 10*x ≤ 3*u) ∧ (975-x ≤ 60 → 7*u ≤ 10*x) := by omega

def Good (a b : BitStream) (v : Wave) (pins : Nat → Wire) (last t : Nat) :=
  value (digit a b) 32 + 2^32 * (carry a b 32).toNat = value a 32 + value b 32 ∧
    ∀ u, t ≤ u → (∀ i, i < 32 → v (pins i) u (digit a b i) ≤ 60) ∧
    v last u (carry a b 32) ≤ 60

theorem ripple (a b : BitStream) (v : Wave)
    (launch : Launch checked v a b)
    (cells : ∀ g ∈ graph, Applies checked v g) :
    Good a b v out 448 135328 := all33 checked v launch cells

theorem prefix32 (a b : BitStream) (v : Wave)
    (A : ∀ i, i < 32 → Stable v (2*i) (a i) 8000)
    (B : ∀ i, i < 32 → Stable v (2*i+1) (b i) 8000)
    (zero : Stable v 64 false 8000)
    (cells : ∀ g ∈ Tree.build 5 0 64, Applies checked v g) :
    Good a b v (fun i => Tree.w 0 i+11) (Tree.w 5 0+1) 36520 :=
  Tree.all33 checked v a b A B zero cells

/-- Compose the lower envelopes in the chronological order of the witness.
    The predicates include every closed slab of the specified prefix. -/
theorem late (C T : Nat → Wire → Prop) (short : Wire → Nat → Prop)
    (first : C 1 (c 1))
    (top : ∀ i, 1 ≤ i → i ≤ 31 → C i (c i) → T i (c i+11))
    (next : ∀ i, 1 ≤ i → i < 31 → T i (c i+11) → C (i+1) (c (i+1)))
    (last : T 31 (c 31+11) → short (c 32) 90920) :
    short 448 90920 ∧ 2*135328 ≤ 3*90920 ∧ 2*36520 < 90920 := by
  have h (n : Nat) (e : n < 31) : C (n+1) (c (n+1)) := by
    induction n with
    | zero => exact first
    | succ n ih =>
      exact next (n+1) (by omega) e (top (n+1) (by omega) (by omega) (ih (by omega)))
  exact ⟨last (top 31 (by decide) (by decide) (h 30 (by decide))), by decide, by decide⟩

/-- In the carry-out case the lower 31 slices hold a low carry. -/
theorem fixedLow (low high : Wire → Prop) (gnd : low 64)
    (left : ∀ i, i ≤ 31 → low (c i) → high (c i+11))
    (right : ∀ i, i < 31 → high (c i+4))
    (join : ∀ i, i < 31 → high (c i+11) → high (c i+4) → low (c (i+1))) :
    high 447 := by
  have h (i : Nat) (e : i ≤ 31) : low (c i) := by
    induction i with
    | zero => exact gnd
    | succ i ih => exact join i e (left i (by omega) (ih (by omega))) (right i e)
  exact left 31 (by decide) (h 31 (by decide))

theorem separation {top bottom arc simultaneous s₁ s₂ : Nat}
    (a : top ≤ 4784) (b : bottom ≤ 4836) (f : arc ≤ 752)
    (m : 5604 ≤ simultaneous) (l : s₁ ≤ 5428) (r : s₂ ≤ 5400) :
    max top bottom + arc + 16 ≤ simultaneous ∧ max s₁ s₂ + 176 ≤ simultaneous := by omega

/-- New words for the long-carry experiment and for the table comparison.
    In both experiments the old carry-out is false and the new one true. -/
def allBits : BitStream := fun _ => true
def only (n : Nat) : BitStream := fun i => decide (i = n)
def zeroWord : BitStream := fun _ => false
def oldA : BitStream := fun i => decide (i ≠ 0)
set_option maxRecDepth 4096 in
theorem named :
    value oldA 32 = 4294967294 ∧ value allBits 32 = 4294967295 ∧
    value (only 0) 32 = 1 ∧ value (only 31) 32 = 2147483648 ∧
    carry oldA zeroWord 32 = false ∧ carry allBits (only 0) 32 = true ∧
    carry zeroWord zeroWord 32 = false ∧ carry (only 31) (only 31) 32 = true ∧
    carry zeroWord (only 31) 32 = false ∧ carry (only 31) zeroWord 32 = false := by
  decide

#print axioms ripple
#print axioms prefix32
#print axioms late
#print axioms fixedLow
#print axioms separation
#print axioms named
end Addition
