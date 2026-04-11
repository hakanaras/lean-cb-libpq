import LibPQ
import LibPQTest.Commons
import LibPQTest.FromPGText

open LibPQ

private def checkResult (result : PGresultPtr) (p : ExecStatusType -> Bool) : Test := do
  let status <- PQresultStatus result
  if p status then
    succeed
  else
    let errorMsg <- PQresultErrorMessage result
    let repr := Repr.reprPrec status 0
    fail s!"Unexpected result status: {repr}.\nError message: {errorMsg}"

def checkUpdateResult (result : PGresultPtr) : Test := do
  checkResult result (fun status => status == ExecStatusType.PGRES_COMMAND_OK)

private def expectCount (result : PGresultPtr) (expected : Int) (getValue : PGresultPtr -> IO Int) (itemName : String) : Test := do
  let value <- getValue result
  if value == expected then
    succeed
  else
    fail s!"Expected {expected} {itemName}, but got {value}."

def checkQueryResult (result : PGresultPtr) (expectedRows : Nat) (expectedFields : Nat) : Test := do
  checkResult result (fun status => status == ExecStatusType.PGRES_TUPLES_OK)
  expectCount result expectedRows PQntuples "rows"
  expectCount result expectedFields PQnfields "fields"

def update (command : String) : Test := do
  let conn <- getConn
  let result <- PQexec conn command
  addCleanup result
  checkUpdateResult result

def getTextValue {α : Type} [FromPGText α] (result : PGresultPtr) (row : Int) (col : Int) : TestM α := do
  if (<- PQfformat result col) != 0 then
    fail s!"Attempting to get text value from a binary field at column {col}."
  match (<- PQgetTextValue_ result row col) with
    | some text => FromPGText.fromPGText text
    | none => fail s!"Failed to get text value at row {row}, column {col}."
