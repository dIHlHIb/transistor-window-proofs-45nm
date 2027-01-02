import Std
/- A closed section with normalized distance at most 2.
   near n means distance at most 2 / 2^n. No Mathlib dependency.
   The analytic bridge from circuit enclosures is external. -/
namespace Return
variable {X : Type}

def it (f : X → X) (x : X) : Nat → X
  | 0 => x
  | n+1 => f (it f x n)

theorem addIt (f : X → X) (x : X) (i j : Nat) :
    it f x (i+j) = it f (it f x i) j := by
  induction j with
  | zero => rfl
  | succ j ih => exact congrArg f ih

structure Section (X : Type) where
  near : Nat → X → X → Prop
  diameter : ∀ x y, near 0 x y
  sep : ∀ x y, (∀ n, near n x y) → x = y
  complete : ∀ a : Nat → X, (∀ n i j, n ≤ i → n ≤ j → near n (a i) (a j)) →
    ∃ p, ∀ n i, n ≤ i → near n (a i) p
  triangle : ∀ n x y z, near (n+1) y x → near (n+1) y z → near n x z

def Contracts (s : Section X) (f : X → X) : Prop :=
  ∀ n x y, s.near n x y → s.near (n+1) (f x) (f y)

def Conclusion (s : Section X) (f : X → X) (p : X) : Prop :=
  f p = p ∧ (∀ x n, s.near n (it f x n) p) ∧
  ∀ x m, 0 < m → it f x m = x → x = p

theorem periodic (f : X → X) (x : X) (m : Nat) (h : it f x m = x) (k : Nat) :
    it f x (k*m) = x := by
  induction k with
  | zero => simp [it]
  | succ k ih => rw [Nat.succ_mul, addIt, ih, h]

theorem fixed (s : Section X) (f : X → X) (x₀ : X) (h : Contracts s f) :
    ∃ p, Conclusion s f p := by
  have pair : ∀ n x y, s.near n (it f x n) (it f y n) := by
    intro n
    induction n with
    | zero => exact s.diameter
    | succ n ih => intro x y; exact h n _ _ (ih x y)
  have C : ∀ n i j, n ≤ i → n ≤ j → s.near n (it f x₀ i) (it f x₀ j) := by
    intro n i j hi hj
    have a := pair n (it f x₀ (i-n)) (it f x₀ (j-n))
    rwa [← addIt, ← addIt, Nat.sub_add_cancel hi, Nat.sub_add_cancel hj] at a
  obtain ⟨p,hp⟩ := s.complete (it f x₀) C
  have eq : f p = p := by
    apply s.sep
    intro n
    exact s.triangle n _ (it f x₀ (n+1)) _ (h n _ _ (hp n n (Nat.le_refl n)))
      (hp _ _ (Nat.le_refl _))
  have attract : ∀ x n, s.near n (it f x n) p := by
    intro x n
    induction n with
    | zero => exact s.diameter x p
    | succ n ih =>
      have t := h n _ _ ih
      rw [eq] at t
      exact t
  refine ⟨p, eq, attract, ?_⟩
  intro x m hm hx
  apply s.sep
  intro n
  have big : n ≤ n*m := by simpa using Nat.mul_le_mul_left n hm
  have a := attract (it f x (n*m-n)) n
  rwa [← addIt, Nat.sub_add_cancel big, periodic f x m hx n] at a

#print axioms fixed
end Return
