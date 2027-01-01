import Capture

/- One physical trace, any number of signed projections. A Closed prefix
   includes both the outer voltage fences and the charge constraints.
   The actual current bound is needed only above the charge threshold. -/
namespace Window.Capture
open Line
variable {R I : Type} [Line R]
variable {ls : List I} {f : I → R → R} {p : I → R} {a b : R}

structure Rate (ls : List I) (f : I → R → R) (p : I → R)
    (a b : R) (i : I) (n : R) : Prop where
  data : ∃ k z full budget,
    Below (f i a) k ∧
    Below z n ∧ n ≤ p i ∧
    k + full ≤ n ∧ k + budget ≤ p i ∧ Below (z + budget) n ∧
    (Closed ls f p a b → High (f i) z a b → f i b ≤ f i a + full) ∧
    ∀ t, Between a b t → Closed ls f p a t →
      ∀ u, Between a t u → High (f i) z u t → f i t ≤ f i u + budget

-- For voltage entries this is a pointwise strip exclusion. For charge
-- entries we use a rate, allowing a lower target at the final instant.
theorem makeBarriers {n : I → R} (ini : ∀ i ∈ ls, f i a ≤ p i)
    (rows : ∀ i ∈ ls, (∀ t, Between a b t → Closed ls f p a t →
        Below (f i t) (p i)) ∨ Rate ls f p a b i (n i)) :
    Barriers ls f p a b := by
  refine ⟨ini, ?_⟩
  intro t ht cl i hi eq
  rcases rows i hi with wall|row
  · exact Or.inl (wall t ht cl (eq ▸ refl (p i)))
  obtain ⟨k,z,d,c,start,low,inc,_,cost,reset,_,suffix⟩ := row.data
  refine Or.inr ⟨k,start,⟨z,c,c,fun ge => low (trans inc ge),cost,
    fun ge => reset (trans inc ge),?_,suffix t ht cl⟩⟩
  exact suffix t ht cl a ⟨refl a,ht.1⟩

variable (cancel : ∀ a b c : R, a+c ≤ b+c → a ≤ b)

include cancel in
theorem slab {n : I → R} (ab : a ≤ b)
    (reg : ∀ i ∈ ls, Crossings (f i))
    (ini : ∀ i ∈ ls, f i a ≤ p i)
    (rows : ∀ i ∈ ls, (∀ t, Between a b t → Closed ls f p a t →
        Below (f i t) (p i)) ∨ Rate ls f p a b i (n i)) :
    (∀ t, Between a b t → ∀ i ∈ ls, Below (f i t) (p i)) ∧
    ∀ i ∈ ls, Rate ls f p a b i (n i) → Below (f i b) (n i) := by
  have keep := protect cancel reg (makeBarriers ini rows)
  refine ⟨keep,?_⟩
  have cl : Closed ls f p a b := fun t ht i hi =>
    (total _ _).resolve_right (keep t ht i hi)
  intro i hi row
  obtain ⟨k,z,d,c,start,low,_,pay,_,reset,whole,suffix⟩ := row.data
  exact strictAdvance cancel start (reg i hi)
    ⟨z,d,c,low,pay,reset,whole cl,suffix b ⟨ab,refl b⟩ cl⟩

-- If one factor is the smaller, split out the coefficient common to
-- both currents. In the other ordering exchange the two names.
theorem combine {u v upper joint : R} (small extra large : R → R)
    (sm : ∀ {x y}, x ≤ y → small x ≤ small y)
    (ex : ∀ {x y}, x ≤ y → extra x ≤ extra y)
    (decomp : large u + small v = small (u+v) + extra u)
    (one : u ≤ upper) (two : u+v ≤ joint) :
    large u + small v ≤ small joint + extra upper := by
  rw [decomp]
  exact mono (sm two) (ex one)

-- Endpoints of the feasible shift interval move by at most the change
-- in shifted gate bias, so the corrected overlap still increases.
include cancel in
theorem corrected {first last lo hi drop rise : R}
    (move : first + rise ≤ last + drop)
    (one : lo + drop = first) (two : hi + rise = last)
    (rearrange : (hi + rise) + drop = (hi + drop) + rise) :
    lo ≤ hi := by
  apply cancel _ _ drop
  apply cancel _ _ rise
  rw [one, ← rearrange, two]
  exact move

#print axioms slab
#print axioms combine
#print axioms corrected
end Window.Capture
