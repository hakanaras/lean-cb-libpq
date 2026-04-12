import LibPQTest.Expectable

open LibPQ

private def expectFinalResult (name : String) : Test := do
  let finalResult <- PQgetResult (<- getConn)
  expectEq 1 (<- PQisResultNull finalResult) s!"Expected a final result from {name}."

private def expectPrepareResult : Test := do
  let prepareResult <- PQgetResult (<- getConn)
  addCleanup prepareResult
  checkUpdateResult prepareResult

def testCasePQsendQuery := TestCase.mk "PQsendQuery" $ do
  let conn <- getConn
  let returnCode <- PQsendQuery conn "SELECT id, last_name FROM personnel WHERE id = 4;"
  expectEq 1 returnCode "Expected PQsendQuery to succeed."
  expectQueryResult (<- PQgetResult conn) [(4, "Gosling")]

  let sendQueryResultCode <- PQsendQuery conn "SELECT * FROM personnel;"
  expectEq 0 sendQueryResultCode "Expected PQsendQuery to fail because previous query results aren't exhausted."
  let errorMessage <- PQerrorMessage conn
  expectEq
    "another command is already in progress"
    errorMessage.trimAscii.copy
    "Unexpected error message from failed PQsendQuery."

  expectFinalResult "PQsendQuery"
  succeed


def testCasePQsendQueryParams := TestCase.mk "PQsendQueryParams_" $ do
  let conn <- getConn
  let minAge <- PQmakeTextParam_ 21 "30"
  addCleanup minAge
  let query := "SELECT id, last_name FROM personnel WHERE age >= $1::smallint ORDER BY id;"
  let returnCode <- PQsendQueryParams_ conn query #[minAge] 0
  expectEq 1 returnCode "Expected PQsendQueryParams_ to succeed."
  let result <- PQgetResult conn
  expectQueryResult result [
    (1, "Knuth"),
    (2, "Ritchie"),
    (3, "Stroustrup"),
    (5, "Kernighan")
  ]
  expectFinalResult "PQsendQuery"
  succeed

def testCasePQsendPrepareQueryPreparedNoParams := TestCase.mk "PQsendPrepare + PQsendQueryPrepared_ (no params)" $ do
  let conn <- getConn
  let returnCode <- PQsendPrepare conn "async_count_stmt" "SELECT COUNT(*) FROM personnel WHERE supervisor IS NOT NULL;" #[]
  expectEq 1 returnCode "Expected PQsendPrepare to succeed."
  expectPrepareResult
  expectFinalResult "PQsendPrepare"
  let returnCode <- PQsendQueryPrepared_ conn "async_count_stmt" #[] 0
  expectEq 1 returnCode "Expected PQsendQueryPrepared_ to succeed."
  let result <- PQgetResult conn
  expectQueryResult result [5]
  expectFinalResult "PQsendQueryPrepared_"
  succeed

def testCasePQsendPrepareQueryPrepared := TestCase.mk "PQsendPrepare + PQsendQueryPrepared_" $ do
  let conn <- getConn

  let returnCode <- PQsendPrepare conn
    "async_by_supervisor_stmt"
    "SELECT id, last_name FROM personnel WHERE supervisor IS NOT DISTINCT FROM $1 ORDER BY id;"
    #[25]
  expectEq 1 returnCode "Expected PQsendPrepare to succeed."
  expectPrepareResult
  expectFinalResult "PQsendPrepare"

  let supervisor <- PQmakeTextParam_ 25 "Knuth"
  addCleanup supervisor
  let returnCode <- PQsendQueryPrepared_ conn "async_by_supervisor_stmt" #[supervisor] 0
  expectEq 1 returnCode "Expected PQsendQueryPrepared_ to succeed."
  let result <- PQgetResult conn
  expectQueryResult result [
    (2, "Ritchie"),
    (5, "Kernighan"),
    (6, "Torvalds")
  ]
  expectFinalResult "PQsendQueryPrepared_"
  succeed
