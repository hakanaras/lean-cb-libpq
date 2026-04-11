import LibPQTest.ResultCommons
import LibPQTest.Expectable

open LibPQ

def testCasePQexec := TestCase.mk "PQexec" $
  do
    let result <- PQexec (<- getConn) "SELECT id, last_name, age FROM personnel WHERE id IN (1, 2, 3) ORDER BY id;"
    addCleanup result
    checkQueryResult result 3 3
    expectQueryResult result [
      (1, "Knuth", 30),
      (2, "Ritchie", 45),
      (3, "Stroustrup", 50)
    ]
    succeed
