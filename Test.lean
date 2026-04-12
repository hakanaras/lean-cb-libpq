import LibPQTest

open LibPQ

def runSqlScript (scriptFile : System.FilePath) : IO Unit := do
  let _ <- IO.Process.run {
    cmd := "psql",
    args := #[ "-f", scriptFile.toString ]
  }

def main : IO Unit := do
  let conn <- PQconnectdb ""
  let ConnStatusType.CONNECTION_OK := (<- PQstatus conn)
    | throw (IO.userError "Connection to database failed")

  for testCase in testCases do
    runSqlScript "test/setup.sql"
    let _ <- runTest testCase conn
    runSqlScript "test/teardown.sql"

  PQfinish conn
