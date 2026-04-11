import LibPQTest.ResultCommons

open LibPQ

private def getConnInfoValue (options : Array _PQconninfoOption) (key : String) : TestM String := do
  let rec loop (index : Nat) : TestM String := do
    if h : index < options.size then
      let option := options[index]
      let keyword <- expectSome (<- lean_ffi_char_ptr_to_string option.keyword) s!"Failed to decode conninfo keyword at index {index}."
      if keyword == key then
        expectSome (<- lean_ffi_char_ptr_to_string option.val) s!"Missing conninfo value for key '{key}'."
      else
        loop (index + 1)
    else
      fail s!"Failed to find conninfo entry for key '{key}'."
  loop 0

def testCaseConnectionInfo := TestCase.mk "common connection/result functions" $ do
  let conn <- getConn

  let database <- IO.getEnv "PGDATABASE"
  let user <- IO.getEnv "PGUSER"
  let host <- IO.getEnv "PGHOST"
  let port <- IO.getEnv "PGPORT"

  expectEq ConnStatusType.CONNECTION_OK (<- PQstatus conn) "Unexpected connection status."
  expectEq PGTransactionStatusType.PQTRANS_IDLE (<- PQtransactionStatus conn) "Unexpected initial transaction status."
  expectEq database (<- PQdb conn) "Unexpected database name."
  expectEq user (<- PQuser conn) "Unexpected database user."
  expectEq host (<- PQhost conn) "Unexpected database host."
  expectEq port (<- PQport conn) "Unexpected database port."
  expectEq true ((<- PQbackendPID conn) > 0) "Expected a positive backend PID."
  expectEq true ((<- PQprotocolVersion conn) > 0) "Expected a positive protocol version."
  expectEq true ((<- PQserverVersion conn) > 0) "Expected a positive server version."
  expectEq true ((<- PQlibVersion) > 0) "Expected a positive libpq version."
  expectEq 1 (<- PQisthreadsafe) "Expected a thread-safe libpq build."
  expectEq true ((<- PQclientEncoding conn) >= 0) "Expected a known client encoding id."
  expectEq 0 (<- PQsetClientEncoding conn "UTF8") "Failed to set client encoding to UTF8."
  expectEq (some "UTF8") (<- PQparameterStatus conn "client_encoding") "Unexpected client_encoding parameter status."
  let serverVersion <- expectSome (<- PQparameterStatus conn "server_version") "Missing server_version parameter status."
  expectEq true (!serverVersion.isEmpty) "Expected a non-empty server_version parameter status."

  expectEq "'O''Reilly'" (<- PQescapeLiteral conn "O'Reilly") "Unexpected escaped SQL literal."
  expectEq "\"select\"" (<- PQescapeIdentifier conn "select") "Unexpected escaped SQL identifier."

  let (parsedConnInfo, parseError, freeingHandle) <- PQconninfoParse_ "host=localhost port=5432 dbname=lean_cb_libpq_test user=app"
  -- TODO: Struct naming is not yet working correctly from lean-c-bridge
  -- addCleanup freeingHandle
  expectEq none parseError "Unexpected parse error from PQconninfoParse_."
  expectEq "localhost" (<- getConnInfoValue parsedConnInfo "host") "Unexpected host in parsed conninfo."
  expectEq "5432" (<- getConnInfoValue parsedConnInfo "port") "Unexpected port in parsed conninfo."
  expectEq "lean_cb_libpq_test" (<- getConnInfoValue parsedConnInfo "dbname") "Unexpected dbname in parsed conninfo."
  expectEq "app" (<- getConnInfoValue parsedConnInfo "user") "Unexpected user in parsed conninfo."

  let queryResult <- PQexec conn "SELECT id AS person_id, last_name FROM personnel WHERE id = 1;"
  addCleanup queryResult
  checkQueryResult queryResult 1 2
  expectEq "person_id" (<- PQfname queryResult 0) "Unexpected first field name."
  expectEq 1 (<- PQfnumber queryResult "last_name") "Unexpected field number for last_name."

  let updateResult <- PQexec conn "UPDATE personnel SET age = age + 1 WHERE id = 1;"
  addCleanup updateResult
  checkUpdateResult updateResult
  expectEq "1" (<- PQcmdTuples updateResult) "Unexpected row count for update command."
