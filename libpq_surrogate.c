/// This file is a surrogate between the `libpq-fe.h` header and generated Lean 4 FFI bindings.
/// It adapts some functions that would not be possible to bind automatically otherwise.

#include <stdio.h>
#include <stdlib.h>
#include <libpq-fe.h>

static inline const char *leanCBCharPtrToString(const char *ptr) {
    return ptr;
}

#define LEAN_CB_PQ_CONNINFO_OPTIONS_LENGTH_OUT_PARAM() \
    if (length_out != NULL) {                          \
        size_t length = 0;                             \
        while (options[length].keyword != NULL) {      \
            length++;                                  \
        }                                              \
        *length_out = length;                          \
    }

static inline PQconninfoOption *PQconndefaults_(size_t* length_out, PQconninfoOption **freeingHandle) {
    PQconninfoOption *options = PQconndefaults();
    LEAN_CB_PQ_CONNINFO_OPTIONS_LENGTH_OUT_PARAM();
    return options;
}

static inline PQconninfoOption *PQconninfo_(PGconn *conn, size_t* length_out, PQconninfoOption **freeingHandle) {
    PQconninfoOption *options = PQconninfo(conn);
    LEAN_CB_PQ_CONNINFO_OPTIONS_LENGTH_OUT_PARAM();
    return options;
}

static inline PQconninfoOption *PQconninfoParse_(const char *conninfo, char **errmsg, size_t* length_out, PQconninfoOption **freeingHandle) {
    PQconninfoOption *options = PQconninfoParse(conninfo, errmsg);
    LEAN_CB_PQ_CONNINFO_OPTIONS_LENGTH_OUT_PARAM();
    return options;
}

typedef struct PGparam {
    Oid paramType;
    const char *paramValue;
    int paramLength;
    int paramFormat;
} PGparam;

static inline PGparam PQmakeTextParam_(const Oid paramType, const char *paramValue, const int paramLength) {
    PGparam param;
    param.paramType = paramType;
    param.paramValue = paramValue;
    param.paramLength = paramLength;
    param.paramFormat = 0;
    return param;
}

static inline PGparam PQmakeBinaryParam_(const Oid paramType, const char *paramValue, const int paramLength) {
    PGparam param;
    param.paramType = paramType;
    param.paramValue = paramValue;
    param.paramLength = paramLength;
    param.paramFormat = 1;
    return param;
}

static inline void PQfreePGparam_(PGparam param) {
    free((void*) param.paramValue);
}

#define LEAN_CB_SEPARATE_PG_PARAMS(params, paramsLength)                                     \
    Oid *paramTypes = (Oid *)malloc(paramsLength * sizeof(Oid));                     \
    const char **paramValues = (const char **)malloc(paramsLength * sizeof(char *)); \
    int *paramLengths = (int *)malloc(paramsLength * sizeof(int));                   \
    int *paramFormats = (int *)malloc(paramsLength * sizeof(int));                   \
    for (size_t i = 0; i < paramsLength; i++) {                                      \
        paramTypes[i] = params[i].paramType;                                         \
        paramValues[i] = params[i].paramValue;                                       \
        paramLengths[i] = params[i].paramLength;                                     \
        paramFormats[i] = params[i].paramFormat;                                     \
    }

#define LEAN_CB_FREE_PG_PARAMS() \
    free((void*) paramTypes);    \
    free((void*) paramValues);   \
    free((void*) paramLengths);  \
    free((void*) paramFormats);

static inline PGresult *PQexecParams_(PGconn *conn, const char *command, const PGparam *params, size_t paramsLength, int resultFormat) {
    if (paramsLength == 0 || params == NULL) {
        return PQexecParams(conn, command, 0, NULL, NULL, NULL, NULL, resultFormat);
    } else {
        LEAN_CB_SEPARATE_PG_PARAMS(params, paramsLength);
        PGresult *result = PQexecParams(conn, command, (int)paramsLength, paramTypes, paramValues, paramLengths, paramFormats, resultFormat);
        LEAN_CB_FREE_PG_PARAMS();
        return result;
    }
}

static inline PGresult *PQexecPrepared_(PGconn *conn, const char *stmtName, const PGparam *params, size_t paramsLength, int resultFormat) {
    if (paramsLength == 0 || params == NULL) {
        return PQexecPrepared(conn, stmtName, 0, NULL, NULL, NULL, resultFormat);
    } else {
        LEAN_CB_SEPARATE_PG_PARAMS(params, paramsLength);
        PGresult *result = PQexecPrepared(conn, stmtName, (int)paramsLength, paramValues, paramLengths, paramFormats, resultFormat);
        LEAN_CB_FREE_PG_PARAMS();
        return result;
    }
}

static inline int PQsendQueryParams_(PGconn *conn, const char *command, const PGparam *params, size_t paramsLength, int resultFormat) {
    if (paramsLength == 0 || params == NULL) {
        return PQsendQueryParams(conn, command, 0, NULL, NULL, NULL, NULL, resultFormat);
    } else {
        LEAN_CB_SEPARATE_PG_PARAMS(params, paramsLength);
        int result = PQsendQueryParams(conn, command, (int)paramsLength, paramTypes, paramValues, paramLengths, paramFormats, resultFormat);
        LEAN_CB_FREE_PG_PARAMS();
        return result;
    }
}

static inline int PQsendQueryPrepared_(PGconn *conn, const char *stmtName, const PGparam *params, size_t paramsLength, int resultFormat) {
    if (paramsLength == 0 || params == NULL) {
        return PQsendQueryPrepared(conn, stmtName, 0, NULL, NULL, NULL, resultFormat);
    } else {
        LEAN_CB_SEPARATE_PG_PARAMS(params, paramsLength);
        int result = PQsendQueryPrepared(conn, stmtName, (int)paramsLength, paramValues, paramLengths, paramFormats, resultFormat);
        LEAN_CB_FREE_PG_PARAMS();
        return result;
    }
}

static inline char *PQgetTextValue_(const PGresult *res, int tup_num, int field_num) {
    if (PQgetisnull(res, tup_num, field_num) || PQfformat(res, field_num) != 0) {
        return NULL;
    }
    return PQgetvalue(res, tup_num, field_num);
}

static inline char *PQgetBinaryValue_(const PGresult *res, int tup_num, int field_num, int *length) {
    if (PQgetisnull(res, tup_num, field_num) || PQfformat(res, field_num) != 1) {
        return NULL;
    }
    *length = PQgetlength(res, tup_num, field_num);
    return PQgetvalue(res, tup_num, field_num);
}

static inline int PQisResultNull(const PGresult *res) {
    return res == NULL;
}
