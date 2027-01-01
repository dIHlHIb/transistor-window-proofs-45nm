import Comparison

/- Instantiate at real-valued time, voltage and charge. A single contact
   list may include both voltage and charge coordinates. -/
namespace Window.Capture
open Line
variable {R I : Type} [Line R]

-- Strict comparison without adding a second order to the interface.
def Below (a b : R) := ¬ b ≤ a

def High (x : R → R) (z a b : R) :=
  ∀ t, Between a b t → z ≤ x t

structure Account (x : R → R) (a b k n : R) : Prop where
  limits : ∃ z whole part,
    Below z n ∧ k + whole ≤ n ∧ Below (z + part) n ∧
    (High x z a b → x b ≤ x a + whole) ∧
    ∀ u, Between a b u → High x z u b → x b ≤ x u + part

variable (cancel : ∀ a b c : R, a+c ≤ b+c → a ≤ b)
include cancel in
theorem strictAdvance {x : R → R} {a b k n : R}
    (start : Below (x a) k) (continuous : Crossings x)
    (row : Account x a b k n) : Below (x b) n := by
  intro bad
  obtain ⟨z,c,d,low,pay,reset,totalCost,suffix⟩ := row.limits
  have endHigh := trans ((total z n).resolve_right low) bad
  by_cases dip : ∃ t, Between a b t ∧ x t ≤ z
  · obtain ⟨t,ht,small⟩ := dip
    obtain ⟨u,hu,eq,above⟩ := continuous.last ht.2 small endHigh
    have h := suffix u ⟨trans ht.1 hu.1,hu.2⟩ above
    rw [eq] at h
    exact reset (trans bad h)
  · have above : High x z a b := fun t ht =>
      (total _ _).resolve_right fun h => dip ⟨t,ht,h⟩
    exact start (cancel _ _ _ (trans pay (trans bad (totalCost above))))

def Closed (ls : List I) (f : I → R → R) (p : I → R) (a b : R) :=
  ∀ t, Between a b t → ∀ j ∈ ls, f j t ≤ p j

-- A voltage face is excluded algebraically. Charges are estimated only
-- under the whole simultaneous box, including the other charge ceilings.
structure Barriers (ls : List I) (f : I → R → R) (p : I → R) (a b : R) : Prop where
  start : ∀ j ∈ ls, f j a ≤ p j
  atContact : ∀ t, Between a b t → Closed ls f p a t →
    ∀ j ∈ ls, f j t = p j →
      False ∨ ∃ k, Below (f j a) k ∧ Account (f j) a t k (p j)

include cancel in
theorem protect {ls : List I} {f : I → R → R} {p : I → R} {a b : R}
    (reg : ∀ j ∈ ls, Crossings (f j))
    (row : Barriers ls f p a b)
    (t : R) (ht : Between a b t) (j : I) (hj : j ∈ ls) :
    Below (f j t) (p j) := by
  intro bad
  obtain ⟨u,hu,⟨i,hi,eq⟩,box⟩ :=
    contact ht.1 reg row.start ⟨j,hj,bad⟩
  rcases row.atContact u ⟨hu.1,trans hu.2 ht.2⟩ box i hi eq with no|⟨k,h,acc⟩
  · exact no
  · have bound := strictAdvance cancel h (reg i hi) acc
    rw [eq] at bound
    exact bound (refl _)

-- Step states are predicates on the same physical trace. Each entry
-- proves the entire prefix property and carries the sharper end bounds.
structure Stage (a b : R) (start finish : Prop) (spec : R → Prop) : Prop where
  witness : ∃ (ls : List I) (f : I → R → R) (p : I → R),
    (∀ j ∈ ls, Crossings (f j)) ∧
    (start → Barriers ls f p a b) ∧
    (Closed ls f p a b → ∀ t, Between a b t → spec t) ∧
    (start → Closed ls f p a b →
      (∀ x : R → R, ∀ k n, Below (x a) k → Crossings x → Account x a b k n →
        Below (x b) n) → finish)

inductive Chain (I : Type) (spec : R → Prop) : R → R → Prop → Prop → Prop
  | empty {a P} : Chain I spec a a P P
  | push {a b c P Q S} : Chain I spec a b P Q → Stage (I:=I) b c Q S spec →
      Chain I spec a c P S

include cancel in
theorem verified {a b : R} {P S : Prop} {spec : R → Prop}
    (anti : ∀ a b : R, a ≤ b → b ≤ a → a = b)
    (base : P) (early : spec a) (chain : Chain I spec a b P S) :
    S ∧ ∀ t, Between a b t → spec t := by
  induction chain with
  | @empty P =>
    exact ⟨base,fun t ht => (anti a t ht.1 ht.2) ▸ early⟩
  | @push b c P Q S _ row ih =>
    obtain ⟨state,prev⟩ := ih base
    obtain ⟨ls,f,p,reg,ready,output,post⟩ := row.witness
    have safe : Closed ls f p b c := fun t ht j hj =>
      (total _ _).resolve_right (protect cancel reg (ready state) t ht j hj)
    refine ⟨post state safe (fun _ _ _ => strictAdvance cancel),?_⟩
    intro t ht
    rcases total t b with left|right
    · exact prev t ⟨ht.1,left⟩
    · exact output safe t ⟨right,ht.2⟩

-- If the sum is capped and the first component is large, bound the
-- second component more tightly. Swapping labels gives the other cut.
include cancel in
theorem paired {x y lower limit residual : R}
    (sum : y+x ≤ limit) (active : lower ≤ x)
    (choice : limit ≤ residual+lower) : y ≤ residual :=
  cancel _ _ _ (trans (mono (refl y) active) (trans sum choice))

theorem prune {q price ceiling : R} {region : Prop} (paid : q ≤ ceiling)
    (test : region → price ≤ q) (separated : Below ceiling price) : ¬ region :=
  fun h => separated (trans (test h) paid)

#print axioms strictAdvance
#print axioms protect
#print axioms verified
#print axioms paired
#print axioms prune
end Window.Capture
