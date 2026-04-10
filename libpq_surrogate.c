/// This file is a surrogate between the `libpq-fe.h` header and generated Lean 4 FFI bindings.
/// It adapts some functions that would not be possible to bind automatically otherwise.

#include <stdio.h>
#include <libpq-fe.h>

/// Necessary to decode the `char*` fields of `PQconninfoOption`.
static inline const char *lean_ffi_char_ptr_to_string(const char *ptr) {
    return ptr;
}

#define WRITE_PQ_CONNINFO_OPTIONS_LENGTH_OUT_PARAM() \
    if (length_out != NULL) {                        \
        size_t length = 0;                           \
        while (options[length].keyword != NULL) {    \
            length++;                                \
        }                                            \
        *length_out = length;                        \
    }

static inline PQconninfoOption *PQconndefaults_(size_t* length_out) {
    PQconninfoOption *options = PQconndefaults();
    WRITE_PQ_CONNINFO_OPTIONS_LENGTH_OUT_PARAM();
    return options;
}

static inline PQconninfoOption *PQconninfo_(PGconn *conn, size_t* length_out) {
    PQconninfoOption *options = PQconninfo(conn);
    WRITE_PQ_CONNINFO_OPTIONS_LENGTH_OUT_PARAM();
    return options;
}

static inline PQconninfoOption *PQconninfoParse_(const char *conninfo, char **errmsg, size_t* length_out) {
    PQconninfoOption *options = PQconninfoParse(conninfo, errmsg);
    WRITE_PQ_CONNINFO_OPTIONS_LENGTH_OUT_PARAM();
    return options;
}

typedef struct {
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



static inline PGresult *PQexecParams_(PGconn *conn, const char *command, const PGparam *params, size_t paramsLength, int resultFormat) {
    if (paramsLength == 0 || params == NULL) {
        return PQexecParams(conn, command, 0, NULL, NULL, NULL, NULL, resultFormat);
    } else {
        Oid *paramTypes = (Oid *)malloc(paramsLength * sizeof(Oid));
        const char **paramValues = (const char **)malloc(paramsLength * sizeof(char *));
        int *paramLengths = (int *)malloc(paramsLength * sizeof(int));
        int *paramFormats = (int *)malloc(paramsLength * sizeof(int));

        for (size_t i = 0; i < paramsLength; i++) {
            paramTypes[i] = params[i].paramType;
            paramValues[i] = params[i].paramValue;
            paramLengths[i] = params[i].paramLength;
            paramFormats[i] = params[i].paramFormat;
        }

        PGresult *result = PQexecParams(conn, command, (int)paramsLength, paramTypes, paramValues, paramLengths, paramFormats, resultFormat);

        free(paramTypes);
        free(paramValues);
        free(paramLengths);
        free(paramFormats);

        return result;
    }
}