import LibPQTest.Expectable

open LibPQ

-- def testCasePQsendQuery := TestCase.mk "PQsendQuery" $ do
--   let conn <- getConn
--   checkSuccessCode "PQsendQuery" (<- PQsendQuery conn "SELECT id, last_name FROM personnel WHERE id = 4;")
--   let result <- getSingleAsyncResult
--   checkQueryResult result 1 2
--   expectQueryResult result [
--     (4, "Gosling")
--   ]

-- def testCasePQsendQueryParams := TestCase.mk "PQsendQueryParams_" $ do
--   let conn <- getConn
--   let minAge <- PQmakeTextParam_ 21 "30"
--   addCleanup minAge
--   checkSuccessCode "PQsendQueryParams_" (<- PQsendQueryParams_ conn
--     "SELECT id, last_name FROM personnel WHERE age >= $1::smallint ORDER BY id;"
--     #[minAge]
--     0)
--   let result <- getSingleAsyncResult
--   checkQueryResult result 4 2
--   expectQueryResult result [
--     (1, "Knuth"),
--     (2, "Ritchie"),
--     (3, "Stroustrup"),
--     (5, "Kernighan")
--   ]

-- def testCasePQsendPrepareQueryPreparedNoParams := TestCase.mk "PQsendPrepare + PQsendQueryPrepared_ (no params)" $ do
--   let conn <- getConn
--   checkSuccessCode "PQsendPrepare" (<- PQsendPrepare conn "async_count_stmt" "SELECT COUNT(*) FROM personnel WHERE supervisor IS NOT NULL;" #[])
--   let prepareResult <- getSingleAsyncResult
--   checkUpdateResult prepareResult

--   checkSuccessCode "PQsendQueryPrepared_" (<- PQsendQueryPrepared_ conn "async_count_stmt" #[] 0)
--   let result <- getSingleAsyncResult
--   checkQueryResult result 1 1
--   expectQueryResult result [5]

-- def testCasePQsendPrepareQueryPrepared := TestCase.mk "PQsendPrepare + PQsendQueryPrepared_" $ do
--   let conn <- getConn
--   checkSuccessCode "PQsendPrepare" (<- PQsendPrepare conn
--     "async_by_supervisor_stmt"
--     "SELECT id, last_name FROM personnel WHERE supervisor IS NOT DISTINCT FROM $1 ORDER BY id;"
--     #[25])
--   let prepareResult <- getSingleAsyncResult
--   checkUpdateResult prepareResult

--   let supervisor <- PQmakeTextParam_ 25 "Knuth"
--   addCleanup supervisor
--   checkSuccessCode "PQsendQueryPrepared_" (<- PQsendQueryPrepared_ conn "async_by_supervisor_stmt" #[supervisor] 0)
--   let result <- getSingleAsyncResult
--   checkQueryResult result 3 2
--   expectQueryResult result [
--     (2, "Ritchie"),
--     (5, "Kernighan"),
--     (6, "Torvalds")
--   ]
