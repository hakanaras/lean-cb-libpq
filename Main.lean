import LibPQ

open LibPQ

def main : IO Unit := do
  let conn <- PQconnectdb "host=127.0.0.1 dbname=tunnelbau user=app password=a"
  let ConnStatusType.CONNECTION_OK := (<- PQstatus conn)
    | throw <| IO.userError "Connection to database failed"
  PQfinish conn
  IO.println "Successfully connected to the database and closed the connection."
