import Slab

namespace Window.Capture
open Line
variable {R : Type} [Line R]

/- At a fixed physical point the scaled rate is linear in its
   multiplier. The normalized strip ceiling is a constant plus a
   fixed residual times a positive decreasing reciprocal. In either
   use the direction may depend on the physical point. -/
def EitherOrder (u : R → R) :=
  (∀ x y, x ≤ y → u x ≤ u y) ∨ (∀ x y, x ≤ y → u y ≤ u x)

theorem ends {u : R → R} {a b x m : R}
    (ord : EitherOrder u) (hx : Between a b x)
    (left : u a ≤ m) (right : u b ≤ m) : u x ≤ m := by
  rcases ord with inc|dec
  · exact trans (inc _ _ hx.2) right
  · exact trans (dec _ _ hx.1) left

theorem corners {u v : R → R} {a b c d x y m : R}
    (first : EitherOrder u) (second : EitherOrder v)
    (hx : Between a b x) (hy : Between c d y)
    (ac : u a + v c ≤ m) (ad : u a + v d ≤ m)
    (bc : u b + v c ≤ m) (bd : u b + v d ≤ m) :
    u x + v y ≤ m := by
  have atX : ∀ z, u a + v z ≤ m → u b + v z ≤ m → u x + v z ≤ m := by
    intro z low high
    rcases first with inc|dec
    · exact trans (mono (inc _ _ hx.2) (refl _)) high
    · exact trans (mono (dec _ _ hx.1) (refl _)) low
  rcases second with inc|dec
  · exact trans (mono (refl _) (inc _ _ hy.2)) (atX d ad bd)
  · exact trans (mono (refl _) (dec _ _ hy.1)) (atX c ac bc)

-- For G0 ≤ G1 and fixed pin, the uncorrected overlap increases at
-- least as quickly as the linear term C. The two shift limits can
-- differ by at most G1-G0. Prove the corrected endpoint order.
theorem overlapBound (C : R → R)
    (cancel : ∀ a b c : R, a+c ≤ b+c → a ≤ b)
    (comm : ∀ x y : R, x+y=y+x)
    (shuffle : ∀ a b c d : R, (a+b)+(c+d)=(a+c)+(b+d))
    (linear : ∀ x y, C (x+y) = C x + C y)
    (inc : ∀ x y, x ≤ y → C x ≤ C y)
    {g₀ g₁ d₀ d₁ o₀ o₁ : R}
    (slope : o₀ + C g₁ ≤ o₁ + C g₀)
    (shift : d₁ + g₀ ≤ d₀ + g₁) :
    o₀ + C d₁ ≤ o₁ + C d₀ := by
  have move := inc _ _ shift
  rw [linear,linear] at move
  have h := mono slope move
  rw [shuffle o₀,shuffle o₁,comm (C g₀) (C g₁)] at h
  exact cancel _ _ _ h

-- A redundant sum can use the two component bounds, at both peak
-- and exit. There is no rate condition on this sum.
theorem redundant (cancel : ∀ a b c : R, a+c ≤ b+c → a ≤ b)
    {x y m n p : R} (a : Below x m) (b : y ≤ n) (s : m+n ≤ p) :
    Below (x+y) p := by
  intro bad
  exact a (cancel _ _ n (trans s (trans bad (mono (refl x) b))))

#print axioms ends
#print axioms corners
#print axioms overlapBound
#print axioms redundant
end Window.Capture
