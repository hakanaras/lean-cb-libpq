import LibPQTest.ResultCommons

open LibPQ

class Expectable (α : Type) where
  expect (result : pg_resultPtr) (row : Nat) : Nat -> α -> Test

instance {α : Type} [FromPGText α] [BEq α] [ToString α] : Expectable α where
  expect result row col expected := do
    let actual : α <- getTextValue result row col
    if actual == expected then
      succeed
    else
      fail s!"Expected {expected} at row {row}, column {col}, but got {actual}."

instance {α β : Type} [Expectable α] [Expectable β] : Expectable (α × β) where
  expect result row col expected := do
    let (expectedA, expectedB) := expected
    let expectA := Expectable.expect result row col expectedA
    let expectB := Expectable.expect result row (col + 1) expectedB
    expectA
    expectB

def expectQueryResult {α : Type} (result : pg_resultPtr) (expected : List α) [Expectable α] : Test := do
  for (expectedRow, i) in expected.zipIdx do
    Expectable.expect result i 0 expectedRow
