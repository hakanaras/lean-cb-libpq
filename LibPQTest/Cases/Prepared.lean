import LibPQTest.Expectable

open LibPQ

def testCasePQprepareExecPreparedNoParams := TestCase.mk "PQprepare + PQexecPrepared_ (no params)" $ do
  let conn <- getConn
  let prepareResult <- PQprepare conn "personnel_count_stmt" "SELECT COUNT(*) FROM personnel;" #[]
  addCleanup prepareResult
  checkUpdateResult prepareResult

  let description <- PQdescribePrepared conn "personnel_count_stmt"
  addCleanup description
  checkResultStatus description (· == ExecStatusType.PGRES_COMMAND_OK)
  expectEq 0 (<- PQnparams description) "Prepared statement parameter count mismatch."

  let result <- PQexecPrepared_ conn "personnel_count_stmt" #[] 0
  addCleanup result
  checkQueryResult result 1 1
  expectQueryResult result [6]

def testCasePQprepareExecPrepared := TestCase.mk "PQprepare + PQexecPrepared_" $ do
  let conn <- getConn
  let prepareResult <- PQprepare conn
    "personnel_by_supervisor_stmt"
    "SELECT id, last_name, age FROM personnel WHERE supervisor IS NOT DISTINCT FROM $1 AND age >= $2::smallint ORDER BY id;"
    #[25, 21]
  addCleanup prepareResult
  checkUpdateResult prepareResult

  let description <- PQdescribePrepared conn "personnel_by_supervisor_stmt"
  addCleanup description
  checkUpdateResult description
  expectEq 2 (<- PQnparams description) "Prepared statement parameter count mismatch."
  expectEq 25 (<- PQparamtype description 0) "Unexpected type for the first prepared parameter."
  expectEq 21 (<- PQparamtype description 1) "Unexpected type for the second prepared parameter."

  let supervisor <- PQmakeTextParam_ 25 "Knuth"
  let minAge <- PQmakeTextParam_ 21 "29"
  addCleanup supervisor
  addCleanup minAge

  let result <- PQexecPrepared_ conn "personnel_by_supervisor_stmt" #[supervisor, minAge] 0
  addCleanup result
  checkQueryResult result 3 3
  expectQueryResult result [
    (2, "Ritchie", 45),
    (5, "Kernighan", 35),
    (6, "Torvalds", 29)
  ]
