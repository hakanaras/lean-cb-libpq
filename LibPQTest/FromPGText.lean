class FromPGText (α : Type) where
  fromPGText : String -> Except String α

instance : FromPGText String where
  fromPGText := .ok

private def displayString (s : String) : String :=
  let s := s.replace "\n" "⏎"
  if s.length > 20 then (s.take 20).copy ++ "…" else s

private def failParse (s : String) (as : String) : Except String α :=
  .error s!"Failed to parse '{displayString s}' as {as}."

private def ofOption {α : Type} (r : Option α) (s : String) (as : String) : Except String α :=
  match r with
    | some a => .ok a
    | none => failParse s as

instance : FromPGText Nat where
  fromPGText s := ofOption s.toNat? s "a natural number"

instance : FromPGText Int where
  fromPGText s := ofOption s.toInt? s "an integer"

instance {α : Type} [OfScientific α] [Neg α] : FromPGText α where
  fromPGText s := do
    let (s, sign) :=
      if let some s' := s.dropPrefix? '-' then
        (s'.copy, true)
      else
        (s, false)
    if let some (n, esign, e) := Lean.Syntax.decodeScientificLitVal? s then
      let res := OfScientific.ofScientific n esign e
      return if sign then -res else res
    else if let some n := Lean.Syntax.decodeNatLitVal? s then
      let res := OfScientific.ofScientific n false 0
      return if sign then -res else res
    else failParse s "a number"
