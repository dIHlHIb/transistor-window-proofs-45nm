import Std

/- Stock Lean, no library of real analysis. Instantiate the ordered line at
   the reals. Crossings is the scalar first and last crossing property
   of continuous functions on compact intervals. -/
namespace Window

class Line (R : Type) extends LE R, Add R, Sub R where
  refl (a : R) : a ≤ a
  trans {a b c : R} : a ≤ b → b ≤ c → a ≤ c
  total (a b : R) : a ≤ b ∨ b ≤ a
  subAdd (x y u v : R) : (x+y)-(u+v) = (x-u)+(y-v)
  mono {a b c d : R} : a ≤ b → c ≤ d → a+c ≤ b+d

variable {R I : Type} [Line R]
open Line

def Between (a b t : R) := a ≤ t ∧ t ≤ b
def InBand (x : R → R) (a b l h : R) :=
  ∀ t, Between a b t → Between l h (x t)

structure Crossings (x : R → R) : Prop where
  first {a b v : R} : a ≤ b → x a ≤ v → v ≤ x b →
    ∃ u, Between a b u ∧ x u = v ∧ ∀ t, Between a u t → x t ≤ v
  last {a b v : R} : a ≤ b → x a ≤ v → v ≤ x b →
    ∃ s, Between a b s ∧ x s = v ∧ ∀ t, Between s b t → v ≤ x t

/-- S and D are signed shunt and device charges. The comparison uses
    only a bound on the integrated current over the actual suffix. -/
theorem charge (S D : R → R) {s u m n budget : R}
    (shunt : m ≤ S u - S s) (device : n ≤ D u - D s)
    (kcl : (S u + D u) - (S s + D s) ≤ budget)
    (gap : ¬ m+n ≤ budget) : False := by
  rw [subAdd] at kcl
  exact gap (trans (mono shunt device) kcl)

structure Block (S D : R → R) (s u : R) : Prop where
  bounds : ∃ m n budget, m ≤ S u - S s ∧ n ≤ D u - D s ∧
    (S u + D u) - (S s + D s) ≤ budget ∧ ¬ m+n ≤ budget

theorem blocked {S D : R → R} {s u : R} (z : Block S D s u) : False := by
  obtain ⟨m,n,b,h₁,h₂,h₃,h₄⟩ := z.bounds
  exact charge S D h₁ h₂ h₃ h₄

/-- Earliest among the first contacts of a finite family. -/
theorem contact {x : I → R → R} {h : I → R} {ls : List I} {a b : R}
    (ab : a ≤ b) (reg : ∀ i ∈ ls, Crossings (x i))
    (init : ∀ i ∈ ls, x i a ≤ h i)
    (bad : ∃ i ∈ ls, h i ≤ x i b) :
    ∃ u, Between a b u ∧ (∃ j ∈ ls, x j u = h j) ∧
      ∀ t, Between a u t → ∀ j ∈ ls, x j t ≤ h j := by
  -- Truncate the interval each time a new wall is inspected.
  induction ls generalizing b with
  | nil =>
    obtain ⟨i,hi,_⟩ := bad
    exact False.elim (List.not_mem_nil hi)
  | cons i is ih =>
    have rest := fun j (hj : j ∈ is) => reg j (List.mem_cons_of_mem _ hj)
    have launch := fun j (hj : j ∈ is) => init j (List.mem_cons_of_mem _ hj)
    have step : ∀ v, Between a b v →
        (∀ t, Between a v t → x i t ≤ h i) →
        (∃ j ∈ is, h j ≤ x j v) →
        ∃ u, Between a b u ∧ (∃ j ∈ i::is, x j u = h j) ∧
          ∀ t, Between a u t → ∀ j ∈ i::is, x j t ≤ h j := by
      intro v hv one hit
      obtain ⟨u,hu,⟨j,hj,eq⟩,all⟩ := ih hv.1 rest launch hit
      refine ⟨u,⟨hu.1,trans hu.2 hv.2⟩,⟨j,List.mem_cons_of_mem _ hj,eq⟩,?_⟩
      intro t ht k hk
      rcases List.mem_cons.mp hk with e|m
      · subst k
        exact one t ⟨ht.1,trans ht.2 hu.2⟩
      · exact all t ht k m
    by_cases bh : ∃ t, Between a b t ∧ h i ≤ x i t
    · obtain ⟨t,ht,hit⟩ := bh
      obtain ⟨v,hv,eq,one⟩ := (reg i List.mem_cons_self).first ht.1
        (init i List.mem_cons_self) hit
      have vv : Between a b v := ⟨hv.1,trans hv.2 ht.2⟩
      by_cases earlier : ∃ t, Between a v t ∧ ∃ j ∈ is, h j ≤ x j t
      · obtain ⟨w,hw,ew⟩ := earlier
        exact step w ⟨hw.1,trans hw.2 vv.2⟩
          (fun r hr => one r ⟨hr.1,trans hr.2 hw.2⟩) ew
      · refine ⟨v,vv,⟨i,List.mem_cons_self,eq⟩,?_⟩
        intro r hr j hj
        rcases List.mem_cons.mp hj with e|m
        · subst j
          exact one r hr
        · exact (total _ _).resolve_right (fun he => earlier ⟨r,hr,j,m,he⟩)
    · have bb : Between a b b := ⟨ab,refl _⟩
      apply step b bb (fun t ht => (total _ _).resolve_right (fun ge => bh ⟨t,ht,ge⟩))
      obtain ⟨j,hj,ge⟩ := bad
      rcases List.mem_cons.mp hj with e|m
      · subst j
        exact False.elim (bh ⟨b,bb,ge⟩)
      · exact ⟨j,m,ge⟩

/-- Both directions of every node are in the same list. Only a layer
    of one selected node needs a rate bound, up to joint first contact. -/
theorem guards (ls : List I) (x S D : I → R → R) (l h : I → R) (a b : R)
    (reg : ∀ i ∈ ls, Crossings (x i))
    (init : ∀ i ∈ ls, x i a ≤ l i)
    (order : ∀ i ∈ ls, l i ≤ h i)
    (test : ∀ i ∈ ls, ∀ s u, Between a b u → Between a u s →
      x i s = l i → x i u = h i → InBand (x i) s u (l i) (h i) →
      (∀ t, Between s u t → ∀ j ∈ ls, x j t ≤ h j) → Block (S i) (D i) s u)
    (v : R) (hv : Between a b v) (k : I) (hk : k ∈ ls) : ¬ h k ≤ x k v := by
  intro hit
  obtain ⟨u,hu,⟨i,hi,eq⟩,all⟩ := contact hv.1 reg
    (fun i hi => trans (init i hi) (order i hi)) ⟨k,hk,hit⟩
  have above : l i ≤ x i u := by rw [eq]; exact order i hi
  obtain ⟨s,hs,start,lower⟩ := (reg i hi).last hu.1 (init i hi) above
  have keep := fun t (ht : Between s u t) => all t ⟨trans hs.1 ht.1,ht.2⟩
  exact blocked (test i hi s u ⟨hu.1,trans hu.2 hv.2⟩ hs start eq
    (fun t ht => ⟨lower t ht,keep t ht i hi⟩) keep)

/-- A stage begins at a. Either there is already a low point by d, or
    the full interval [a,d] costs more charge than is available. After
    any low point, the short return layer prevents a later violation. -/
theorem deadline (x S D : R → R) (a d b l cap old : R)
    (reg : Crossings x) (_ad : a ≤ d) (db : d ≤ b) (order : l ≤ cap)
    (prior : ∀ t, Between a b t → x t ≤ old)
    (drain : InBand x a d l old → Block S D a d)
    (back : ∀ s u, Between a b u → Between a u s →
      x s = l → x u = cap → InBand x s u l cap → Block S D s u)
    (v : R) (hv : Between d b v) : ¬ cap ≤ x v := by
  have low : ∃ z, Between a d z ∧ x z ≤ l := by
    apply Classical.byContradiction
    intro none
    apply blocked (drain ?_)
    intro t ht
    exact ⟨(total _ _).resolve_right (fun he => none ⟨t,ht,he⟩),
      prior t ⟨ht.1,trans ht.2 db⟩⟩
  obtain ⟨z,hz,below⟩ := low
  intro bad
  obtain ⟨u,hu,atCap,upper⟩ := reg.first (trans hz.2 hv.1) (trans below order) bad
  have high : l ≤ x u := by rw [atCap]; exact order
  obtain ⟨s,hs,atL,lower⟩ := reg.last hu.1 below high
  exact blocked (back s u ⟨trans hz.1 hu.1,trans hu.2 hv.2⟩
    ⟨trans hz.1 hs.1,hs.2⟩ atL atCap
    (fun t ht => ⟨lower t ht,upper t ⟨trans hs.1 ht.1,ht.2⟩⟩))

#print axioms guards
#print axioms deadline
end Window
