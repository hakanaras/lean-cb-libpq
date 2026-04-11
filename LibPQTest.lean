import LibPQTest.Commons
import LibPQTest.Cases.Binary
import LibPQTest.Cases.ConnectionInfo
import LibPQTest.Cases.Prepared
import LibPQTest.Cases.PQexec
import LibPQTest.Cases.PQexecParams
import LibPQTest.Cases.PQsendQuery

def testCases := [
  testCasePQexec,
  testCasePQexecParams,
  testCasePQprepareExecPrepared,
  testCasePQprepareExecPreparedNoParams,
  -- testCasePQsendQuery,
  -- testCasePQsendQueryParams,
  -- testCasePQsendPrepareQueryPrepared,
  -- testCasePQsendPrepareQueryPreparedNoParams,
  testCaseBinaryRoundTrip,
  testCaseConnectionInfo
]
