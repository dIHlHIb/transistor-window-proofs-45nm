import Final

namespace Addition.Forest

/-- Each wire has two bounds on its entire time history, selected by
    its final bit. No monotonicity condition on the trajectory. -/
def Fits (v p : Wave) (w : Wire) (b : Bool) := ∀ t, v w t b ≤ p w t b
def Transfer (v p : Wave) : Gate → Prop
  | .inv a y => ∀ i, Fits v p a i → Fits v p y (!i)
  | .nand a b y =>
      ∀ i j, Fits v p a i → Fits v p b j → Fits v p y (negAnd i j)
  | .link _ _ _ => False

/-- The graph proof can be instantiated in the algebra of entire
    histories. In this use of the graph induction its clock is constant.
    All real timing is in the profiles and the numerical Transfer tests. -/
private def once : Timing where
  start := 0
  small := 0
  fast := 0
  recovery := 0
  shape := fun _ _ => 60
  settled := by intros; exact Nat.le_refl _
  duration := by decide

private noncomputable def flag (v p : Wave) : Wave := by
  classical
  exact fun w _ b => if Fits v p w b then 0 else 61

variable {v p : Wave}

private theorem holds {w t : Nat} {b : Bool} :
    Stable (flag v p) w b t ↔ Fits v p w b := by
  classical
  constructor
  · intro h
    have read := h t (Nat.le_refl _)
    by_cases ok : Fits v p w b
    · exact ok
    · simp [flag,ok] at read
  · intro ok u _
    simp [flag,ok]

private theorem transfer {g : Gate} (h : Transfer v p g) : Applies once (flag v p) g := by
  cases g with
  | inv a y =>
    intro i t hi
    exact holds.mpr (h i (holds.mp hi))
  | nand a b y =>
    intro i j t hi hj
    exact holds.mpr (h i j (holds.mp hi) (holds.mp hj))
  | link a b y => exact False.elim h

def pin (i : Nat) := Tree.w 0 i + 11
def last := Tree.w 5 0 + 1

theorem compose (a b : BitStream) (v p : Wave) (T : Nat)
    (A : ∀ i, i < 32 → Fits v p (2*i) (a i))
    (B : ∀ i, i < 32 → Fits v p (2*i+1) (b i))
    (zero : Fits v p 64 false)
    (cells : ∀ g ∈ Tree.build 5 0 64, Transfer v p g)
    (sumBound : ∀ i, i < 32 → ∀ s, Stable p (pin i) s T)
    (outBound : ∀ s, Stable p last s T) :
    Good a b v pin last T := by
  have all := Tree.all33 once (flag v p) a b
    (fun i hi => holds.mpr (A i hi)) (fun i hi => holds.mpr (B i hi)) (holds.mpr zero)
    (fun g hg => transfer (cells g hg))
  obtain ⟨S,C⟩ := all.2 0 (by decide)
  refine ⟨all.1, fun u hu => ⟨fun i hi => ?_, ?_⟩⟩
  · have fit : Fits v p (pin i) (digit a b i) :=
      (holds (t := 0)).mp (fun _ _ => S i hi)
    exact Nat.le_trans (fit u) (sumBound i hi _ u hu)
  · have fit : Fits v p last (carry a b 32) :=
      (holds (t := 0)).mp (fun _ _ => C)
    exact Nat.le_trans (fit u) (outBound _ u hu)

def stop := 18144
theorem all33 (a b : BitStream) (v p : Wave)
    (A : ∀ i, i < 32 → Fits v p (2*i) (a i))
    (B : ∀ i, i < 32 → Fits v p (2*i+1) (b i))
    (zero : Fits v p 64 false)
    (cells : ∀ g ∈ Tree.build 5 0 64, Transfer v p g)
    (sumBound : ∀ i, i < 32 → ∀ s, Stable p (pin i) s stop)
    (outBound : ∀ s, Stable p last s stop) :
    Good a b v pin last 18144 := compose a b v p stop A B zero cells sumBound outBound

set_option maxRecDepth 4096 in
theorem witness :
    digit oldA zeroWord 31 = true ∧ digit allBits (only 0) 31 = false ∧
    pin 31 = 1445 ∧ 2*18144 ≤ 3*13112 ∧ 5*18144 < 90920 := by decide

#print axioms all33
#print axioms witness
end Addition.Forest
