import Return
open Return
namespace Oscillator

namespace Family

def low : Nat := 853239732525
def high : Nat := 853239745933

-- Premises (in order) are the two mean-value row bounds for the
-- fixed point, then the lower and upper bounds for the clock.
def receipt (y z t : Nat) : Prop :=
  1000000 * y ≤ 989654000000 + 235839 * y + 300688 * z ∧
  1000000 * z ≤ 195737000000 + 25110 * y + 31372 * z ∧
  853239735911000000000 ≤ 1000000000 * (t+1) + 1964226 * y + 2755206 * z ∧
  1000000000 * t ≤ 853239742547000000000 + 1964226 * y + 2755206 * z

theorem clock (y z t : Nat) (h : receipt y z t) :
    low ≤ t ∧ t + 1 ≤ high := by
  unfold receipt at h
  have hy : y ≤ 1388768 := by omega
  have hz : z ≤ 238079 := by omega
  unfold low high
  omega

-- Section X includes its boundary. The bridge must identify the
-- enclosed map with f there and transfer the scaled row estimates.
theorem viaMap {X : Type} (s : Section X) (x : X) (f : X → X)
    (bridge : 280942 + 503746 < 1000000 → 198766 + 279448 < 1000000 →
              2 * 280942 ≤ 1000000 → 2 * 198766 ≤ 1000000 → Contracts s f)
    (y z t : X → Nat)
    (trace : ∀ p, f p = p → receipt (y p) (z p) (t p)) :
    ∃ p, Conclusion s f p ∧ low ≤ t p ∧ t p + 1 ≤ high := by
  obtain ⟨p,hp⟩ := fixed s f x (bridge (by decide) (by decide) (by decide) (by decide))
  exact ⟨p,hp,clock _ _ _ (trace p hp.1)⟩

theorem width : 1000 * (high - low) < low := by decide
#print axioms viaMap
end Family

namespace Fast

def low : Nat := 852995036638
def high : Nat := 852995045909

-- Premises (in order) are the two mean-value row bounds for the
-- fixed point, then the lower and upper bounds for the clock.
def receipt (y z t : Nat) : Prop :=
  1000000 * y ≤ 740285000000 + 190318 * y + 240791 * z ∧
  1000000 * z ≤ 145635000000 + 14757 * y + 18744 * z ∧
  852995038787000000000 ≤ 1000000000 * (t+1) + 1799619 * y + 2539080 * z ∧
  1000000000 * t ≤ 852995043760000000000 + 1799619 * y + 2539080 * z

theorem clock (y z t : Nat) (h : receipt y z t) :
    low ≤ t ∧ t + 1 ≤ high := by
  unfold receipt at h
  have hy : y ≤ 962736 := by omega
  have hz : z ≤ 162897 := by omega
  unfold low high
  omega

-- Section X includes its boundary. The bridge must identify the
-- enclosed map with f there and transfer the scaled row estimates.
theorem viaMap {X : Type} (s : Section X) (x : X) (f : X → X)
    (bridge : 214397 + 741 < 1000000 → 166313 + 1457 < 1000000 →
              2 * 214397 ≤ 1000000 → 2 * 166313 ≤ 1000000 → Contracts s f)
    (y z t : X → Nat)
    (trace : ∀ p, f p = p → receipt (y p) (z p) (t p)) :
    ∃ p, Conclusion s f p ∧ low ≤ t p ∧ t p + 1 ≤ high := by
  obtain ⟨p,hp⟩ := fixed s f x (bridge (by decide) (by decide) (by decide) (by decide))
  exact ⟨p,hp,clock _ _ _ (trace p hp.1)⟩

theorem width : 1000 * (high - low) < low := by decide
#print axioms viaMap
end Fast

namespace Slow

def low : Nat := 853484507966
def high : Nat := 853484517258

-- Premises (in order) are the two mean-value row bounds for the
-- fixed point, then the lower and upper bounds for the clock.
def receipt (y z t : Nat) : Prop :=
  1000000 * y ≤ 741468000000 + 190349 * y + 240969 * z ∧
  1000000 * z ≤ 145842000000 + 14760 * y + 18755 * z ∧
  853484510120000000000 ≤ 1000000000 * (t+1) + 1801137 * y + 2540847 * z ∧
  1000000000 * t ≤ 853484515104000000000 + 1801137 * y + 2540847 * z

theorem clock (y z t : Nat) (h : receipt y z t) :
    low ≤ t ∧ t + 1 ≤ high := by
  unfold receipt at h
  have hy : y ≤ 964341 := by omega
  have hz : z ≤ 163137 := by omega
  unfold low high
  omega

-- Section X includes its boundary. The bridge must identify the
-- enclosed map with f there and transfer the scaled row estimates.
theorem viaMap {X : Type} (s : Section X) (x : X) (f : X → X)
    (bridge : 214446 + 742 < 1000000 → 166348 + 1459 < 1000000 →
              2 * 214446 ≤ 1000000 → 2 * 166348 ≤ 1000000 → Contracts s f)
    (y z t : X → Nat)
    (trace : ∀ p, f p = p → receipt (y p) (z p) (t p)) :
    ∃ p, Conclusion s f p ∧ low ≤ t p ∧ t p + 1 ≤ high := by
  obtain ⟨p,hp⟩ := fixed s f x (bridge (by decide) (by decide) (by decide) (by decide))
  exact ⟨p,hp,clock _ _ _ (trace p hp.1)⟩

theorem width : 1000 * (high - low) < low := by decide
#print axioms viaMap
end Slow

-- Monotone ordering of the three actual floor values is external.
theorem rectangle (fast slow t : Nat) (hf : Fast.low ≤ fast)
    (hs : slow + 1 ≤ Slow.high) (a : fast ≤ t) (b : t ≤ slow) :
    Fast.low ≤ t ∧ t + 1 ≤ Slow.high ∧
    1000 * (Slow.high - Fast.low) < Fast.low :=
  ⟨Nat.le_trans hf a, Nat.le_trans (Nat.succ_le_succ b) hs, by decide⟩

#print axioms rectangle
end Oscillator
