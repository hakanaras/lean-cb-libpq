import LibPQTest.Expectable

open LibPQ

def testCasePQexecParams := TestCase.mk "PQexecParams_" $ do
  let conn <- getConn
  let minId <- PQmakeTextParam_ 20 "2"
  let supervisor <- PQmakeTextParam_ 25 "Knuth"
  addCleanup minId
  addCleanup supervisor
  let result <- PQexecParams_ conn
    "SELECT id, last_name, age FROM personnel WHERE id >= $1::bigint AND supervisor IS NOT DISTINCT FROM $2 ORDER BY id;"
    #[minId, supervisor]
    0
  addCleanup result
  checkQueryResult result 3 3
  expectQueryResult result [
    (2, "Ritchie", 45),
    (5, "Kernighan", 35),
    (6, "Torvalds", 29)
  ]
