import Std
namespace Receipt
def step (k n z r dt : Int) : Bool :=
  decide (0 < dt ∧ z < n ∧
    1000*k+r*dt ≤ 1000*n ∧
    1000*k + max (r*dt) 0 ≤ 1000*(max k n) ∧
    1000*z+max (r*dt) 0 < 1000*n ∧
    1000*z+max (r*dt) 0 < 1000*(max k n))
def wall (k n face : Int) : Bool :=
  decide (max k n < face)
def out (bit rail q : Int) : Bool :=
  decide ((bit = 0 ∧ q ≤ 200) ∨ (bit = 1 ∧ 800+q ≤ rail))
end Receipt
