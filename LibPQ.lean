namespace LibPQ

opaque pg_connPtr : Type

@[extern "lean_ffi_PQconnectStart"]
opaque PQconnectStart : @& String -> IO pg_connPtr

@[extern "lean_ffi_PQconnectStartParams"]
opaque PQconnectStartParams : @& Array String -> @& Array String -> @& Int -> IO pg_connPtr

inductive PostgresPollingStatusType where
  | PGRES_POLLING_FAILED
  | PGRES_POLLING_READING
  | PGRES_POLLING_WRITING
  | PGRES_POLLING_OK
  | PGRES_POLLING_ACTIVE
  | other (value : Int)
  deriving Repr, BEq

@[extern "lean_ffi_PQconnectPoll"]
opaque PQconnectPoll : @& pg_connPtr -> IO PostgresPollingStatusType

@[extern "lean_ffi_PQconnectdb"]
opaque PQconnectdb : @& String -> IO pg_connPtr

@[extern "lean_ffi_PQconnectdbParams"]
opaque PQconnectdbParams : @& Array String -> @& Array String -> @& Int -> IO pg_connPtr

@[extern "lean_ffi_PQsetdbLogin"]
opaque PQsetdbLogin : @& String -> @& String -> @& String -> @& String -> @& String -> @& String -> IO pg_connPtr

@[extern "lean_ffi_PQfinish"]
opaque PQfinish : @& pg_connPtr -> IO Unit

opaque _PQconninfoOptionPtr : Type

@[extern "lean_ffi_PQconninfoFree"]
opaque PQconninfoFree : @& _PQconninfoOptionPtr -> IO Unit

@[extern "lean_ffi_PQresetStart"]
opaque PQresetStart : @& pg_connPtr -> IO Int

@[extern "lean_ffi_PQresetPoll"]
opaque PQresetPoll : @& pg_connPtr -> IO PostgresPollingStatusType

@[extern "lean_ffi_PQreset"]
opaque PQreset : @& pg_connPtr -> IO Unit

opaque pg_cancel_connPtr : Type

@[extern "lean_ffi_PQcancelCreate"]
opaque PQcancelCreate : @& pg_connPtr -> IO pg_cancel_connPtr

@[extern "lean_ffi_PQcancelStart"]
opaque PQcancelStart : @& pg_cancel_connPtr -> IO Int

@[extern "lean_ffi_PQcancelBlocking"]
opaque PQcancelBlocking : @& pg_cancel_connPtr -> IO Int

@[extern "lean_ffi_PQcancelPoll"]
opaque PQcancelPoll : @& pg_cancel_connPtr -> IO PostgresPollingStatusType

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

@[extern "lean_ffi_PQcancelStatus"]
opaque PQcancelStatus : @& pg_cancel_connPtr -> IO ConnStatusType

@[extern "lean_ffi_PQcancelSocket"]
opaque PQcancelSocket : @& pg_cancel_connPtr -> IO Int

@[extern "lean_ffi_PQcancelErrorMessage"]
opaque PQcancelErrorMessage : @& pg_cancel_connPtr -> IO String

@[extern "lean_ffi_PQcancelReset"]
opaque PQcancelReset : @& pg_cancel_connPtr -> IO Unit

@[extern "lean_ffi_PQcancelFinish"]
opaque PQcancelFinish : @& pg_cancel_connPtr -> IO Unit

opaque pg_cancelPtr : Type

@[extern "lean_ffi_PQgetCancel"]
opaque PQgetCancel : @& pg_connPtr -> IO pg_cancelPtr

@[extern "lean_ffi_PQfreeCancel"]
opaque PQfreeCancel : @& pg_cancelPtr -> IO Unit

@[extern "lean_ffi_PQcancel"]
opaque PQcancel : @& pg_cancelPtr -> IO (Int × String)

@[extern "lean_ffi_PQrequestCancel"]
opaque PQrequestCancel : @& pg_connPtr -> IO Int

@[extern "lean_ffi_PQdb"]
opaque PQdb : @& pg_connPtr -> IO String

@[extern "lean_ffi_PQuser"]
opaque PQuser : @& pg_connPtr -> IO String

@[extern "lean_ffi_PQpass"]
opaque PQpass : @& pg_connPtr -> IO String

@[extern "lean_ffi_PQhost"]
opaque PQhost : @& pg_connPtr -> IO String

@[extern "lean_ffi_PQhostaddr"]
opaque PQhostaddr : @& pg_connPtr -> IO String

@[extern "lean_ffi_PQport"]
opaque PQport : @& pg_connPtr -> IO String

@[extern "lean_ffi_PQtty"]
opaque PQtty : @& pg_connPtr -> IO String

@[extern "lean_ffi_PQoptions"]
opaque PQoptions : @& pg_connPtr -> IO String

@[extern "lean_ffi_PQstatus"]
opaque PQstatus : @& pg_connPtr -> IO ConnStatusType

inductive PGTransactionStatusType where
  | PQTRANS_IDLE
  | PQTRANS_ACTIVE
  | PQTRANS_INTRANS
  | PQTRANS_INERROR
  | PQTRANS_UNKNOWN
  | other (value : Int)
  deriving Repr, BEq

@[extern "lean_ffi_PQtransactionStatus"]
opaque PQtransactionStatus : @& pg_connPtr -> IO PGTransactionStatusType

@[extern "lean_ffi_PQparameterStatus"]
opaque PQparameterStatus : @& pg_connPtr -> @& String -> IO (Option String)

@[extern "lean_ffi_PQprotocolVersion"]
opaque PQprotocolVersion : @& pg_connPtr -> IO Int

@[extern "lean_ffi_PQfullProtocolVersion"]
opaque PQfullProtocolVersion : @& pg_connPtr -> IO Int

@[extern "lean_ffi_PQserverVersion"]
opaque PQserverVersion : @& pg_connPtr -> IO Int

@[extern "lean_ffi_PQerrorMessage"]
opaque PQerrorMessage : @& pg_connPtr -> IO String

@[extern "lean_ffi_PQsocket"]
opaque PQsocket : @& pg_connPtr -> IO Int

@[extern "lean_ffi_PQbackendPID"]
opaque PQbackendPID : @& pg_connPtr -> IO Int

inductive PGpipelineStatus where
  | PQ_PIPELINE_OFF
  | PQ_PIPELINE_ON
  | PQ_PIPELINE_ABORTED
  | other (value : Int)
  deriving Repr, BEq

@[extern "lean_ffi_PQpipelineStatus"]
opaque PQpipelineStatus : @& pg_connPtr -> IO PGpipelineStatus

@[extern "lean_ffi_PQconnectionNeedsPassword"]
opaque PQconnectionNeedsPassword : @& pg_connPtr -> IO Int

@[extern "lean_ffi_PQconnectionUsedPassword"]
opaque PQconnectionUsedPassword : @& pg_connPtr -> IO Int

@[extern "lean_ffi_PQconnectionUsedGSSAPI"]
opaque PQconnectionUsedGSSAPI : @& pg_connPtr -> IO Int

@[extern "lean_ffi_PQclientEncoding"]
opaque PQclientEncoding : @& pg_connPtr -> IO Int

@[extern "lean_ffi_PQsetClientEncoding"]
opaque PQsetClientEncoding : @& pg_connPtr -> @& String -> IO Int

@[extern "lean_ffi_PQsslInUse"]
opaque PQsslInUse : @& pg_connPtr -> IO Int

@[extern "lean_ffi_PQsslAttribute"]
opaque PQsslAttribute : @& pg_connPtr -> @& String -> IO (Option String)

@[extern "lean_ffi_PQsslAttributeNames"]
opaque PQsslAttributeNames : @& pg_connPtr -> IO (Array String)

@[extern "lean_ffi_PQinitSSL"]
opaque PQinitSSL : @& Int -> IO Unit

@[extern "lean_ffi_PQinitOpenSSL"]
opaque PQinitOpenSSL : @& Int -> @& Int -> IO Unit

@[extern "lean_ffi_PQgssEncInUse"]
opaque PQgssEncInUse : @& pg_connPtr -> IO Int

opaque VoidPtr : Type

@[extern "lean_ffi_PQgetgssctx"]
opaque PQgetgssctx : @& pg_connPtr -> IO VoidPtr

inductive PGVerbosity where
  | PQERRORS_TERSE
  | PQERRORS_DEFAULT
  | PQERRORS_VERBOSE
  | PQERRORS_SQLSTATE
  | other (value : Int)
  deriving Repr, BEq

@[extern "lean_ffi_PQsetErrorVerbosity"]
opaque PQsetErrorVerbosity : @& pg_connPtr -> @& PGVerbosity -> IO PGVerbosity

inductive PGContextVisibility where
  | PQSHOW_CONTEXT_NEVER
  | PQSHOW_CONTEXT_ERRORS
  | PQSHOW_CONTEXT_ALWAYS
  | other (value : Int)
  deriving Repr, BEq

@[extern "lean_ffi_PQsetErrorContextVisibility"]
opaque PQsetErrorContextVisibility : @& pg_connPtr -> @& PGContextVisibility -> IO PGContextVisibility

-- Omitted PQsetNoticeReceiver: type is not pointer-like

-- Omitted PQsetNoticeProcessor: type is not pointer-like

-- Omitted PQregisterThreadLock: type is not pointer-like

@[extern "lean_ffi_PQuntrace"]
opaque PQuntrace : @& pg_connPtr -> IO Unit

@[extern "lean_ffi_PQsetTraceFlags"]
opaque PQsetTraceFlags : @& pg_connPtr -> @& Int -> IO Unit

opaque pg_resultPtr : Type

@[extern "lean_ffi_PQexec"]
opaque PQexec : @& pg_connPtr -> @& String -> IO pg_resultPtr

@[extern "lean_ffi_PQprepare"]
opaque PQprepare : @& pg_connPtr -> @& String -> @& String -> @& Array Nat -> IO pg_resultPtr

@[extern "lean_ffi_PQsendQuery"]
opaque PQsendQuery : @& pg_connPtr -> @& String -> IO Int

@[extern "lean_ffi_PQsendPrepare"]
opaque PQsendPrepare : @& pg_connPtr -> @& String -> @& String -> @& Array Nat -> IO Int

@[extern "lean_ffi_PQsetSingleRowMode"]
opaque PQsetSingleRowMode : @& pg_connPtr -> IO Int

@[extern "lean_ffi_PQsetChunkedRowsMode"]
opaque PQsetChunkedRowsMode : @& pg_connPtr -> @& Int -> IO Int

@[extern "lean_ffi_PQgetResult"]
opaque PQgetResult : @& pg_connPtr -> IO pg_resultPtr

@[extern "lean_ffi_PQisBusy"]
opaque PQisBusy : @& pg_connPtr -> IO Int

@[extern "lean_ffi_PQconsumeInput"]
opaque PQconsumeInput : @& pg_connPtr -> IO Int

@[extern "lean_ffi_PQenterPipelineMode"]
opaque PQenterPipelineMode : @& pg_connPtr -> IO Int

@[extern "lean_ffi_PQexitPipelineMode"]
opaque PQexitPipelineMode : @& pg_connPtr -> IO Int

@[extern "lean_ffi_PQpipelineSync"]
opaque PQpipelineSync : @& pg_connPtr -> IO Int

@[extern "lean_ffi_PQsendFlushRequest"]
opaque PQsendFlushRequest : @& pg_connPtr -> IO Int

@[extern "lean_ffi_PQsendPipelineSync"]
opaque PQsendPipelineSync : @& pg_connPtr -> IO Int

opaque CharPtr : Type

opaque pgNotifyPtr : Type

structure pgNotify where
  relname : CharPtr
  be_pid : Int
  extra : CharPtr
  next : pgNotifyPtr

@[extern "lean_ffi_PQnotifies"]
opaque PQnotifies : @& pg_connPtr -> IO (Option pgNotify)

@[extern "lean_ffi_PQputCopyData"]
opaque PQputCopyData : @& pg_connPtr -> @& String -> IO Int

@[extern "lean_ffi_PQputCopyEnd"]
opaque PQputCopyEnd : @& pg_connPtr -> @& Option String -> IO Int

@[extern "lean_ffi_PQgetCopyData"]
opaque PQgetCopyData : @& pg_connPtr -> @& Int -> IO (Int × Option String)

@[extern "lean_ffi_PQsetnonblocking"]
opaque PQsetnonblocking : @& pg_connPtr -> @& Int -> IO Int

@[extern "lean_ffi_PQisnonblocking"]
opaque PQisnonblocking : @& pg_connPtr -> IO Int

@[extern "lean_ffi_PQisthreadsafe"]
opaque PQisthreadsafe : IO Int

inductive PGPing where
  | PQPING_OK
  | PQPING_REJECT
  | PQPING_NO_RESPONSE
  | PQPING_NO_ATTEMPT
  | other (value : Int)
  deriving Repr, BEq

@[extern "lean_ffi_PQping"]
opaque PQping : @& String -> IO PGPing

@[extern "lean_ffi_PQpingParams"]
opaque PQpingParams : @& Array String -> @& Array String -> @& Int -> IO PGPing

@[extern "lean_ffi_PQflush"]
opaque PQflush : @& pg_connPtr -> IO Int

opaque IntPtr : Type

opaque PQArgBlockPtr : Type

@[extern "lean_ffi_PQfn"]
opaque PQfn : @& pg_connPtr -> @& Int -> @& IntPtr -> @& IntPtr -> @& Int -> @& PQArgBlockPtr -> @& Int -> IO pg_resultPtr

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

@[extern "lean_ffi_PQresultStatus"]
opaque PQresultStatus : @& pg_resultPtr -> IO ExecStatusType

@[extern "lean_ffi_PQresStatus"]
opaque PQresStatus : @& ExecStatusType -> IO String

@[extern "lean_ffi_PQresultErrorMessage"]
opaque PQresultErrorMessage : @& pg_resultPtr -> IO String

@[extern "lean_ffi_PQresultVerboseErrorMessage"]
opaque PQresultVerboseErrorMessage : @& pg_resultPtr -> @& PGVerbosity -> @& PGContextVisibility -> IO String

@[extern "lean_ffi_PQresultErrorField"]
opaque PQresultErrorField : @& pg_resultPtr -> @& Int -> IO String

@[extern "lean_ffi_PQntuples"]
opaque PQntuples : @& pg_resultPtr -> IO Int

@[extern "lean_ffi_PQnfields"]
opaque PQnfields : @& pg_resultPtr -> IO Int

@[extern "lean_ffi_PQbinaryTuples"]
opaque PQbinaryTuples : @& pg_resultPtr -> IO Int

@[extern "lean_ffi_PQfname"]
opaque PQfname : @& pg_resultPtr -> @& Int -> IO String

@[extern "lean_ffi_PQfnumber"]
opaque PQfnumber : @& pg_resultPtr -> @& String -> IO Int

@[extern "lean_ffi_PQftable"]
opaque PQftable : @& pg_resultPtr -> @& Int -> IO Nat

@[extern "lean_ffi_PQftablecol"]
opaque PQftablecol : @& pg_resultPtr -> @& Int -> IO Int

@[extern "lean_ffi_PQfformat"]
opaque PQfformat : @& pg_resultPtr -> @& Int -> IO Int

@[extern "lean_ffi_PQftype"]
opaque PQftype : @& pg_resultPtr -> @& Int -> IO Nat

@[extern "lean_ffi_PQfsize"]
opaque PQfsize : @& pg_resultPtr -> @& Int -> IO Int

@[extern "lean_ffi_PQfmod"]
opaque PQfmod : @& pg_resultPtr -> @& Int -> IO Int

@[extern "lean_ffi_PQcmdStatus"]
opaque PQcmdStatus : @& pg_resultPtr -> IO String

@[extern "lean_ffi_PQoidValue"]
opaque PQoidValue : @& pg_resultPtr -> IO Nat

@[extern "lean_ffi_PQcmdTuples"]
opaque PQcmdTuples : @& pg_resultPtr -> IO String

@[extern "lean_ffi_PQgetlength"]
opaque PQgetlength : @& pg_resultPtr -> @& Int -> @& Int -> IO Int

@[extern "lean_ffi_PQgetisnull"]
opaque PQgetisnull : @& pg_resultPtr -> @& Int -> @& Int -> IO Int

@[extern "lean_ffi_PQnparams"]
opaque PQnparams : @& pg_resultPtr -> IO Int

@[extern "lean_ffi_PQparamtype"]
opaque PQparamtype : @& pg_resultPtr -> @& Int -> IO Nat

@[extern "lean_ffi_PQdescribePrepared"]
opaque PQdescribePrepared : @& pg_connPtr -> @& String -> IO pg_resultPtr

@[extern "lean_ffi_PQdescribePortal"]
opaque PQdescribePortal : @& pg_connPtr -> @& String -> IO pg_resultPtr

@[extern "lean_ffi_PQsendDescribePrepared"]
opaque PQsendDescribePrepared : @& pg_connPtr -> @& String -> IO Int

@[extern "lean_ffi_PQsendDescribePortal"]
opaque PQsendDescribePortal : @& pg_connPtr -> @& String -> IO Int

@[extern "lean_ffi_PQclosePrepared"]
opaque PQclosePrepared : @& pg_connPtr -> @& String -> IO pg_resultPtr

@[extern "lean_ffi_PQclosePortal"]
opaque PQclosePortal : @& pg_connPtr -> @& String -> IO pg_resultPtr

@[extern "lean_ffi_PQsendClosePrepared"]
opaque PQsendClosePrepared : @& pg_connPtr -> @& String -> IO Int

@[extern "lean_ffi_PQsendClosePortal"]
opaque PQsendClosePortal : @& pg_connPtr -> @& String -> IO Int

@[extern "lean_ffi_PQclear"]
opaque PQclear : @& pg_resultPtr -> IO Unit

@[extern "lean_ffi_PQfreemem"]
opaque PQfreemem : @& VoidPtr -> IO Unit

@[extern "lean_ffi_PQmakeEmptyPGresult"]
opaque PQmakeEmptyPGresult : @& pg_connPtr -> @& ExecStatusType -> IO pg_resultPtr

@[extern "lean_ffi_PQcopyResult"]
opaque PQcopyResult : @& pg_resultPtr -> @& Int -> IO pg_resultPtr

opaque pgresAttDescPtr : Type

@[extern "lean_ffi_PQsetResultAttrs"]
opaque PQsetResultAttrs : @& pg_resultPtr -> @& Int -> @& pgresAttDescPtr -> IO Int

@[extern "lean_ffi_PQresultAlloc"]
opaque PQresultAlloc : @& pg_resultPtr -> @& Nat -> IO VoidPtr

@[extern "lean_ffi_PQresultMemorySize"]
opaque PQresultMemorySize : @& pg_resultPtr -> IO Nat

@[extern "lean_ffi_PQsetvalue"]
opaque PQsetvalue : @& pg_resultPtr -> @& Int -> @& Int -> @& CharPtr -> @& Int -> IO Int

@[extern "lean_ffi_PQescapeLiteral"]
opaque PQescapeLiteral : @& pg_connPtr -> @& String -> IO String

@[extern "lean_ffi_PQescapeIdentifier"]
opaque PQescapeIdentifier : @& pg_connPtr -> @& String -> IO String

opaque __sFILEPtr : Type

@[extern "lean_ffi_PQdisplayTuples"]
opaque PQdisplayTuples : @& pg_resultPtr -> @& __sFILEPtr -> @& Int -> @& CharPtr -> @& Int -> @& Int -> IO Unit

@[extern "lean_ffi_PQprintTuples"]
opaque PQprintTuples : @& pg_resultPtr -> @& __sFILEPtr -> @& Int -> @& Int -> @& Int -> IO Unit

@[extern "lean_ffi_lo_open"]
opaque lo_open : @& pg_connPtr -> @& Nat -> @& Int -> IO Int

@[extern "lean_ffi_lo_close"]
opaque lo_close : @& pg_connPtr -> @& Int -> IO Int

@[extern "lean_ffi_lo_read"]
opaque lo_read : @& pg_connPtr -> @& Int -> @& CharPtr -> @& Nat -> IO Int

@[extern "lean_ffi_lo_write"]
opaque lo_write : @& pg_connPtr -> @& Int -> @& CharPtr -> @& Nat -> IO Int

@[extern "lean_ffi_lo_lseek"]
opaque lo_lseek : @& pg_connPtr -> @& Int -> @& Int -> @& Int -> IO Int

@[extern "lean_ffi_lo_lseek64"]
opaque lo_lseek64 : @& pg_connPtr -> @& Int -> @& Int -> @& Int -> IO Int

@[extern "lean_ffi_lo_creat"]
opaque lo_creat : @& pg_connPtr -> @& Int -> IO Nat

@[extern "lean_ffi_lo_create"]
opaque lo_create : @& pg_connPtr -> @& Nat -> IO Nat

@[extern "lean_ffi_lo_tell"]
opaque lo_tell : @& pg_connPtr -> @& Int -> IO Int

@[extern "lean_ffi_lo_tell64"]
opaque lo_tell64 : @& pg_connPtr -> @& Int -> IO Int

@[extern "lean_ffi_lo_truncate"]
opaque lo_truncate : @& pg_connPtr -> @& Int -> @& Nat -> IO Int

@[extern "lean_ffi_lo_truncate64"]
opaque lo_truncate64 : @& pg_connPtr -> @& Int -> @& Int -> IO Int

@[extern "lean_ffi_lo_unlink"]
opaque lo_unlink : @& pg_connPtr -> @& Nat -> IO Int

@[extern "lean_ffi_lo_import"]
opaque lo_import : @& pg_connPtr -> @& CharPtr -> IO Nat

@[extern "lean_ffi_lo_import_with_oid"]
opaque lo_import_with_oid : @& pg_connPtr -> @& CharPtr -> @& Nat -> IO Nat

@[extern "lean_ffi_lo_export"]
opaque lo_export : @& pg_connPtr -> @& Nat -> @& CharPtr -> IO Int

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
opaque PQencryptPasswordConn : @& pg_connPtr -> @& String -> @& String -> @& String -> IO String

@[extern "lean_ffi_PQchangePassword"]
opaque PQchangePassword : @& pg_connPtr -> @& String -> @& String -> IO pg_resultPtr

-- Omitted PQsetAuthDataHook: type is not pointer-like

-- Omitted PQgetAuthDataHook: type is not pointer-like

inductive PGauthData where
  | PQAUTHDATA_PROMPT_OAUTH_DEVICE
  | PQAUTHDATA_OAUTH_BEARER_TOKEN
  | other (value : Int)
  deriving Repr, BEq

@[extern "lean_ffi_PQdefaultAuthDataHook"]
opaque PQdefaultAuthDataHook : @& PGauthData -> @& pg_connPtr -> @& VoidPtr -> IO Int

@[extern "lean_ffi_pg_char_to_encoding"]
opaque pg_char_to_encoding : @& CharPtr -> IO Int

@[extern "lean_ffi_pg_encoding_to_char"]
opaque pg_encoding_to_char : @& Int -> IO String

@[extern "lean_ffi_pg_valid_server_encoding_id"]
opaque pg_valid_server_encoding_id : @& Int -> IO Int

@[extern "lean_ffi_PQdefaultSSLKeyPassHook_OpenSSL"]
opaque PQdefaultSSLKeyPassHook_OpenSSL : @& CharPtr -> @& Int -> @& pg_connPtr -> IO Int

@[extern "lean_ffi_leanCBCharPtrToString"]
opaque leanCBCharPtrToString : @& CharPtr -> IO (Option String)

structure _PQconninfoOption where
  keyword : CharPtr
  envvar : CharPtr
  compiled : CharPtr
  val : CharPtr
  label : CharPtr
  dispchar : CharPtr
  dispsize : Int

@[extern "lean_ffi_PQconndefaults_"]
opaque PQconndefaults_ : IO (Array _PQconninfoOption × _PQconninfoOptionPtr)

@[extern "lean_ffi_PQconninfo_"]
opaque PQconninfo_ : @& pg_connPtr -> IO (Array _PQconninfoOption × _PQconninfoOptionPtr)

@[extern "lean_ffi_PQconninfoParse_"]
opaque PQconninfoParse_ : @& String -> IO (Array _PQconninfoOption × Option String × _PQconninfoOptionPtr)

structure PGparam where
  paramType : Nat
  paramValue : CharPtr
  paramLength : Int
  paramFormat : Int

@[extern "lean_ffi_PQmakeTextParam_"]
opaque PQmakeTextParam_ : @& Nat -> @& String -> IO PGparam

@[extern "lean_ffi_PQmakeBinaryParam_"]
opaque PQmakeBinaryParam_ : @& Nat -> @& ByteArray -> IO PGparam

@[extern "lean_ffi_PQfreePGparam_"]
opaque PQfreePGparam_ : @& PGparam -> IO Unit

@[extern "lean_ffi_PQexecParams_"]
opaque PQexecParams_ : @& pg_connPtr -> @& String -> @& Array PGparam -> @& Int -> IO pg_resultPtr

@[extern "lean_ffi_PQexecPrepared_"]
opaque PQexecPrepared_ : @& pg_connPtr -> @& String -> @& Array PGparam -> @& Int -> IO pg_resultPtr

@[extern "lean_ffi_PQsendQueryParams_"]
opaque PQsendQueryParams_ : @& pg_connPtr -> @& String -> @& Array PGparam -> @& Int -> IO Int

@[extern "lean_ffi_PQsendQueryPrepared_"]
opaque PQsendQueryPrepared_ : @& pg_connPtr -> @& String -> @& Array PGparam -> @& Int -> IO Int

@[extern "lean_ffi_PQgetTextValue_"]
opaque PQgetTextValue_ : @& pg_resultPtr -> @& Int -> @& Int -> IO (Option String)

@[extern "lean_ffi_PQgetBinaryValue_"]
opaque PQgetBinaryValue_ : @& pg_resultPtr -> @& Int -> @& Int -> IO (Option ByteArray)

@[extern "lean_ffi_PQisResultNull"]
opaque PQisResultNull : @& pg_resultPtr -> IO Int