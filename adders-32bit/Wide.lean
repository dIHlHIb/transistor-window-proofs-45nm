import Final
namespace Addition.Wide
/-- For each of the twelve bands, y is the two-column table of errors.
    A high error uses the top of this supply band less 8 mV. -/
def band (y : Bool → Nat → Nat) : Timing where
  start := 8000
  small := 1600
  fast := 2200
  recovery := 5104
  shape := fun b t => if t < 5104 then y b (t/8) else 60
  settled := by intro b t h; simp [Nat.not_lt.mpr h]
  duration := by decide

private theorem timeAt (p : Timing) (a : p.start = 8000) (b : p.small = 1600)
    (c : p.fast = 2200) (d : p.recovery = 5104) : stop p = 157504 := by
  unfold stop clock
  rw [a,b,c,d]

theorem ripple (y : Bool → Nat → Nat) (a b : BitStream) (v : Wave)
    (launch : Launch (band y) v a b)
    (cells : ∀ g ∈ graph, Applies (band y) v g) :
    Good a b v out 448 157504 := by
  have r := all33 (band y) v launch cells
  have time := timeAt (band y) rfl rfl rfl rfl
  refine ⟨r.1, fun u hu => r.2 u ?_⟩
  exact Nat.le_trans (Nat.le_of_eq time) hu

/-- Stable low and high bands suffice for a second prefix check. -/
def broad : Timing where
  start := 8000
  small := 1112
  fast := 3976
  recovery := 2224
  shape := fun _ _ => 60
  settled := by intros; exact Nat.le_refl _
  duration := by decide

theorem prefix32 (a b : BitStream) (v : Wave)
    (A : ∀ i, i < 32 → Stable v (2*i) (a i) 8000)
    (B : ∀ i, i < 32 → Stable v (2*i+1) (b i) 8000)
    (zero : Stable v 64 false 8000)
    (cells : ∀ g ∈ Tree.build 5 0 64, Applies broad v g) :
    Good a b v (fun i => Tree.w 0 i+11) (Tree.w 5 0+1) 33576 :=
  Tree.all33 broad v a b A B zero cells

theorem levels {x u h : Int} (a : 970 ≤ u) (b : u ≤ h) :
    (x-25 ≤ 60 → 10*x ≤ 3*u) ∧ (h-40-x ≤ 60 → 7*u ≤ 10*x) ∧
    (x ≤ 60 → 10*x ≤ 3*u) ∧ (h-8-x ≤ 60 → 7*u ≤ 10*x) := by omega
#print axioms ripple
#print axioms prefix32
#print axioms levels
end Addition.Wide
