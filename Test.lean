import LibPQ

open LibPQ

private def getEnv (name : String) : IO String := do
  match (← IO.getEnv name) with
  | some value => pure value
  | none => throw $ IO.userError s!"Environment variable '{name}' is not set."

private def mkConnStringProperty (name : String) : IO String := do
  let value <- getEnv s!"DB_{name.toUpper}"
  pure s!"{name}={value}"

private def connString : IO String :=
  String.intercalate " "
    <$> ["host", "port", "dbname", "user", "password"].mapM mkConnStringProperty

def main : IO Unit := do
  let conn <- connString >>= PQconnectdb
  let ConnStatusType.CONNECTION_OK := (<- PQstatus conn)
    | throw <| IO.userError "Connection to database failed"
  let conninfoDefaults <- PQconndefaults_
  conninfoDefaults.forM fun x => do
    let keyword <- lean_ffi_char_ptr_to_string x.keyword
    let envvar <- lean_ffi_char_ptr_to_string x.envvar
    let compiled <- lean_ffi_char_ptr_to_string x.compiled
    IO.println s!"Keyword: {keyword}, EnvVar: {envvar}, Compiled: {compiled}"
  PQfinish conn
  IO.println "Successfully connected to the database and closed the connection."
