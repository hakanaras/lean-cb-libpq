namespace LibPQ

opaque PGconnPtr : Type

@[extern "lean_ffi_PQconnectStart"]
opaque PQconnectStart : @& String -> IO PGconnPtr

@[extern "lean_ffi_PQconnectStartParams"]
opaque PQconnectStartParams : @& Array String -> @& Array String -> @& Int -> IO PGconnPtr

inductive PostgresPollingStatusType where
  | PGRES_POLLING_FAILED
  | PGRES_POLLING_READING
  | PGRES_POLLING_WRITING
  | PGRES_POLLING_OK
  | PGRES_POLLING_ACTIVE
  | other (value : Int)
  deriving Repr, BEq

@[export ffi_to_PostgresPollingStatusType]
def ffi_to_PostgresPollingStatusType (value : Int) : PostgresPollingStatusType :=
  match value with
  | 0 => .PGRES_POLLING_FAILED
  | 1 => .PGRES_POLLING_READING
  | 2 => .PGRES_POLLING_WRITING
  | 3 => .PGRES_POLLING_OK
  | 4 => .PGRES_POLLING_ACTIVE
  | other => .other other

@[export ffi_from_PostgresPollingStatusType]
def ffi_from_PostgresPollingStatusType (value : PostgresPollingStatusType) : Int :=
  match value with
  | .PGRES_POLLING_FAILED => 0
  | .PGRES_POLLING_READING => 1
  | .PGRES_POLLING_WRITING => 2
  | .PGRES_POLLING_OK => 3
  | .PGRES_POLLING_ACTIVE => 4
  | .other other => other

@[extern "lean_ffi_PQconnectPoll"]
opaque PQconnectPoll : @& PGconnPtr -> IO PostgresPollingStatusType

@[extern "lean_ffi_PQconnectdb"]
opaque PQconnectdb : @& String -> IO PGconnPtr

@[extern "lean_ffi_PQconnectdbParams"]
opaque PQconnectdbParams : @& Array String -> @& Array String -> @& Int -> IO PGconnPtr

@[extern "lean_ffi_PQsetdbLogin"]
opaque PQsetdbLogin : @& String -> @& String -> @& String -> @& String -> @& String -> @& String -> IO PGconnPtr

@[extern "lean_ffi_PQfinish"]
opaque PQfinish : @& PGconnPtr -> IO Unit

opaque PQconninfoOptionPtr : Type

@[extern "lean_ffi_PQconninfoFree"]
opaque PQconninfoFree : @& PQconninfoOptionPtr -> IO Unit

@[extern "lean_ffi_PQresetStart"]
opaque PQresetStart : @& PGconnPtr -> IO Int

@[extern "lean_ffi_PQresetPoll"]
opaque PQresetPoll : @& PGconnPtr -> IO PostgresPollingStatusType

@[extern "lean_ffi_PQreset"]
opaque PQreset : @& PGconnPtr -> IO Unit

opaque PGcancelConnPtr : Type

@[extern "lean_ffi_PQcancelCreate"]
opaque PQcancelCreate : @& PGconnPtr -> IO PGcancelConnPtr

@[extern "lean_ffi_PQcancelStart"]
opaque PQcancelStart : @& PGcancelConnPtr -> IO Int

@[extern "lean_ffi_PQcancelBlocking"]
opaque PQcancelBlocking : @& PGcancelConnPtr -> IO Int

@[extern "lean_ffi_PQcancelPoll"]
opaque PQcancelPoll : @& PGcancelConnPtr -> IO PostgresPollingStatusType

inductive ConnStatusType where
  | CONNECTION_OK
  | CONNECTION_BAD
  | CONNECTION_STARTED
  | CONNECTION_MADE
  | CONNECTION_AWAITING_RESPONSE
  | CONNECTION_AUTH_OK
  | CONNECTION_SETENV
  | CONNECTION_SSL_STARTUP
  | CONNECTION_NEEDED
  | CONNECTION_CHECK_WRITABLE
  | CONNECTION_CONSUME
  | CONNECTION_GSS_STARTUP
  | CONNECTION_CHECK_TARGET
  | CONNECTION_CHECK_STANDBY
  | CONNECTION_ALLOCATED
  | CONNECTION_AUTHENTICATING
  | other (value : Int)
  deriving Repr, BEq

@[export ffi_to_ConnStatusType]
def ffi_to_ConnStatusType (value : Int) : ConnStatusType :=
  match value with
  | 0 => .CONNECTION_OK
  | 1 => .CONNECTION_BAD
  | 2 => .CONNECTION_STARTED
  | 3 => .CONNECTION_MADE
  | 4 => .CONNECTION_AWAITING_RESPONSE
  | 5 => .CONNECTION_AUTH_OK
  | 6 => .CONNECTION_SETENV
  | 7 => .CONNECTION_SSL_STARTUP
  | 8 => .CONNECTION_NEEDED
  | 9 => .CONNECTION_CHECK_WRITABLE
  | 10 => .CONNECTION_CONSUME
  | 11 => .CONNECTION_GSS_STARTUP
  | 12 => .CONNECTION_CHECK_TARGET
  | 13 => .CONNECTION_CHECK_STANDBY
  | 14 => .CONNECTION_ALLOCATED
  | 15 => .CONNECTION_AUTHENTICATING
  | other => .other other

@[export ffi_from_ConnStatusType]
def ffi_from_ConnStatusType (value : ConnStatusType) : Int :=
  match value with
  | .CONNECTION_OK => 0
  | .CONNECTION_BAD => 1
  | .CONNECTION_STARTED => 2
  | .CONNECTION_MADE => 3
  | .CONNECTION_AWAITING_RESPONSE => 4
  | .CONNECTION_AUTH_OK => 5
  | .CONNECTION_SETENV => 6
  | .CONNECTION_SSL_STARTUP => 7
  | .CONNECTION_NEEDED => 8
  | .CONNECTION_CHECK_WRITABLE => 9
  | .CONNECTION_CONSUME => 10
  | .CONNECTION_GSS_STARTUP => 11
  | .CONNECTION_CHECK_TARGET => 12
  | .CONNECTION_CHECK_STANDBY => 13
  | .CONNECTION_ALLOCATED => 14
  | .CONNECTION_AUTHENTICATING => 15
  | .other other => other

@[extern "lean_ffi_PQcancelStatus"]
opaque PQcancelStatus : @& PGcancelConnPtr -> IO ConnStatusType

@[extern "lean_ffi_PQcancelSocket"]
opaque PQcancelSocket : @& PGcancelConnPtr -> IO Int

@[extern "lean_ffi_PQcancelErrorMessage"]
opaque PQcancelErrorMessage : @& PGcancelConnPtr -> IO String

@[extern "lean_ffi_PQcancelReset"]
opaque PQcancelReset : @& PGcancelConnPtr -> IO Unit

@[extern "lean_ffi_PQcancelFinish"]
opaque PQcancelFinish : @& PGcancelConnPtr -> IO Unit

opaque PGcancelPtr : Type

@[extern "lean_ffi_PQgetCancel"]
opaque PQgetCancel : @& PGconnPtr -> IO PGcancelPtr

@[extern "lean_ffi_PQfreeCancel"]
opaque PQfreeCancel : @& PGcancelPtr -> IO Unit

@[extern "lean_ffi_PQcancel"]
opaque PQcancel : @& PGcancelPtr -> IO (Int × String)

@[extern "lean_ffi_PQrequestCancel"]
opaque PQrequestCancel : @& PGconnPtr -> IO Int

@[extern "lean_ffi_PQdb"]
opaque PQdb : @& PGconnPtr -> IO String

@[extern "lean_ffi_PQuser"]
opaque PQuser : @& PGconnPtr -> IO String

@[extern "lean_ffi_PQpass"]
opaque PQpass : @& PGconnPtr -> IO String

@[extern "lean_ffi_PQhost"]
opaque PQhost : @& PGconnPtr -> IO String

@[extern "lean_ffi_PQhostaddr"]
opaque PQhostaddr : @& PGconnPtr -> IO String

@[extern "lean_ffi_PQport"]
opaque PQport : @& PGconnPtr -> IO String

@[extern "lean_ffi_PQtty"]
opaque PQtty : @& PGconnPtr -> IO String

@[extern "lean_ffi_PQoptions"]
opaque PQoptions : @& PGconnPtr -> IO String

@[extern "lean_ffi_PQstatus"]
opaque PQstatus : @& PGconnPtr -> IO ConnStatusType

inductive PGTransactionStatusType where
  | PQTRANS_IDLE
  | PQTRANS_ACTIVE
  | PQTRANS_INTRANS
  | PQTRANS_INERROR
  | PQTRANS_UNKNOWN
  | other (value : Int)
  deriving Repr, BEq

@[export ffi_to_PGTransactionStatusType]
def ffi_to_PGTransactionStatusType (value : Int) : PGTransactionStatusType :=
  match value with
  | 0 => .PQTRANS_IDLE
  | 1 => .PQTRANS_ACTIVE
  | 2 => .PQTRANS_INTRANS
  | 3 => .PQTRANS_INERROR
  | 4 => .PQTRANS_UNKNOWN
  | other => .other other

@[export ffi_from_PGTransactionStatusType]
def ffi_from_PGTransactionStatusType (value : PGTransactionStatusType) : Int :=
  match value with
  | .PQTRANS_IDLE => 0
  | .PQTRANS_ACTIVE => 1
  | .PQTRANS_INTRANS => 2
  | .PQTRANS_INERROR => 3
  | .PQTRANS_UNKNOWN => 4
  | .other other => other

@[extern "lean_ffi_PQtransactionStatus"]
opaque PQtransactionStatus : @& PGconnPtr -> IO PGTransactionStatusType

@[extern "lean_ffi_PQparameterStatus"]
opaque PQparameterStatus : @& PGconnPtr -> @& String -> IO (Option String)

@[extern "lean_ffi_PQprotocolVersion"]
opaque PQprotocolVersion : @& PGconnPtr -> IO Int

@[extern "lean_ffi_PQfullProtocolVersion"]
opaque PQfullProtocolVersion : @& PGconnPtr -> IO Int

@[extern "lean_ffi_PQserverVersion"]
opaque PQserverVersion : @& PGconnPtr -> IO Int

@[extern "lean_ffi_PQerrorMessage"]
opaque PQerrorMessage : @& PGconnPtr -> IO String

@[extern "lean_ffi_PQsocket"]
opaque PQsocket : @& PGconnPtr -> IO Int

@[extern "lean_ffi_PQbackendPID"]
opaque PQbackendPID : @& PGconnPtr -> IO Int

inductive PGpipelineStatus where
  | PQ_PIPELINE_OFF
  | PQ_PIPELINE_ON
  | PQ_PIPELINE_ABORTED
  | other (value : Int)
  deriving Repr, BEq

@[export ffi_to_PGpipelineStatus]
def ffi_to_PGpipelineStatus (value : Int) : PGpipelineStatus :=
  match value with
  | 0 => .PQ_PIPELINE_OFF
  | 1 => .PQ_PIPELINE_ON
  | 2 => .PQ_PIPELINE_ABORTED
  | other => .other other

@[export ffi_from_PGpipelineStatus]
def ffi_from_PGpipelineStatus (value : PGpipelineStatus) : Int :=
  match value with
  | .PQ_PIPELINE_OFF => 0
  | .PQ_PIPELINE_ON => 1
  | .PQ_PIPELINE_ABORTED => 2
  | .other other => other

@[extern "lean_ffi_PQpipelineStatus"]
opaque PQpipelineStatus : @& PGconnPtr -> IO PGpipelineStatus

@[extern "lean_ffi_PQconnectionNeedsPassword"]
opaque PQconnectionNeedsPassword : @& PGconnPtr -> IO Int

@[extern "lean_ffi_PQconnectionUsedPassword"]
opaque PQconnectionUsedPassword : @& PGconnPtr -> IO Int

@[extern "lean_ffi_PQconnectionUsedGSSAPI"]
opaque PQconnectionUsedGSSAPI : @& PGconnPtr -> IO Int

@[extern "lean_ffi_PQclientEncoding"]
opaque PQclientEncoding : @& PGconnPtr -> IO Int

@[extern "lean_ffi_PQsetClientEncoding"]
opaque PQsetClientEncoding : @& PGconnPtr -> @& String -> IO Int

@[extern "lean_ffi_PQsslInUse"]
opaque PQsslInUse : @& PGconnPtr -> IO Int

@[extern "lean_ffi_PQsslAttribute"]
opaque PQsslAttribute : @& PGconnPtr -> @& String -> IO (Option String)

@[extern "lean_ffi_PQsslAttributeNames"]
opaque PQsslAttributeNames : @& PGconnPtr -> IO (Array String)

@[extern "lean_ffi_PQinitSSL"]
opaque PQinitSSL : @& Int -> IO Unit

@[extern "lean_ffi_PQinitOpenSSL"]
opaque PQinitOpenSSL : @& Int -> @& Int -> IO Unit

@[extern "lean_ffi_PQgssEncInUse"]
opaque PQgssEncInUse : @& PGconnPtr -> IO Int

opaque VoidPtr : Type

@[extern "lean_ffi_PQgetgssctx"]
opaque PQgetgssctx : @& PGconnPtr -> IO VoidPtr

inductive PGVerbosity where
  | PQERRORS_TERSE
  | PQERRORS_DEFAULT
  | PQERRORS_VERBOSE
  | PQERRORS_SQLSTATE
  | other (value : Int)
  deriving Repr, BEq

@[export ffi_to_PGVerbosity]
def ffi_to_PGVerbosity (value : Int) : PGVerbosity :=
  match value with
  | 0 => .PQERRORS_TERSE
  | 1 => .PQERRORS_DEFAULT
  | 2 => .PQERRORS_VERBOSE
  | 3 => .PQERRORS_SQLSTATE
  | other => .other other

@[export ffi_from_PGVerbosity]
def ffi_from_PGVerbosity (value : PGVerbosity) : Int :=
  match value with
  | .PQERRORS_TERSE => 0
  | .PQERRORS_DEFAULT => 1
  | .PQERRORS_VERBOSE => 2
  | .PQERRORS_SQLSTATE => 3
  | .other other => other

@[extern "lean_ffi_PQsetErrorVerbosity"]
opaque PQsetErrorVerbosity : @& PGconnPtr -> @& PGVerbosity -> IO PGVerbosity

inductive PGContextVisibility where
  | PQSHOW_CONTEXT_NEVER
  | PQSHOW_CONTEXT_ERRORS
  | PQSHOW_CONTEXT_ALWAYS
  | other (value : Int)
  deriving Repr, BEq

@[export ffi_to_PGContextVisibility]
def ffi_to_PGContextVisibility (value : Int) : PGContextVisibility :=
  match value with
  | 0 => .PQSHOW_CONTEXT_NEVER
  | 1 => .PQSHOW_CONTEXT_ERRORS
  | 2 => .PQSHOW_CONTEXT_ALWAYS
  | other => .other other

@[export ffi_from_PGContextVisibility]
def ffi_from_PGContextVisibility (value : PGContextVisibility) : Int :=
  match value with
  | .PQSHOW_CONTEXT_NEVER => 0
  | .PQSHOW_CONTEXT_ERRORS => 1
  | .PQSHOW_CONTEXT_ALWAYS => 2
  | .other other => other

@[extern "lean_ffi_PQsetErrorContextVisibility"]
opaque PQsetErrorContextVisibility : @& PGconnPtr -> @& PGContextVisibility -> IO PGContextVisibility

-- Omitted PQsetNoticeReceiver: type is not pointer-like

-- Omitted PQsetNoticeProcessor: type is not pointer-like

-- Omitted PQregisterThreadLock: type is not pointer-like

@[extern "lean_ffi_PQuntrace"]
opaque PQuntrace : @& PGconnPtr -> IO Unit

@[extern "lean_ffi_PQsetTraceFlags"]
opaque PQsetTraceFlags : @& PGconnPtr -> @& Int -> IO Unit

opaque PGresultPtr : Type

@[extern "lean_ffi_PQexec"]
opaque PQexec : @& PGconnPtr -> @& String -> IO PGresultPtr

@[extern "lean_ffi_PQprepare"]
opaque PQprepare : @& PGconnPtr -> @& String -> @& String -> @& Array Nat -> IO PGresultPtr

@[extern "lean_ffi_PQsendQuery"]
opaque PQsendQuery : @& PGconnPtr -> @& String -> IO Int

@[extern "lean_ffi_PQsendPrepare"]
opaque PQsendPrepare : @& PGconnPtr -> @& String -> @& String -> @& Array Nat -> IO Int

@[extern "lean_ffi_PQsetSingleRowMode"]
opaque PQsetSingleRowMode : @& PGconnPtr -> IO Int

@[extern "lean_ffi_PQsetChunkedRowsMode"]
opaque PQsetChunkedRowsMode : @& PGconnPtr -> @& Int -> IO Int

@[extern "lean_ffi_PQgetResult"]
opaque PQgetResult : @& PGconnPtr -> IO PGresultPtr

@[extern "lean_ffi_PQisBusy"]
opaque PQisBusy : @& PGconnPtr -> IO Int

@[extern "lean_ffi_PQconsumeInput"]
opaque PQconsumeInput : @& PGconnPtr -> IO Int

@[extern "lean_ffi_PQenterPipelineMode"]
opaque PQenterPipelineMode : @& PGconnPtr -> IO Int

@[extern "lean_ffi_PQexitPipelineMode"]
opaque PQexitPipelineMode : @& PGconnPtr -> IO Int

@[extern "lean_ffi_PQpipelineSync"]
opaque PQpipelineSync : @& PGconnPtr -> IO Int

@[extern "lean_ffi_PQsendFlushRequest"]
opaque PQsendFlushRequest : @& PGconnPtr -> IO Int

@[extern "lean_ffi_PQsendPipelineSync"]
opaque PQsendPipelineSync : @& PGconnPtr -> IO Int

opaque CharPtr : Type

opaque pgNotifyPtr : Type

structure pgNotify where
  relname : CharPtr
  be_pid : Int
  extra : CharPtr
  next : pgNotifyPtr

@[export ffi_to_pgNotify]
def ffi_to_pgNotify (relname : CharPtr) (be_pid : Int) (extra : CharPtr) (next : pgNotifyPtr) : pgNotify :=
  { relname := relname, be_pid := be_pid, extra := extra, next := next }

@[export ffi_get_relname_pgNotify]
def ffi_get_relname_pgNotify (value : pgNotify) : CharPtr :=
  value.relname

@[export ffi_get_be_pid_pgNotify]
def ffi_get_be_pid_pgNotify (value : pgNotify) : Int :=
  value.be_pid

@[export ffi_get_extra_pgNotify]
def ffi_get_extra_pgNotify (value : pgNotify) : CharPtr :=
  value.extra

@[export ffi_get_next_pgNotify]
def ffi_get_next_pgNotify (value : pgNotify) : pgNotifyPtr :=
  value.next

@[extern "lean_ffi_PQnotifies"]
opaque PQnotifies : @& PGconnPtr -> IO (Option pgNotify)

@[extern "lean_ffi_PQputCopyData"]
opaque PQputCopyData : @& PGconnPtr -> @& String -> IO Int

@[extern "lean_ffi_PQputCopyEnd"]
opaque PQputCopyEnd : @& PGconnPtr -> @& Option String -> IO Int

@[extern "lean_ffi_PQgetCopyData"]
opaque PQgetCopyData : @& PGconnPtr -> @& Int -> IO (Int × Option String)

@[extern "lean_ffi_PQsetnonblocking"]
opaque PQsetnonblocking : @& PGconnPtr -> @& Int -> IO Int

@[extern "lean_ffi_PQisnonblocking"]
opaque PQisnonblocking : @& PGconnPtr -> IO Int

@[extern "lean_ffi_PQisthreadsafe"]
opaque PQisthreadsafe : IO Int

inductive PGPing where
  | PQPING_OK
  | PQPING_REJECT
  | PQPING_NO_RESPONSE
  | PQPING_NO_ATTEMPT
  | other (value : Int)
  deriving Repr, BEq

@[export ffi_to_PGPing]
def ffi_to_PGPing (value : Int) : PGPing :=
  match value with
  | 0 => .PQPING_OK
  | 1 => .PQPING_REJECT
  | 2 => .PQPING_NO_RESPONSE
  | 3 => .PQPING_NO_ATTEMPT
  | other => .other other

@[export ffi_from_PGPing]
def ffi_from_PGPing (value : PGPing) : Int :=
  match value with
  | .PQPING_OK => 0
  | .PQPING_REJECT => 1
  | .PQPING_NO_RESPONSE => 2
  | .PQPING_NO_ATTEMPT => 3
  | .other other => other

@[extern "lean_ffi_PQping"]
opaque PQping : @& String -> IO PGPing

@[extern "lean_ffi_PQpingParams"]
opaque PQpingParams : @& Array String -> @& Array String -> @& Int -> IO PGPing

@[extern "lean_ffi_PQflush"]
opaque PQflush : @& PGconnPtr -> IO Int

opaque IntPtr : Type

opaque PQArgBlockPtr : Type

@[extern "lean_ffi_PQfn"]
opaque PQfn : @& PGconnPtr -> @& Int -> @& IntPtr -> @& IntPtr -> @& Int -> @& PQArgBlockPtr -> @& Int -> IO PGresultPtr

inductive ExecStatusType where
  | PGRES_EMPTY_QUERY
  | PGRES_COMMAND_OK
  | PGRES_TUPLES_OK
  | PGRES_COPY_OUT
  | PGRES_COPY_IN
  | PGRES_BAD_RESPONSE
  | PGRES_NONFATAL_ERROR
  | PGRES_FATAL_ERROR
  | PGRES_COPY_BOTH
  | PGRES_SINGLE_TUPLE
  | PGRES_PIPELINE_SYNC
  | PGRES_PIPELINE_ABORTED
  | PGRES_TUPLES_CHUNK
  | other (value : Int)
  deriving Repr, BEq

@[export ffi_to_ExecStatusType]
def ffi_to_ExecStatusType (value : Int) : ExecStatusType :=
  match value with
  | 0 => .PGRES_EMPTY_QUERY
  | 1 => .PGRES_COMMAND_OK
  | 2 => .PGRES_TUPLES_OK
  | 3 => .PGRES_COPY_OUT
  | 4 => .PGRES_COPY_IN
  | 5 => .PGRES_BAD_RESPONSE
  | 6 => .PGRES_NONFATAL_ERROR
  | 7 => .PGRES_FATAL_ERROR
  | 8 => .PGRES_COPY_BOTH
  | 9 => .PGRES_SINGLE_TUPLE
  | 10 => .PGRES_PIPELINE_SYNC
  | 11 => .PGRES_PIPELINE_ABORTED
  | 12 => .PGRES_TUPLES_CHUNK
  | other => .other other

@[export ffi_from_ExecStatusType]
def ffi_from_ExecStatusType (value : ExecStatusType) : Int :=
  match value with
  | .PGRES_EMPTY_QUERY => 0
  | .PGRES_COMMAND_OK => 1
  | .PGRES_TUPLES_OK => 2
  | .PGRES_COPY_OUT => 3
  | .PGRES_COPY_IN => 4
  | .PGRES_BAD_RESPONSE => 5
  | .PGRES_NONFATAL_ERROR => 6
  | .PGRES_FATAL_ERROR => 7
  | .PGRES_COPY_BOTH => 8
  | .PGRES_SINGLE_TUPLE => 9
  | .PGRES_PIPELINE_SYNC => 10
  | .PGRES_PIPELINE_ABORTED => 11
  | .PGRES_TUPLES_CHUNK => 12
  | .other other => other

@[extern "lean_ffi_PQresultStatus"]
opaque PQresultStatus : @& PGresultPtr -> IO ExecStatusType

@[extern "lean_ffi_PQresStatus"]
opaque PQresStatus : @& ExecStatusType -> IO String

@[extern "lean_ffi_PQresultErrorMessage"]
opaque PQresultErrorMessage : @& PGresultPtr -> IO String

@[extern "lean_ffi_PQresultVerboseErrorMessage"]
opaque PQresultVerboseErrorMessage : @& PGresultPtr -> @& PGVerbosity -> @& PGContextVisibility -> IO String

@[extern "lean_ffi_PQresultErrorField"]
opaque PQresultErrorField : @& PGresultPtr -> @& Int -> IO String

@[extern "lean_ffi_PQntuples"]
opaque PQntuples : @& PGresultPtr -> IO Int

@[extern "lean_ffi_PQnfields"]
opaque PQnfields : @& PGresultPtr -> IO Int

@[extern "lean_ffi_PQbinaryTuples"]
opaque PQbinaryTuples : @& PGresultPtr -> IO Int

@[extern "lean_ffi_PQfname"]
opaque PQfname : @& PGresultPtr -> @& Int -> IO String

@[extern "lean_ffi_PQfnumber"]
opaque PQfnumber : @& PGresultPtr -> @& String -> IO Int

@[extern "lean_ffi_PQftable"]
opaque PQftable : @& PGresultPtr -> @& Int -> IO Nat

@[extern "lean_ffi_PQftablecol"]
opaque PQftablecol : @& PGresultPtr -> @& Int -> IO Int

@[extern "lean_ffi_PQfformat"]
opaque PQfformat : @& PGresultPtr -> @& Int -> IO Int

@[extern "lean_ffi_PQftype"]
opaque PQftype : @& PGresultPtr -> @& Int -> IO Nat

@[extern "lean_ffi_PQfsize"]
opaque PQfsize : @& PGresultPtr -> @& Int -> IO Int

@[extern "lean_ffi_PQfmod"]
opaque PQfmod : @& PGresultPtr -> @& Int -> IO Int

@[extern "lean_ffi_PQcmdStatus"]
opaque PQcmdStatus : @& PGresultPtr -> IO String

@[extern "lean_ffi_PQoidValue"]
opaque PQoidValue : @& PGresultPtr -> IO Nat

@[extern "lean_ffi_PQcmdTuples"]
opaque PQcmdTuples : @& PGresultPtr -> IO String

@[extern "lean_ffi_PQgetlength"]
opaque PQgetlength : @& PGresultPtr -> @& Int -> @& Int -> IO Int

@[extern "lean_ffi_PQgetisnull"]
opaque PQgetisnull : @& PGresultPtr -> @& Int -> @& Int -> IO Int

@[extern "lean_ffi_PQnparams"]
opaque PQnparams : @& PGresultPtr -> IO Int

@[extern "lean_ffi_PQparamtype"]
opaque PQparamtype : @& PGresultPtr -> @& Int -> IO Nat

@[extern "lean_ffi_PQdescribePrepared"]
opaque PQdescribePrepared : @& PGconnPtr -> @& String -> IO PGresultPtr

@[extern "lean_ffi_PQdescribePortal"]
opaque PQdescribePortal : @& PGconnPtr -> @& String -> IO PGresultPtr

@[extern "lean_ffi_PQsendDescribePrepared"]
opaque PQsendDescribePrepared : @& PGconnPtr -> @& String -> IO Int

@[extern "lean_ffi_PQsendDescribePortal"]
opaque PQsendDescribePortal : @& PGconnPtr -> @& String -> IO Int

@[extern "lean_ffi_PQclosePrepared"]
opaque PQclosePrepared : @& PGconnPtr -> @& String -> IO PGresultPtr

@[extern "lean_ffi_PQclosePortal"]
opaque PQclosePortal : @& PGconnPtr -> @& String -> IO PGresultPtr

@[extern "lean_ffi_PQsendClosePrepared"]
opaque PQsendClosePrepared : @& PGconnPtr -> @& String -> IO Int

@[extern "lean_ffi_PQsendClosePortal"]
opaque PQsendClosePortal : @& PGconnPtr -> @& String -> IO Int

@[extern "lean_ffi_PQclear"]
opaque PQclear : @& PGresultPtr -> IO Unit

@[extern "lean_ffi_PQfreemem"]
opaque PQfreemem : @& VoidPtr -> IO Unit

@[extern "lean_ffi_PQmakeEmptyPGresult"]
opaque PQmakeEmptyPGresult : @& PGconnPtr -> @& ExecStatusType -> IO PGresultPtr

@[extern "lean_ffi_PQcopyResult"]
opaque PQcopyResult : @& PGresultPtr -> @& Int -> IO PGresultPtr

opaque PGresAttDescPtr : Type

@[extern "lean_ffi_PQsetResultAttrs"]
opaque PQsetResultAttrs : @& PGresultPtr -> @& Int -> @& PGresAttDescPtr -> IO Int

@[extern "lean_ffi_PQresultAlloc"]
opaque PQresultAlloc : @& PGresultPtr -> @& Nat -> IO VoidPtr

@[extern "lean_ffi_PQresultMemorySize"]
opaque PQresultMemorySize : @& PGresultPtr -> IO Nat

@[extern "lean_ffi_PQsetvalue"]
opaque PQsetvalue : @& PGresultPtr -> @& Int -> @& Int -> @& CharPtr -> @& Int -> IO Int

@[extern "lean_ffi_PQescapeLiteral"]
opaque PQescapeLiteral : @& PGconnPtr -> @& String -> IO String

@[extern "lean_ffi_PQescapeIdentifier"]
opaque PQescapeIdentifier : @& PGconnPtr -> @& String -> IO String

opaque FILEPtr : Type

@[extern "lean_ffi_PQdisplayTuples"]
opaque PQdisplayTuples : @& PGresultPtr -> @& FILEPtr -> @& Int -> @& CharPtr -> @& Int -> @& Int -> IO Unit

@[extern "lean_ffi_PQprintTuples"]
opaque PQprintTuples : @& PGresultPtr -> @& FILEPtr -> @& Int -> @& Int -> @& Int -> IO Unit

@[extern "lean_ffi_lo_open"]
opaque lo_open : @& PGconnPtr -> @& Nat -> @& Int -> IO Int

@[extern "lean_ffi_lo_close"]
opaque lo_close : @& PGconnPtr -> @& Int -> IO Int

@[extern "lean_ffi_lo_read"]
opaque lo_read : @& PGconnPtr -> @& Int -> @& CharPtr -> @& Nat -> IO Int

@[extern "lean_ffi_lo_write"]
opaque lo_write : @& PGconnPtr -> @& Int -> @& CharPtr -> @& Nat -> IO Int

@[extern "lean_ffi_lo_lseek"]
opaque lo_lseek : @& PGconnPtr -> @& Int -> @& Int -> @& Int -> IO Int

@[extern "lean_ffi_lo_lseek64"]
opaque lo_lseek64 : @& PGconnPtr -> @& Int -> @& Int -> @& Int -> IO Int

@[extern "lean_ffi_lo_creat"]
opaque lo_creat : @& PGconnPtr -> @& Int -> IO Nat

@[extern "lean_ffi_lo_create"]
opaque lo_create : @& PGconnPtr -> @& Nat -> IO Nat

@[extern "lean_ffi_lo_tell"]
opaque lo_tell : @& PGconnPtr -> @& Int -> IO Int

@[extern "lean_ffi_lo_tell64"]
opaque lo_tell64 : @& PGconnPtr -> @& Int -> IO Int

@[extern "lean_ffi_lo_truncate"]
opaque lo_truncate : @& PGconnPtr -> @& Int -> @& Nat -> IO Int

@[extern "lean_ffi_lo_truncate64"]
opaque lo_truncate64 : @& PGconnPtr -> @& Int -> @& Int -> IO Int

@[extern "lean_ffi_lo_unlink"]
opaque lo_unlink : @& PGconnPtr -> @& Nat -> IO Int

@[extern "lean_ffi_lo_import"]
opaque lo_import : @& PGconnPtr -> @& CharPtr -> IO Nat

@[extern "lean_ffi_lo_import_with_oid"]
opaque lo_import_with_oid : @& PGconnPtr -> @& CharPtr -> @& Nat -> IO Nat

@[extern "lean_ffi_lo_export"]
opaque lo_export : @& PGconnPtr -> @& Nat -> @& CharPtr -> IO Int

@[extern "lean_ffi_PQlibVersion"]
opaque PQlibVersion : IO Int

@[extern "lean_ffi_PQsocketPoll"]
opaque PQsocketPoll : @& Int -> @& Int -> @& Int -> @& Int -> IO Int

@[extern "lean_ffi_PQgetCurrentTimeUSec"]
opaque PQgetCurrentTimeUSec : IO Int

@[extern "lean_ffi_PQmblen"]
opaque PQmblen : @& CharPtr -> @& Int -> IO Int

@[extern "lean_ffi_PQmblenBounded"]
opaque PQmblenBounded : @& CharPtr -> @& Int -> IO Int

@[extern "lean_ffi_PQdsplen"]
opaque PQdsplen : @& CharPtr -> @& Int -> IO Int

@[extern "lean_ffi_PQenv2encoding"]
opaque PQenv2encoding : IO Int

@[extern "lean_ffi_PQencryptPassword"]
opaque PQencryptPassword : @& String -> @& String -> IO String

@[extern "lean_ffi_PQencryptPasswordConn"]
opaque PQencryptPasswordConn : @& PGconnPtr -> @& String -> @& String -> @& String -> IO String

@[extern "lean_ffi_PQchangePassword"]
opaque PQchangePassword : @& PGconnPtr -> @& String -> @& String -> IO PGresultPtr

-- Omitted PQsetAuthDataHook: type is not pointer-like

-- Omitted PQgetAuthDataHook: type is not pointer-like

inductive PGauthData where
  | PQAUTHDATA_PROMPT_OAUTH_DEVICE
  | PQAUTHDATA_OAUTH_BEARER_TOKEN
  | other (value : Int)
  deriving Repr, BEq

@[export ffi_to_PGauthData]
def ffi_to_PGauthData (value : Int) : PGauthData :=
  match value with
  | 0 => .PQAUTHDATA_PROMPT_OAUTH_DEVICE
  | 1 => .PQAUTHDATA_OAUTH_BEARER_TOKEN
  | other => .other other

@[export ffi_from_PGauthData]
def ffi_from_PGauthData (value : PGauthData) : Int :=
  match value with
  | .PQAUTHDATA_PROMPT_OAUTH_DEVICE => 0
  | .PQAUTHDATA_OAUTH_BEARER_TOKEN => 1
  | .other other => other

@[extern "lean_ffi_PQdefaultAuthDataHook"]
opaque PQdefaultAuthDataHook : @& PGauthData -> @& PGconnPtr -> @& VoidPtr -> IO Int

@[extern "lean_ffi_pg_char_to_encoding"]
opaque pg_char_to_encoding : @& CharPtr -> IO Int

@[extern "lean_ffi_pg_encoding_to_char"]
opaque pg_encoding_to_char : @& Int -> IO String

@[extern "lean_ffi_pg_valid_server_encoding_id"]
opaque pg_valid_server_encoding_id : @& Int -> IO Int

@[extern "lean_ffi_PQdefaultSSLKeyPassHook_OpenSSL"]
opaque PQdefaultSSLKeyPassHook_OpenSSL : @& CharPtr -> @& Int -> @& PGconnPtr -> IO Int

@[extern "lean_ffi_lean_ffi_char_ptr_to_string"]
opaque lean_ffi_char_ptr_to_string : @& CharPtr -> IO (Option String)

opaque _PQconninfoOptionPtr : Type

structure _PQconninfoOption where
  keyword : CharPtr
  envvar : CharPtr
  compiled : CharPtr
  val : CharPtr
  label : CharPtr
  dispchar : CharPtr
  dispsize : Int

@[export ffi_to__PQconninfoOption]
def ffi_to__PQconninfoOption (keyword : CharPtr) (envvar : CharPtr) (compiled : CharPtr) (val : CharPtr) (label : CharPtr) (dispchar : CharPtr) (dispsize : Int) : _PQconninfoOption :=
  { keyword := keyword, envvar := envvar, compiled := compiled, val := val, label := label, dispchar := dispchar, dispsize := dispsize }

@[export ffi_get_keyword__PQconninfoOption]
def ffi_get_keyword__PQconninfoOption (value : _PQconninfoOption) : CharPtr :=
  value.keyword

@[export ffi_get_envvar__PQconninfoOption]
def ffi_get_envvar__PQconninfoOption (value : _PQconninfoOption) : CharPtr :=
  value.envvar

@[export ffi_get_compiled__PQconninfoOption]
def ffi_get_compiled__PQconninfoOption (value : _PQconninfoOption) : CharPtr :=
  value.compiled

@[export ffi_get_val__PQconninfoOption]
def ffi_get_val__PQconninfoOption (value : _PQconninfoOption) : CharPtr :=
  value.val

@[export ffi_get_label__PQconninfoOption]
def ffi_get_label__PQconninfoOption (value : _PQconninfoOption) : CharPtr :=
  value.label

@[export ffi_get_dispchar__PQconninfoOption]
def ffi_get_dispchar__PQconninfoOption (value : _PQconninfoOption) : CharPtr :=
  value.dispchar

@[export ffi_get_dispsize__PQconninfoOption]
def ffi_get_dispsize__PQconninfoOption (value : _PQconninfoOption) : Int :=
  value.dispsize

@[extern "lean_ffi_PQconndefaults_"]
opaque PQconndefaults_ : IO (Array _PQconninfoOption × _PQconninfoOptionPtr)

@[extern "lean_ffi_PQconninfo_"]
opaque PQconninfo_ : @& PGconnPtr -> IO (Array _PQconninfoOption × _PQconninfoOptionPtr)

@[extern "lean_ffi_PQconninfoParse_"]
opaque PQconninfoParse_ : @& String -> IO (Array _PQconninfoOption × Option String × _PQconninfoOptionPtr)

structure PGparam where
  paramType : Nat
  paramValue : CharPtr
  paramLength : Int
  paramFormat : Int

@[export ffi_to_PGparam]
def ffi_to_PGparam (paramType : Nat) (paramValue : CharPtr) (paramLength : Int) (paramFormat : Int) : PGparam :=
  { paramType := paramType, paramValue := paramValue, paramLength := paramLength, paramFormat := paramFormat }

@[export ffi_get_paramType_PGparam]
def ffi_get_paramType_PGparam (value : PGparam) : Nat :=
  value.paramType

@[export ffi_get_paramValue_PGparam]
def ffi_get_paramValue_PGparam (value : PGparam) : CharPtr :=
  value.paramValue

@[export ffi_get_paramLength_PGparam]
def ffi_get_paramLength_PGparam (value : PGparam) : Int :=
  value.paramLength

@[export ffi_get_paramFormat_PGparam]
def ffi_get_paramFormat_PGparam (value : PGparam) : Int :=
  value.paramFormat

@[extern "lean_ffi_PQmakeTextParam_"]
opaque PQmakeTextParam_ : @& Nat -> @& String -> IO PGparam

@[extern "lean_ffi_PQmakeBinaryParam_"]
opaque PQmakeBinaryParam_ : @& Nat -> @& ByteArray -> IO PGparam

@[extern "lean_ffi_PQfreePGparam_"]
opaque PQfreePGparam_ : @& PGparam -> IO Unit

@[extern "lean_ffi_PQexecParams_"]
opaque PQexecParams_ : @& PGconnPtr -> @& String -> @& Array PGparam -> @& Int -> IO PGresultPtr

@[extern "lean_ffi_PQexecPrepared_"]
opaque PQexecPrepared_ : @& PGconnPtr -> @& String -> @& Array PGparam -> @& Int -> IO PGresultPtr

@[extern "lean_ffi_PQsendQueryParams_"]
opaque PQsendQueryParams_ : @& PGconnPtr -> @& String -> @& Array PGparam -> @& Int -> IO Int

@[extern "lean_ffi_PQsendQueryPrepared_"]
opaque PQsendQueryPrepared_ : @& PGconnPtr -> @& String -> @& Array PGparam -> @& Int -> IO Int

@[extern "lean_ffi_PQgetTextValue_"]
opaque PQgetTextValue_ : @& PGresultPtr -> @& Int -> @& Int -> IO (Option String)

@[extern "lean_ffi_PQgetBinaryValue_"]
opaque PQgetBinaryValue_ : @& PGresultPtr -> @& Int -> @& Int -> IO (Option ByteArray)