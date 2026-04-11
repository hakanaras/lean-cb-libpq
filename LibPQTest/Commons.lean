import LibPQ

open LibPQ

structure TestInput where
  conn : PGconnPtr

structure TestState where
  cleanups : List (IO Unit)

abbrev TestM := ReaderT TestInput $ StateT TestState $ ExceptT String IO
abbrev Test := TestM Unit

structure TestCase where
  name : String
  test : Test

def getConn : TestM PGconnPtr := TestInput.conn <$> read

def succeed : Test := pure ()

def fail {α : Type} (msg : String) : TestM α := Except.error msg

class Cleanup (α : Type) where
  cleanup : α -> IO Unit

instance : Cleanup PGconnPtr := ⟨ PQfinish ⟩
instance : Cleanup PGresultPtr := ⟨ PQclear ⟩

def addCleanup (subject : α) [Cleanup α] : Test := do
  modify fun s => { s with cleanups := Cleanup.cleanup subject :: s.cleanups }

def runTest (tc : TestCase) (conn : PGconnPtr) : IO (Except String Unit) :=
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
