import Prefix
open Addition
def row : Gate → String
 | .inv a y => s!"{y} I {a} -1"
 | .nand a b y => s!"{y} N {a} {b}"
 | .link a b y => s!"{y} L {a} {b}"
def printDeck (name : String) (g : List Gate) (pins : List Nat) : IO Unit := do
  IO.println name
  for h in g do IO.println (row h)
  IO.println ("outputs " ++ String.intercalate " " (pins.map toString))
def main : IO Unit := do
  printDeck "ripple" graph (((List.range 32).map out) ++ [c 32])
  printDeck "tree" (Tree.build 5 0 64)
    (((List.range 32).map (fun i => Tree.w 0 i + 11)) ++ [Tree.w 5 0 + 1])
