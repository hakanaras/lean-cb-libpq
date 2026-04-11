import LibPQ

open LibPQ

structure TestInput where
  conn : pg_connPtr

structure TestState where
  cleanups : List (IO Unit)

abbrev TestM := ReaderT TestInput $ StateT TestState $ ExceptT String IO
abbrev Test := TestM Unit

structure TestCase where
  name : String
  test : Test

def getConn : TestM pg_connPtr := TestInput.conn <$> read

def succeed : Test := pure ()

def fail {α : Type} (msg : String) : TestM α := Except.error msg

instance (priority := low) {α : Type} [Repr α] : ToString α where
  toString x := ToString.toString (Repr.reprPrec x 0)

def expectEq {α : Type} [BEq α] [ToString α] (expected : α) (actual : α) (errMsg : String) : Test := do
  if actual == expected then
    succeed
  else
    let expectedRepr := ToString.toString expected
    let actualRepr := ToString.toString actual
    fail s!"{errMsg} Expected: ({expectedRepr}) Actual: ({actualRepr})"

def expectSome {α : Type} (opt : Option α) (errMsg : String) : TestM α := do
  match opt with
  | some value => pure value
  | none => fail errMsg

class Cleanup (α : Type) where
  cleanup : α -> IO Unit

instance : Cleanup pg_connPtr := ⟨ PQfinish ⟩
instance : Cleanup pg_resultPtr := ⟨ PQclear ⟩
instance : Cleanup _PQconninfoOptionPtr := ⟨ PQconninfoFree ⟩
instance : Cleanup PGparam := ⟨ PQfreePGparam_ ⟩

def addCleanup (subject : α) [Cleanup α] : Test := do
  modify fun s => { s with cleanups := Cleanup.cleanup subject :: s.cleanups }

def runTest (tc : TestCase) (conn : pg_connPtr) : IO (Except String Unit) :=
  let inputRun := tc.test.run ⟨ conn ⟩
  let stateRun := inputRun.run ⟨ [] ⟩
  do
    let result <- stateRun.run
    match result with
    | .ok ((), state) => do
        state.cleanups.forM (id)
        IO.println s!"☑️  - [{tc.name}] succeeded."
        pure $ .ok ()
    | .error err => do
        IO.eprintln s!"🔴 - [{tc.name}] failed with '{err}'."
        pure $ .error err
