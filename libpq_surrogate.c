/// This file is a surrogate between the `libpq-fe.h` header and generated Lean 4 FFI bindings.
/// It adapts some functions that would not be possible to bind automatically otherwise.

#include <stdio.h>
#include <libpq-fe.h>

#define WRITE_PQ_CONNINFO_OPTIONS_LENGTH_OUT_PARAM() \
    if (length_out != NULL) {                        \
        size_t length = 0;                           \
        while (options[length].keyword != NULL) {    \
            length++;                                \
        }                                            \
        *length_out = length;                        \
    }

/// Necessary to decode the `char*` fields of `PQconninfoOption`.
static inline const char *lean_ffi_char_ptr_to_string(const char *ptr) {
    return ptr;
}

// The original functions PQconndefaults, PQconninfo and PQconninfoParse return an array
// that is terminated by an element with `.keyword == NULL`,
// which cannot be handled by automatic binding generation. These replacement functions
// return the length through an out parameter.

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