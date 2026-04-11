import LibPQTest.ResultCommons

open LibPQ

private def samplePayload : ByteArray := ByteArray.mk #[0, 1, 2, 10, 255]

def testCaseBinaryRoundTrip := TestCase.mk "Binary data" $ do
  let conn <- getConn
  let idParam <- PQmakeTextParam_ 20 "2"
  let payloadParam <- PQmakeBinaryParam_ 17 samplePayload
  addCleanup idParam
  addCleanup payloadParam

  let insertResult <- PQexecParams_ conn
    "INSERT INTO binaries (id, label, payload) VALUES ($1::bigint, 'roundtrip', $2::bytea);"
    #[idParam, payloadParam]
    0
  addCleanup insertResult
  checkUpdateResult insertResult
  expectEq "1" (<- PQcmdTuples insertResult) "Unexpected row count for bytea insert."

  let dbsideCheckResult <- PQexec conn "SELECT TRUE FROM binaries WHERE id = 2 AND label = 'roundtrip' AND payload = '\\x0001020aff'::bytea;"
  addCleanup dbsideCheckResult
  checkQueryResult dbsideCheckResult 1 1

  let fetchId <- PQmakeTextParam_ 20 "2"
  addCleanup fetchId
  let result <- PQexecParams_ conn
    "SELECT payload FROM binaries WHERE id = $1::bigint;"
    #[fetchId]
    1
  addCleanup result
  checkQueryResult result 1 1
  expectEq 1 (<- PQbinaryTuples result) "Expected a binary result set."
  expectEq 0 (<- PQgetisnull result 0 0) "Expected a non-null bytea value."
  expectEq 5 (<- PQgetlength result 0 0) "Unexpected bytea payload length."
  let actual <- getBinaryValue result 0 0
  expectEq samplePayload actual "Bytea round-trip mismatch."
