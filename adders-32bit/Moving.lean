import Comparison

/- Finite joint comparison with *moving* charge walls. The ordered line
   is intended to be ℝ. The three identities below hold on an ordered
   additive group. The scalar crossings are from continuity on a compact
   interval. No assumptions about monotonicity of a voltage or a charge. -/
namespace Window.Moving
open Line
variable {R I J : Type} [Line R]

structure Differences (o : R) : Prop where
  test (a b : R) : a - b ≤ o ↔ a ≤ b
  swap (a b c d : R) : (a-b)-(c-d) = (a-c)-(b-d)
  order {a b c d : R} : a ≤ b → d ≤ c → a-c ≤ b-d


def safe (vs : List I) (cs : List J) (x : I → R → R) (q K : J → R → R)
    (g : I → R) (t : R) : Prop :=
  (∀ i ∈ vs, x i t ≤ g i) ∧ (∀ j ∈ cs, q j t ≤ K j t)

variable (vs : List I) (cs : List J) (x : I → R → R) (q K : J → R → R)
    (g : I → R) (a b o low : R)

/-- A face rate need only hold on a strip next to that moving face.
    In the implementation o=0, low=−1 in micro-fC. -/
structure Conditions : Prop where
  ab : a ≤ b
  dif : Differences o
  small : ¬ o ≤ low
  vx : ∀ i ∈ vs, Crossings (x i)
  eq : ∀ j ∈ cs, Crossings (fun t => q j t - K j t)
  initV : ∀ i ∈ vs, x i a ≤ g i
  initQ : ∀ j ∈ cs, q j a - K j a ≤ low
  wall : ∀ t, Between a b t → safe vs cs x q K g t → ∀ i ∈ vs, x i t = g i → False
  flow : ∀ j ∈ cs, ∀ s t, Between a b t → Between a t s →
    (∀ u, Between s t u → safe vs cs x q K g u ∧ low ≤ q j u - K j u) →
    q j t - q j s ≤ K j t - K j s

variable {vs cs x q K g a b o low}

/-- No simultaneous exit. This includes dependent faces such as both
    signs, singletons and all the connected sums in the same list. -/
theorem sweep (h : Conditions vs cs x q K g a b o low)
    {v : R} (hv : Between a b v) : safe vs cs x q K g v := by
  let L := vs.map (Sum.inl (β := J)) ++ cs.map (Sum.inr (α := I))
  let y : I ⊕ J → R → R := Sum.elim x (fun j t => q j t - K j t)
  let z : I ⊕ J → R := Sum.elim g (fun _ => o)
  have left (i : I) : Sum.inl i ∈ L ↔ i ∈ vs := by simp [L]
  have right (j : J) : Sum.inr j ∈ L ↔ j ∈ cs := by simp [L]
  have reg : ∀ k ∈ L, Crossings (y k) := by
    intro k hk
    cases k with
    | inl i => exact h.vx i ((left i).mp hk)
    | inr j => exact h.eq j ((right j).mp hk)
  have init : ∀ k ∈ L, y k a ≤ z k := by
    intro k hk
    cases k with
    | inl i => exact h.initV i ((left i).mp hk)
    | inr j =>
      exact trans (h.initQ j ((right j).mp hk)) ((total low o).resolve_right h.small)
  have no : ¬ ∃ k ∈ L, z k ≤ y k v := by
    intro bad
    obtain ⟨t, ht, ⟨k,hk,hit⟩, stay⟩ := contact hv.1 reg init bad
    have sofar : ∀ u, Between a t u → safe vs cs x q K g u := by
      intro u hu
      exact ⟨fun i hi => stay u hu (.inl i) ((left i).mpr hi),
        fun j hj => (h.dif.test _ _).mp (stay u hu (.inr j) ((right j).mpr hj))⟩
    have hb : Between a b t := ⟨ht.1,trans ht.2 hv.2⟩
    cases k with
    | inl i =>
      exact h.wall t hb (sofar t ⟨ht.1,refl _⟩) i ((left i).mp hk) hit
    | inr j =>
      have hj := (right j).mp hk
      change q j t - K j t = o at hit
      have reaches : low ≤ q j t - K j t := by
        rw [hit]
        exact (total low o).resolve_right h.small
      obtain ⟨s, hs, touch, above⟩ := (h.eq j hj).last ht.1 (h.initQ j hj) reaches
      have r := h.flow j hj s t hb hs (fun u hu =>
        ⟨sofar u ⟨trans hs.1 hu.1,hu.2⟩,above u hu⟩)
      have d := (h.dif.test _ _).mpr r
      rw [h.dif.swap] at d
      have step := (h.dif.test _ _).mp d
      change q j s - K j s = low at touch
      rw [hit,touch] at step
      exact h.small step
  have ok (k) (hk : k ∈ L) : y k v ≤ z k :=
    (total _ _).resolve_right (fun bad => no ⟨k,hk,bad⟩)
  exact ⟨fun i hi => ok (.inl i) ((left i).mpr hi),
    fun j hj => (h.dif.test _ _).mp (ok (.inr j) ((right j).mpr hj))⟩

/-- Difference between a neighbor's charge cap and the active face.
    If the neighbor adds a node this bounds its signed charge, and if
    it removes one this bounds its opposite. -/
theorem neighbor {A B m M o r : R} (d : Differences o)
    (top : B ≤ M) (strip : m ≤ A) (envelope : M-m ≤ r) : B-A ≤ r :=
  trans (d.order top strip) envelope

/-- Conditional voltage projection. Below the split use the split.
    Otherwise use a one-sided bound on negative device charge. -/
theorem project {x l w Q S D k loss : R}
    (cap : Q ≤ k) (split : l ≤ w)
    (debit : l ≤ x → S ≤ Q + loss)
    (pay : k + loss ≤ D) (shunt : S ≤ D → x ≤ w) : x ≤ w := by
  rcases total x l with lt|ge
  · exact trans lt split
  · exact shunt (trans (debit ge) (trans (mono cap (refl _)) pay))

/-- There is a threshold contact by U, and none before or at L.
    In particular a first contact, when chosen, lies in the window. -/
theorem window {y : R → R} {a L U H : R} (continuous : Crossings y)
    (order : Between a U L)
    (early : ∀ t, Between a L t → ¬ H ≤ y t)
    (late : H ≤ y U) :
    (∃ t, Between a U t ∧ y t = H) ∧
    ∀ s, a ≤ s → y s = H → ¬ s ≤ L := by
  have init := (total (y a) H).resolve_right (early a ⟨refl _,order.1⟩)
  obtain ⟨t,ht,e,_⟩ := continuous.first (trans order.1 order.2) init late
  exact ⟨⟨t,ht,e⟩,fun s h e l => early s ⟨h,l⟩ (by rw [e];exact refl _)⟩

#print axioms sweep
#print axioms neighbor
#print axioms project
#print axioms window
end Window.Moving
