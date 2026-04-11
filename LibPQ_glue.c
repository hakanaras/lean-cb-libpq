#include <lean/lean.h>
#include <stdlib.h>
#include <string.h>
#include "./libpq_surrogate.c"

#include <stdint.h>

static inline void lean_ffi_panic_if_null(void * ptr) {
    if (ptr == NULL) {
        lean_internal_panic_out_of_memory();
    }
}

// -- Array and String Helpers --

static inline void lean_ffi_check_allocation_size(size_t element_size, size_t count) {
    if (element_size != 0 && count > SIZE_MAX / element_size) {
        lean_internal_panic_out_of_memory();
    }
}

static inline void * lean_ffi_malloc_array(size_t element_size, size_t count) {
    lean_ffi_check_allocation_size(element_size, count);
    void * ptr = malloc(element_size * count);
    lean_ffi_panic_if_null(ptr);
    return ptr;
}

static inline void * lean_ffi_malloc_array_or_null(size_t element_size, size_t count) {
    if (count == 0) {
        return NULL;
    }
    return lean_ffi_malloc_array(element_size, count);
}

static inline void * lean_ffi_calloc_array(size_t count, size_t element_size) {
    lean_ffi_check_allocation_size(element_size, count);
    void * ptr = calloc(count, element_size);
    lean_ffi_panic_if_null(ptr);
    return ptr;
}

static inline char * lean_ffi_copy_lean_string(lean_obj_arg value, size_t * len_out) {
    size_t bytes = lean_string_size(value) - 1;
    char * buffer = (char *)lean_ffi_malloc_array(sizeof(char), bytes + 1);
    memcpy(buffer, lean_string_cstr(value), bytes + 1);
    if (len_out != NULL) {
        *len_out = bytes;
    }
    return buffer;
}

static inline lean_obj_res lean_ffi_mk_array_with_capacity(size_t capacity) {
    return lean_mk_empty_array_with_capacity(lean_box(capacity));
}

#define LEAN_FFI_MALLOC_ARRAY(type, count) ((type *)lean_ffi_malloc_array(sizeof(type), (count)))
#define LEAN_FFI_MALLOC_ARRAY_OR_NULL(type, count) ((type *)lean_ffi_malloc_array_or_null(sizeof(type), (count)))
#define LEAN_FFI_CALLOC_ARRAY(type, count) ((type *)lean_ffi_calloc_array((count), sizeof(type)))

// -- Tuple Helpers --

static inline lean_obj_res lean_ffi_tuple_prepend(lean_obj_res acc, lean_obj_res value) {
    if (acc == lean_box(0)) {
        return value;
    } else {
        lean_obj_res new_tuple = lean_alloc_ctor(0, 2, 0);
        lean_ctor_set(new_tuple, 0, value);
        lean_ctor_set(new_tuple, 1, acc);
        return new_tuple;
    }
}

// -- Option Helpers --

static inline lean_obj_res lean_ffi_option_none() {
    return lean_alloc_ctor(0, 0, 0);
}

static inline bool lean_ffi_option_is_none(b_lean_obj_arg option) {
    return lean_obj_tag(option) == 0;
}

static inline lean_obj_res lean_ffi_option_some(lean_obj_res value) {
    lean_obj_res some = lean_alloc_ctor(1, 1, 0);
    lean_ctor_set(some, 0, value);
    return some;
}

static inline bool lean_ffi_option_is_some(b_lean_obj_arg option) {
    return lean_obj_tag(option) == 1;
}

static inline b_lean_obj_res lean_ffi_option_get(b_lean_obj_arg option) {
    if (lean_ffi_option_is_none(option)) {
        lean_internal_panic("attempted to get value from none option");
    }
    return lean_ctor_get(option, 0);
}

// -- Byte Array Helpers --

static inline lean_obj_res lean_ffi_mk_byte_array(const uint8_t *data, size_t size) {
    lean_obj_res byte_array = lean_mk_empty_byte_array(lean_box(size));
    for (size_t i = 0; i < size; i++) {
        byte_array = lean_byte_array_push(byte_array, data[i]);
    }
    return byte_array;
}

static inline uint8_t *lean_ffi_byte_array_to_c(b_lean_obj_arg byte_array, size_t *size_out) {
    *size_out = lean_unbox(lean_byte_array_size(byte_array));
    uint8_t *data = LEAN_FFI_MALLOC_ARRAY_OR_NULL(uint8_t, *size_out);
    for (size_t i = 0; i < *size_out; i++) {
        data[i] = lean_byte_array_uget(byte_array, i);
    }
    return data;
}

lean_obj_res lean_ffi_PQconnectStart(b_lean_obj_arg lean_0_conninfo, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_0_conninfo, &ffi_string_bytes_0);
    struct pg_conn* c_result = PQconnectStart(ffi_string_cstr_1);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

lean_obj_res lean_ffi_PQconnectStartParams(b_lean_obj_arg lean_0_keywords, b_lean_obj_arg lean_1_values, b_lean_obj_arg lean_2_expand_dbname, lean_obj_arg world) {
    (void)world;
    size_t ffi_array_len_0 = 0;
    const char* * ffi_array_data_1 = NULL;
    ffi_array_len_0 = lean_array_size(lean_0_keywords);
    ffi_array_data_1 = LEAN_FFI_MALLOC_ARRAY(const char*, ffi_array_len_0 + 1);
    for (size_t ffi_i_2 = 0; ffi_i_2 < ffi_array_len_0; ++ffi_i_2) {
        lean_object * ffi_elem = lean_array_get_core(lean_0_keywords, ffi_i_2);
        char * ffi_elem_cstr_3 = lean_ffi_copy_lean_string(ffi_elem, NULL);
        ffi_array_data_1[ffi_i_2] = ffi_elem_cstr_3;
    }
    ffi_array_data_1[ffi_array_len_0] = NULL;
    size_t ffi_array_len_4 = 0;
    const char* * ffi_array_data_5 = NULL;
    ffi_array_len_4 = lean_array_size(lean_1_values);
    ffi_array_data_5 = LEAN_FFI_MALLOC_ARRAY(const char*, ffi_array_len_4 + 1);
    for (size_t ffi_i_6 = 0; ffi_i_6 < ffi_array_len_4; ++ffi_i_6) {
        lean_object * ffi_elem = lean_array_get_core(lean_1_values, ffi_i_6);
        char * ffi_elem_cstr_7 = lean_ffi_copy_lean_string(ffi_elem, NULL);
        ffi_array_data_5[ffi_i_6] = ffi_elem_cstr_7;
    }
    ffi_array_data_5[ffi_array_len_4] = NULL;
    struct pg_conn* c_result = PQconnectStartParams(ffi_array_data_1, ffi_array_data_5, (int)lean_int64_of_int(lean_2_expand_dbname));
    for (size_t ffi_i_6 = 0; ffi_i_6 < ffi_array_len_4; ++ffi_i_6) {
        free((void *)ffi_array_data_5[ffi_i_6]);
    }
    free((void *)ffi_array_data_5);
    for (size_t ffi_i_2 = 0; ffi_i_2 < ffi_array_len_0; ++ffi_i_2) {
        free((void *)ffi_array_data_1[ffi_i_2]);
    }
    free((void *)ffi_array_data_1);
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

extern lean_obj_res ffi_to_PostgresPollingStatusType(lean_obj_arg value);
extern lean_obj_res ffi_from_PostgresPollingStatusType(lean_obj_arg value);

lean_obj_res lean_ffi_PQconnectPoll(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    PostgresPollingStatusType c_result = PQconnectPoll((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    lean_obj_res ffi_enum_value_0 = lean_int64_to_int((int64_t)(c_result));
    lean_obj_res ffi_lean_result_1 = ffi_to_PostgresPollingStatusType(ffi_enum_value_0);
    return lean_io_result_mk_ok(ffi_lean_result_1);
}

lean_obj_res lean_ffi_PQconnectdb(b_lean_obj_arg lean_0_conninfo, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_0_conninfo, &ffi_string_bytes_0);
    struct pg_conn* c_result = PQconnectdb(ffi_string_cstr_1);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

lean_obj_res lean_ffi_PQconnectdbParams(b_lean_obj_arg lean_0_keywords, b_lean_obj_arg lean_1_values, b_lean_obj_arg lean_2_expand_dbname, lean_obj_arg world) {
    (void)world;
    size_t ffi_array_len_0 = 0;
    const char* * ffi_array_data_1 = NULL;
    ffi_array_len_0 = lean_array_size(lean_0_keywords);
    ffi_array_data_1 = LEAN_FFI_MALLOC_ARRAY(const char*, ffi_array_len_0 + 1);
    for (size_t ffi_i_2 = 0; ffi_i_2 < ffi_array_len_0; ++ffi_i_2) {
        lean_object * ffi_elem = lean_array_get_core(lean_0_keywords, ffi_i_2);
        char * ffi_elem_cstr_3 = lean_ffi_copy_lean_string(ffi_elem, NULL);
        ffi_array_data_1[ffi_i_2] = ffi_elem_cstr_3;
    }
    ffi_array_data_1[ffi_array_len_0] = NULL;
    size_t ffi_array_len_4 = 0;
    const char* * ffi_array_data_5 = NULL;
    ffi_array_len_4 = lean_array_size(lean_1_values);
    ffi_array_data_5 = LEAN_FFI_MALLOC_ARRAY(const char*, ffi_array_len_4 + 1);
    for (size_t ffi_i_6 = 0; ffi_i_6 < ffi_array_len_4; ++ffi_i_6) {
        lean_object * ffi_elem = lean_array_get_core(lean_1_values, ffi_i_6);
        char * ffi_elem_cstr_7 = lean_ffi_copy_lean_string(ffi_elem, NULL);
        ffi_array_data_5[ffi_i_6] = ffi_elem_cstr_7;
    }
    ffi_array_data_5[ffi_array_len_4] = NULL;
    struct pg_conn* c_result = PQconnectdbParams(ffi_array_data_1, ffi_array_data_5, (int)lean_int64_of_int(lean_2_expand_dbname));
    for (size_t ffi_i_6 = 0; ffi_i_6 < ffi_array_len_4; ++ffi_i_6) {
        free((void *)ffi_array_data_5[ffi_i_6]);
    }
    free((void *)ffi_array_data_5);
    for (size_t ffi_i_2 = 0; ffi_i_2 < ffi_array_len_0; ++ffi_i_2) {
        free((void *)ffi_array_data_1[ffi_i_2]);
    }
    free((void *)ffi_array_data_1);
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

lean_obj_res lean_ffi_PQsetdbLogin(b_lean_obj_arg lean_0_pghost, b_lean_obj_arg lean_1_pgport, b_lean_obj_arg lean_2_pgoptions, b_lean_obj_arg lean_4_dbName, b_lean_obj_arg lean_5_login, b_lean_obj_arg lean_6_pwd, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_0_pghost, &ffi_string_bytes_0);
    size_t ffi_string_bytes_2 = 0;
    char * ffi_string_cstr_3 = lean_ffi_copy_lean_string(lean_1_pgport, &ffi_string_bytes_2);
    size_t ffi_string_bytes_4 = 0;
    char * ffi_string_cstr_5 = lean_ffi_copy_lean_string(lean_2_pgoptions, &ffi_string_bytes_4);
    size_t ffi_string_bytes_6 = 0;
    char * ffi_string_cstr_7 = lean_ffi_copy_lean_string(lean_4_dbName, &ffi_string_bytes_6);
    size_t ffi_string_bytes_8 = 0;
    char * ffi_string_cstr_9 = lean_ffi_copy_lean_string(lean_5_login, &ffi_string_bytes_8);
    size_t ffi_string_bytes_10 = 0;
    char * ffi_string_cstr_11 = lean_ffi_copy_lean_string(lean_6_pwd, &ffi_string_bytes_10);
    struct pg_conn* c_result = PQsetdbLogin(ffi_string_cstr_1, ffi_string_cstr_3, ffi_string_cstr_5, NULL, ffi_string_cstr_7, ffi_string_cstr_9, ffi_string_cstr_11);
    free((void *)ffi_string_cstr_11);
    free((void *)ffi_string_cstr_9);
    free((void *)ffi_string_cstr_7);
    free((void *)ffi_string_cstr_5);
    free((void *)ffi_string_cstr_3);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

lean_obj_res lean_ffi_PQfinish(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    PQfinish((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_box(0));
}

lean_obj_res lean_ffi_PQconninfoFree(b_lean_obj_arg lean_0_connOptions, lean_obj_arg world) {
    (void)world;
    PQconninfoFree((struct _PQconninfoOption*)lean_unbox_usize(lean_0_connOptions));
    return lean_io_result_mk_ok(lean_box(0));
}

lean_obj_res lean_ffi_PQresetStart(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQresetStart((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQresetPoll(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    PostgresPollingStatusType c_result = PQresetPoll((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    lean_obj_res ffi_enum_value_0 = lean_int64_to_int((int64_t)(c_result));
    lean_obj_res ffi_lean_result_1 = ffi_to_PostgresPollingStatusType(ffi_enum_value_0);
    return lean_io_result_mk_ok(ffi_lean_result_1);
}

lean_obj_res lean_ffi_PQreset(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    PQreset((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_box(0));
}

lean_obj_res lean_ffi_PQcancelCreate(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    struct pg_cancel_conn* c_result = PQcancelCreate((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

lean_obj_res lean_ffi_PQcancelStart(b_lean_obj_arg lean_0_cancelConn, lean_obj_arg world) {
    (void)world;
    int c_result = PQcancelStart((struct pg_cancel_conn*)lean_unbox_usize(lean_0_cancelConn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQcancelBlocking(b_lean_obj_arg lean_0_cancelConn, lean_obj_arg world) {
    (void)world;
    int c_result = PQcancelBlocking((struct pg_cancel_conn*)lean_unbox_usize(lean_0_cancelConn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQcancelPoll(b_lean_obj_arg lean_0_cancelConn, lean_obj_arg world) {
    (void)world;
    PostgresPollingStatusType c_result = PQcancelPoll((struct pg_cancel_conn*)lean_unbox_usize(lean_0_cancelConn));
    lean_obj_res ffi_enum_value_0 = lean_int64_to_int((int64_t)(c_result));
    lean_obj_res ffi_lean_result_1 = ffi_to_PostgresPollingStatusType(ffi_enum_value_0);
    return lean_io_result_mk_ok(ffi_lean_result_1);
}

extern lean_obj_res ffi_to_ConnStatusType(lean_obj_arg value);
extern lean_obj_res ffi_from_ConnStatusType(lean_obj_arg value);

lean_obj_res lean_ffi_PQcancelStatus(b_lean_obj_arg lean_0_cancelConn, lean_obj_arg world) {
    (void)world;
    ConnStatusType c_result = PQcancelStatus((const struct pg_cancel_conn*)lean_unbox_usize(lean_0_cancelConn));
    lean_obj_res ffi_enum_value_0 = lean_int64_to_int((int64_t)(c_result));
    lean_obj_res ffi_lean_result_1 = ffi_to_ConnStatusType(ffi_enum_value_0);
    return lean_io_result_mk_ok(ffi_lean_result_1);
}

lean_obj_res lean_ffi_PQcancelSocket(b_lean_obj_arg lean_0_cancelConn, lean_obj_arg world) {
    (void)world;
    int c_result = PQcancelSocket((const struct pg_cancel_conn*)lean_unbox_usize(lean_0_cancelConn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQcancelErrorMessage(b_lean_obj_arg lean_0_cancelConn, lean_obj_arg world) {
    (void)world;
    char* c_result = PQcancelErrorMessage((const struct pg_cancel_conn*)lean_unbox_usize(lean_0_cancelConn));
    lean_obj_res ffi_lean_result_0 = lean_mk_string(c_result == NULL ? "" : c_result);
    return lean_io_result_mk_ok(ffi_lean_result_0);
}

lean_obj_res lean_ffi_PQcancelReset(b_lean_obj_arg lean_0_cancelConn, lean_obj_arg world) {
    (void)world;
    PQcancelReset((struct pg_cancel_conn*)lean_unbox_usize(lean_0_cancelConn));
    return lean_io_result_mk_ok(lean_box(0));
}

lean_obj_res lean_ffi_PQcancelFinish(b_lean_obj_arg lean_0_cancelConn, lean_obj_arg world) {
    (void)world;
    PQcancelFinish((struct pg_cancel_conn*)lean_unbox_usize(lean_0_cancelConn));
    return lean_io_result_mk_ok(lean_box(0));
}

lean_obj_res lean_ffi_PQgetCancel(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    struct pg_cancel* c_result = PQgetCancel((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

lean_obj_res lean_ffi_PQfreeCancel(b_lean_obj_arg lean_0_cancel, lean_obj_arg world) {
    (void)world;
    PQfreeCancel((struct pg_cancel*)lean_unbox_usize(lean_0_cancel));
    return lean_io_result_mk_ok(lean_box(0));
}

lean_obj_res lean_ffi_PQcancel(b_lean_obj_arg lean_0_cancel, lean_obj_arg world) {
    (void)world;
    lean_obj_res returnValue = lean_box(0);
    size_t ffi_errbuf_string_buffer_size_0 = 256;
    char * ffi_errbuf_string_buffer_1 = LEAN_FFI_CALLOC_ARRAY(char, ffi_errbuf_string_buffer_size_0);
    int c_result = PQcancel((struct pg_cancel*)lean_unbox_usize(lean_0_cancel), ffi_errbuf_string_buffer_1, ffi_errbuf_string_buffer_size_0);
    lean_obj_res ffi_lean_result_2 = lean_mk_string(ffi_errbuf_string_buffer_1 == NULL ? "" : ffi_errbuf_string_buffer_1);
    returnValue = lean_ffi_tuple_prepend(returnValue, ffi_lean_result_2);
    free((void *)ffi_errbuf_string_buffer_1);
    returnValue = lean_ffi_tuple_prepend(returnValue, lean_int64_to_int((int64_t)(c_result)));
    return lean_io_result_mk_ok(returnValue);
}

lean_obj_res lean_ffi_PQrequestCancel(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQrequestCancel((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQdb(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    char* c_result = PQdb((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    lean_obj_res ffi_lean_result_0 = lean_mk_string(c_result == NULL ? "" : c_result);
    return lean_io_result_mk_ok(ffi_lean_result_0);
}

lean_obj_res lean_ffi_PQuser(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    char* c_result = PQuser((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    lean_obj_res ffi_lean_result_0 = lean_mk_string(c_result == NULL ? "" : c_result);
    return lean_io_result_mk_ok(ffi_lean_result_0);
}

lean_obj_res lean_ffi_PQpass(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    char* c_result = PQpass((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    lean_obj_res ffi_lean_result_0 = lean_mk_string(c_result == NULL ? "" : c_result);
    return lean_io_result_mk_ok(ffi_lean_result_0);
}

lean_obj_res lean_ffi_PQhost(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    char* c_result = PQhost((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    lean_obj_res ffi_lean_result_0 = lean_mk_string(c_result == NULL ? "" : c_result);
    return lean_io_result_mk_ok(ffi_lean_result_0);
}

lean_obj_res lean_ffi_PQhostaddr(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    char* c_result = PQhostaddr((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    lean_obj_res ffi_lean_result_0 = lean_mk_string(c_result == NULL ? "" : c_result);
    return lean_io_result_mk_ok(ffi_lean_result_0);
}

lean_obj_res lean_ffi_PQport(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    char* c_result = PQport((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    lean_obj_res ffi_lean_result_0 = lean_mk_string(c_result == NULL ? "" : c_result);
    return lean_io_result_mk_ok(ffi_lean_result_0);
}

lean_obj_res lean_ffi_PQtty(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    char* c_result = PQtty((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    lean_obj_res ffi_lean_result_0 = lean_mk_string(c_result == NULL ? "" : c_result);
    return lean_io_result_mk_ok(ffi_lean_result_0);
}

lean_obj_res lean_ffi_PQoptions(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    char* c_result = PQoptions((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    lean_obj_res ffi_lean_result_0 = lean_mk_string(c_result == NULL ? "" : c_result);
    return lean_io_result_mk_ok(ffi_lean_result_0);
}

lean_obj_res lean_ffi_PQstatus(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    ConnStatusType c_result = PQstatus((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    lean_obj_res ffi_enum_value_0 = lean_int64_to_int((int64_t)(c_result));
    lean_obj_res ffi_lean_result_1 = ffi_to_ConnStatusType(ffi_enum_value_0);
    return lean_io_result_mk_ok(ffi_lean_result_1);
}

extern lean_obj_res ffi_to_PGTransactionStatusType(lean_obj_arg value);
extern lean_obj_res ffi_from_PGTransactionStatusType(lean_obj_arg value);

lean_obj_res lean_ffi_PQtransactionStatus(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    PGTransactionStatusType c_result = PQtransactionStatus((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    lean_obj_res ffi_enum_value_0 = lean_int64_to_int((int64_t)(c_result));
    lean_obj_res ffi_lean_result_1 = ffi_to_PGTransactionStatusType(ffi_enum_value_0);
    return lean_io_result_mk_ok(ffi_lean_result_1);
}

lean_obj_res lean_ffi_PQparameterStatus(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_paramName, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_paramName, &ffi_string_bytes_0);
    const char* c_result = PQparameterStatus((const struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1);
    free((void *)ffi_string_cstr_1);
    lean_obj_res ffi_lean_result_2;
    if (c_result != NULL) {
        lean_obj_res ffi_string = lean_mk_string(c_result == NULL ? "" : c_result);
        ffi_lean_result_2 = lean_ffi_option_some(ffi_string);
    } else {
        ffi_lean_result_2 = lean_ffi_option_none();
    }
    return lean_io_result_mk_ok(ffi_lean_result_2);
}

lean_obj_res lean_ffi_PQprotocolVersion(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQprotocolVersion((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQfullProtocolVersion(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQfullProtocolVersion((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQserverVersion(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQserverVersion((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQerrorMessage(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    char* c_result = PQerrorMessage((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    lean_obj_res ffi_lean_result_0 = lean_mk_string(c_result == NULL ? "" : c_result);
    return lean_io_result_mk_ok(ffi_lean_result_0);
}

lean_obj_res lean_ffi_PQsocket(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQsocket((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQbackendPID(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQbackendPID((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

extern lean_obj_res ffi_to_PGpipelineStatus(lean_obj_arg value);
extern lean_obj_res ffi_from_PGpipelineStatus(lean_obj_arg value);

lean_obj_res lean_ffi_PQpipelineStatus(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    PGpipelineStatus c_result = PQpipelineStatus((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    lean_obj_res ffi_enum_value_0 = lean_int64_to_int((int64_t)(c_result));
    lean_obj_res ffi_lean_result_1 = ffi_to_PGpipelineStatus(ffi_enum_value_0);
    return lean_io_result_mk_ok(ffi_lean_result_1);
}

lean_obj_res lean_ffi_PQconnectionNeedsPassword(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQconnectionNeedsPassword((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQconnectionUsedPassword(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQconnectionUsedPassword((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQconnectionUsedGSSAPI(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQconnectionUsedGSSAPI((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQclientEncoding(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQclientEncoding((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQsetClientEncoding(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_encoding, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_encoding, &ffi_string_bytes_0);
    int c_result = PQsetClientEncoding((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQsslInUse(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQsslInUse((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQsslAttribute(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_attribute_name, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_attribute_name, &ffi_string_bytes_0);
    const char* c_result = PQsslAttribute((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1);
    free((void *)ffi_string_cstr_1);
    lean_obj_res ffi_lean_result_2;
    if (c_result != NULL) {
        lean_obj_res ffi_string = lean_mk_string(c_result == NULL ? "" : c_result);
        ffi_lean_result_2 = lean_ffi_option_some(ffi_string);
    } else {
        ffi_lean_result_2 = lean_ffi_option_none();
    }
    return lean_io_result_mk_ok(ffi_lean_result_2);
}

lean_obj_res lean_ffi_PQsslAttributeNames(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    const const char** c_result = PQsslAttributeNames((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    size_t ffi_array_len_1 = 0;
    while (c_result != NULL && c_result[ffi_array_len_1] != NULL) {
        ++ffi_array_len_1;
    }
    lean_obj_res ffi_lean_array_0 = lean_ffi_mk_array_with_capacity(ffi_array_len_1);
    for (size_t ffi_i_2 = 0; ffi_i_2 < ffi_array_len_1; ++ffi_i_2) {
        const char* ffi_array_elem_3 = c_result[ffi_i_2];
        lean_obj_res ffi_lean_result_4 = lean_mk_string(ffi_array_elem_3 == NULL ? "" : ffi_array_elem_3);
        ffi_lean_array_0 = lean_array_push(ffi_lean_array_0, ffi_lean_result_4);
    }
    return lean_io_result_mk_ok(ffi_lean_array_0);
}

lean_obj_res lean_ffi_PQinitSSL(b_lean_obj_arg lean_0_do_init, lean_obj_arg world) {
    (void)world;
    PQinitSSL((int)lean_int64_of_int(lean_0_do_init));
    return lean_io_result_mk_ok(lean_box(0));
}

lean_obj_res lean_ffi_PQinitOpenSSL(b_lean_obj_arg lean_0_do_ssl, b_lean_obj_arg lean_1_do_crypto, lean_obj_arg world) {
    (void)world;
    PQinitOpenSSL((int)lean_int64_of_int(lean_0_do_ssl), (int)lean_int64_of_int(lean_1_do_crypto));
    return lean_io_result_mk_ok(lean_box(0));
}

lean_obj_res lean_ffi_PQgssEncInUse(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQgssEncInUse((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQgetgssctx(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    void* c_result = PQgetgssctx((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

extern lean_obj_res ffi_to_PGVerbosity(lean_obj_arg value);
extern lean_obj_res ffi_from_PGVerbosity(lean_obj_arg value);

lean_obj_res lean_ffi_PQsetErrorVerbosity(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_verbosity, lean_obj_arg world) {
    (void)world;
    lean_object * ffi_enum_arg_0 = lean_1_verbosity;
    lean_inc(ffi_enum_arg_0);
    lean_obj_res ffi_enum_int_1 = ffi_from_PGVerbosity(ffi_enum_arg_0);
    PGVerbosity c_result = PQsetErrorVerbosity((struct pg_conn*)lean_unbox_usize(lean_0_conn), (PGVerbosity)lean_scalar_to_int64(ffi_enum_int_1));
    lean_dec(ffi_enum_int_1);
    lean_obj_res ffi_enum_value_2 = lean_int64_to_int((int64_t)(c_result));
    lean_obj_res ffi_lean_result_3 = ffi_to_PGVerbosity(ffi_enum_value_2);
    return lean_io_result_mk_ok(ffi_lean_result_3);
}

extern lean_obj_res ffi_to_PGContextVisibility(lean_obj_arg value);
extern lean_obj_res ffi_from_PGContextVisibility(lean_obj_arg value);

lean_obj_res lean_ffi_PQsetErrorContextVisibility(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_show_context, lean_obj_arg world) {
    (void)world;
    lean_object * ffi_enum_arg_0 = lean_1_show_context;
    lean_inc(ffi_enum_arg_0);
    lean_obj_res ffi_enum_int_1 = ffi_from_PGContextVisibility(ffi_enum_arg_0);
    PGContextVisibility c_result = PQsetErrorContextVisibility((struct pg_conn*)lean_unbox_usize(lean_0_conn), (PGContextVisibility)lean_scalar_to_int64(ffi_enum_int_1));
    lean_dec(ffi_enum_int_1);
    lean_obj_res ffi_enum_value_2 = lean_int64_to_int((int64_t)(c_result));
    lean_obj_res ffi_lean_result_3 = ffi_to_PGContextVisibility(ffi_enum_value_2);
    return lean_io_result_mk_ok(ffi_lean_result_3);
}

/* Omitted PQsetNoticeReceiver: type is not pointer-like */

/* Omitted PQsetNoticeProcessor: type is not pointer-like */

/* Omitted PQregisterThreadLock: type is not pointer-like */

lean_obj_res lean_ffi_PQuntrace(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    PQuntrace((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_box(0));
}

lean_obj_res lean_ffi_PQsetTraceFlags(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_flags, lean_obj_arg world) {
    (void)world;
    PQsetTraceFlags((struct pg_conn*)lean_unbox_usize(lean_0_conn), (int)lean_int64_of_int(lean_1_flags));
    return lean_io_result_mk_ok(lean_box(0));
}

lean_obj_res lean_ffi_PQexec(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_query, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_query, &ffi_string_bytes_0);
    struct pg_result* c_result = PQexec((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

lean_obj_res lean_ffi_PQprepare(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_stmtName, b_lean_obj_arg lean_2_query, b_lean_obj_arg lean_4_paramTypes, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_stmtName, &ffi_string_bytes_0);
    size_t ffi_string_bytes_2 = 0;
    char * ffi_string_cstr_3 = lean_ffi_copy_lean_string(lean_2_query, &ffi_string_bytes_2);
    size_t ffi_array_len_4 = 0;
    unsigned int * ffi_array_data_5 = NULL;
    ffi_array_len_4 = lean_array_size(lean_4_paramTypes);
    ffi_array_data_5 = LEAN_FFI_MALLOC_ARRAY_OR_NULL(unsigned int, ffi_array_len_4);
    for (size_t ffi_i_6 = 0; ffi_i_6 < ffi_array_len_4; ++ffi_i_6) {
        lean_object * ffi_elem = lean_array_get_core(lean_4_paramTypes, ffi_i_6);
        ffi_array_data_5[ffi_i_6] = (unsigned int)lean_uint64_of_nat(ffi_elem);
    }
    struct pg_result* c_result = PQprepare((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1, ffi_string_cstr_3, ffi_array_len_4, ffi_array_data_5);
    free((void *)ffi_array_data_5);
    free((void *)ffi_string_cstr_3);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

lean_obj_res lean_ffi_PQsendQuery(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_query, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_query, &ffi_string_bytes_0);
    int c_result = PQsendQuery((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQsendPrepare(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_stmtName, b_lean_obj_arg lean_2_query, b_lean_obj_arg lean_4_paramTypes, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_stmtName, &ffi_string_bytes_0);
    size_t ffi_string_bytes_2 = 0;
    char * ffi_string_cstr_3 = lean_ffi_copy_lean_string(lean_2_query, &ffi_string_bytes_2);
    size_t ffi_array_len_4 = 0;
    unsigned int * ffi_array_data_5 = NULL;
    ffi_array_len_4 = lean_array_size(lean_4_paramTypes);
    ffi_array_data_5 = LEAN_FFI_MALLOC_ARRAY_OR_NULL(unsigned int, ffi_array_len_4);
    for (size_t ffi_i_6 = 0; ffi_i_6 < ffi_array_len_4; ++ffi_i_6) {
        lean_object * ffi_elem = lean_array_get_core(lean_4_paramTypes, ffi_i_6);
        ffi_array_data_5[ffi_i_6] = (unsigned int)lean_uint64_of_nat(ffi_elem);
    }
    int c_result = PQsendPrepare((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1, ffi_string_cstr_3, ffi_array_len_4, ffi_array_data_5);
    free((void *)ffi_array_data_5);
    free((void *)ffi_string_cstr_3);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQsetSingleRowMode(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQsetSingleRowMode((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQsetChunkedRowsMode(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_chunkSize, lean_obj_arg world) {
    (void)world;
    int c_result = PQsetChunkedRowsMode((struct pg_conn*)lean_unbox_usize(lean_0_conn), (int)lean_int64_of_int(lean_1_chunkSize));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQgetResult(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    struct pg_result* c_result = PQgetResult((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

lean_obj_res lean_ffi_PQisBusy(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQisBusy((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQconsumeInput(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQconsumeInput((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQenterPipelineMode(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQenterPipelineMode((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQexitPipelineMode(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQexitPipelineMode((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQpipelineSync(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQpipelineSync((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQsendFlushRequest(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQsendFlushRequest((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQsendPipelineSync(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQsendPipelineSync((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

extern lean_obj_res ffi_to_pgNotify(lean_obj_arg, lean_obj_arg, lean_obj_arg, lean_obj_arg);
extern lean_obj_res ffi_get_relname_pgNotify(lean_obj_arg value);
extern lean_obj_res ffi_get_be_pid_pgNotify(lean_obj_arg value);
extern lean_obj_res ffi_get_extra_pgNotify(lean_obj_arg value);
extern lean_obj_res ffi_get_next_pgNotify(lean_obj_arg value);

lean_obj_res lean_ffi_PQnotifies(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    struct pgNotify* c_result = PQnotifies((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    lean_obj_res ffi_lean_result_2;
    if (c_result != NULL) {
        struct pgNotify ffi_deref_value_0 = *c_result;
        lean_obj_res ffi_lean_struct_1 = ffi_to_pgNotify(lean_box_usize((size_t)((ffi_deref_value_0).relname)), lean_int64_to_int((int64_t)((ffi_deref_value_0).be_pid)), lean_box_usize((size_t)((ffi_deref_value_0).extra)), lean_box_usize((size_t)((ffi_deref_value_0).next)));
        lean_obj_res ffi_deref_result_3 = ffi_lean_struct_1;
        ffi_lean_result_2 = lean_ffi_option_some(ffi_deref_result_3);
        PQfreemem((void *)c_result);
    } else {
        ffi_lean_result_2 = lean_ffi_option_none();
    }
    return lean_io_result_mk_ok(ffi_lean_result_2);
}

lean_obj_res lean_ffi_PQputCopyData(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_buffer, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_buffer, &ffi_string_bytes_0);
    int c_result = PQputCopyData((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1, ffi_string_bytes_0);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQputCopyEnd(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_errormsg, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = NULL;
    if (lean_ffi_option_is_some(lean_1_errormsg)) {
        ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_ffi_option_get(lean_1_errormsg), &ffi_string_bytes_0);
    }
    int c_result = PQputCopyEnd((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQgetCopyData(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_2_async, lean_obj_arg world) {
    (void)world;
    lean_obj_res returnValue = lean_box(0);
    char* ffi_out_buffer_0 = {0};
    int c_result = PQgetCopyData((struct pg_conn*)lean_unbox_usize(lean_0_conn), &ffi_out_buffer_0, (int)lean_int64_of_int(lean_2_async));
    lean_obj_res ffi_lean_result_1;
    if (ffi_out_buffer_0 != NULL) {
        lean_obj_res ffi_string = lean_mk_string(ffi_out_buffer_0 == NULL ? "" : ffi_out_buffer_0);
        ffi_lean_result_1 = lean_ffi_option_some(ffi_string);
    } else {
        ffi_lean_result_1 = lean_ffi_option_none();
    }
    returnValue = lean_ffi_tuple_prepend(returnValue, ffi_lean_result_1);
    PQfreemem((void *)ffi_out_buffer_0);
    returnValue = lean_ffi_tuple_prepend(returnValue, lean_int64_to_int((int64_t)(c_result)));
    return lean_io_result_mk_ok(returnValue);
}

lean_obj_res lean_ffi_PQsetnonblocking(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_arg, lean_obj_arg world) {
    (void)world;
    int c_result = PQsetnonblocking((struct pg_conn*)lean_unbox_usize(lean_0_conn), (int)lean_int64_of_int(lean_1_arg));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQisnonblocking(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQisnonblocking((const struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQisthreadsafe(lean_obj_arg world) {
    (void)world;
    int c_result = PQisthreadsafe();
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

extern lean_obj_res ffi_to_PGPing(lean_obj_arg value);
extern lean_obj_res ffi_from_PGPing(lean_obj_arg value);

lean_obj_res lean_ffi_PQping(b_lean_obj_arg lean_0_conninfo, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_0_conninfo, &ffi_string_bytes_0);
    PGPing c_result = PQping(ffi_string_cstr_1);
    free((void *)ffi_string_cstr_1);
    lean_obj_res ffi_enum_value_2 = lean_int64_to_int((int64_t)(c_result));
    lean_obj_res ffi_lean_result_3 = ffi_to_PGPing(ffi_enum_value_2);
    return lean_io_result_mk_ok(ffi_lean_result_3);
}

lean_obj_res lean_ffi_PQpingParams(b_lean_obj_arg lean_0_keywords, b_lean_obj_arg lean_1_values, b_lean_obj_arg lean_2_expand_dbname, lean_obj_arg world) {
    (void)world;
    size_t ffi_array_len_0 = 0;
    const char* * ffi_array_data_1 = NULL;
    ffi_array_len_0 = lean_array_size(lean_0_keywords);
    ffi_array_data_1 = LEAN_FFI_MALLOC_ARRAY(const char*, ffi_array_len_0 + 1);
    for (size_t ffi_i_2 = 0; ffi_i_2 < ffi_array_len_0; ++ffi_i_2) {
        lean_object * ffi_elem = lean_array_get_core(lean_0_keywords, ffi_i_2);
        char * ffi_elem_cstr_3 = lean_ffi_copy_lean_string(ffi_elem, NULL);
        ffi_array_data_1[ffi_i_2] = ffi_elem_cstr_3;
    }
    ffi_array_data_1[ffi_array_len_0] = NULL;
    size_t ffi_array_len_4 = 0;
    const char* * ffi_array_data_5 = NULL;
    ffi_array_len_4 = lean_array_size(lean_1_values);
    ffi_array_data_5 = LEAN_FFI_MALLOC_ARRAY(const char*, ffi_array_len_4 + 1);
    for (size_t ffi_i_6 = 0; ffi_i_6 < ffi_array_len_4; ++ffi_i_6) {
        lean_object * ffi_elem = lean_array_get_core(lean_1_values, ffi_i_6);
        char * ffi_elem_cstr_7 = lean_ffi_copy_lean_string(ffi_elem, NULL);
        ffi_array_data_5[ffi_i_6] = ffi_elem_cstr_7;
    }
    ffi_array_data_5[ffi_array_len_4] = NULL;
    PGPing c_result = PQpingParams(ffi_array_data_1, ffi_array_data_5, (int)lean_int64_of_int(lean_2_expand_dbname));
    for (size_t ffi_i_6 = 0; ffi_i_6 < ffi_array_len_4; ++ffi_i_6) {
        free((void *)ffi_array_data_5[ffi_i_6]);
    }
    free((void *)ffi_array_data_5);
    for (size_t ffi_i_2 = 0; ffi_i_2 < ffi_array_len_0; ++ffi_i_2) {
        free((void *)ffi_array_data_1[ffi_i_2]);
    }
    free((void *)ffi_array_data_1);
    lean_obj_res ffi_enum_value_8 = lean_int64_to_int((int64_t)(c_result));
    lean_obj_res ffi_lean_result_9 = ffi_to_PGPing(ffi_enum_value_8);
    return lean_io_result_mk_ok(ffi_lean_result_9);
}

lean_obj_res lean_ffi_PQflush(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQflush((struct pg_conn*)lean_unbox_usize(lean_0_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQfn(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_fnid, b_lean_obj_arg lean_2_result_buf, b_lean_obj_arg lean_3_result_len, b_lean_obj_arg lean_4_result_is_int, b_lean_obj_arg lean_5_args, b_lean_obj_arg lean_6_nargs, lean_obj_arg world) {
    (void)world;
    struct pg_result* c_result = PQfn((struct pg_conn*)lean_unbox_usize(lean_0_conn), (int)lean_int64_of_int(lean_1_fnid), (int*)lean_unbox_usize(lean_2_result_buf), (int*)lean_unbox_usize(lean_3_result_len), (int)lean_int64_of_int(lean_4_result_is_int), (const PQArgBlock*)lean_unbox_usize(lean_5_args), (int)lean_int64_of_int(lean_6_nargs));
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

extern lean_obj_res ffi_to_ExecStatusType(lean_obj_arg value);
extern lean_obj_res ffi_from_ExecStatusType(lean_obj_arg value);

lean_obj_res lean_ffi_PQresultStatus(b_lean_obj_arg lean_0_res, lean_obj_arg world) {
    (void)world;
    ExecStatusType c_result = PQresultStatus((const struct pg_result*)lean_unbox_usize(lean_0_res));
    lean_obj_res ffi_enum_value_0 = lean_int64_to_int((int64_t)(c_result));
    lean_obj_res ffi_lean_result_1 = ffi_to_ExecStatusType(ffi_enum_value_0);
    return lean_io_result_mk_ok(ffi_lean_result_1);
}

lean_obj_res lean_ffi_PQresStatus(b_lean_obj_arg lean_0_status, lean_obj_arg world) {
    (void)world;
    lean_object * ffi_enum_arg_0 = lean_0_status;
    lean_inc(ffi_enum_arg_0);
    lean_obj_res ffi_enum_int_1 = ffi_from_ExecStatusType(ffi_enum_arg_0);
    char* c_result = PQresStatus((ExecStatusType)lean_scalar_to_int64(ffi_enum_int_1));
    lean_dec(ffi_enum_int_1);
    lean_obj_res ffi_lean_result_2 = lean_mk_string(c_result == NULL ? "" : c_result);
    return lean_io_result_mk_ok(ffi_lean_result_2);
}

lean_obj_res lean_ffi_PQresultErrorMessage(b_lean_obj_arg lean_0_res, lean_obj_arg world) {
    (void)world;
    char* c_result = PQresultErrorMessage((const struct pg_result*)lean_unbox_usize(lean_0_res));
    lean_obj_res ffi_lean_result_0 = lean_mk_string(c_result == NULL ? "" : c_result);
    return lean_io_result_mk_ok(ffi_lean_result_0);
}

lean_obj_res lean_ffi_PQresultVerboseErrorMessage(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_verbosity, b_lean_obj_arg lean_2_show_context, lean_obj_arg world) {
    (void)world;
    lean_object * ffi_enum_arg_0 = lean_1_verbosity;
    lean_inc(ffi_enum_arg_0);
    lean_obj_res ffi_enum_int_1 = ffi_from_PGVerbosity(ffi_enum_arg_0);
    lean_object * ffi_enum_arg_2 = lean_2_show_context;
    lean_inc(ffi_enum_arg_2);
    lean_obj_res ffi_enum_int_3 = ffi_from_PGContextVisibility(ffi_enum_arg_2);
    char* c_result = PQresultVerboseErrorMessage((const struct pg_result*)lean_unbox_usize(lean_0_res), (PGVerbosity)lean_scalar_to_int64(ffi_enum_int_1), (PGContextVisibility)lean_scalar_to_int64(ffi_enum_int_3));
    lean_dec(ffi_enum_int_3);
    lean_dec(ffi_enum_int_1);
    lean_obj_res ffi_lean_result_4 = lean_mk_string(c_result == NULL ? "" : c_result);
    PQfreemem((void *)c_result);
    return lean_io_result_mk_ok(ffi_lean_result_4);
}

lean_obj_res lean_ffi_PQresultErrorField(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_fieldcode, lean_obj_arg world) {
    (void)world;
    char* c_result = PQresultErrorField((const struct pg_result*)lean_unbox_usize(lean_0_res), (int)lean_int64_of_int(lean_1_fieldcode));
    lean_obj_res ffi_lean_result_0 = lean_mk_string(c_result == NULL ? "" : c_result);
    return lean_io_result_mk_ok(ffi_lean_result_0);
}

lean_obj_res lean_ffi_PQntuples(b_lean_obj_arg lean_0_res, lean_obj_arg world) {
    (void)world;
    int c_result = PQntuples((const struct pg_result*)lean_unbox_usize(lean_0_res));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQnfields(b_lean_obj_arg lean_0_res, lean_obj_arg world) {
    (void)world;
    int c_result = PQnfields((const struct pg_result*)lean_unbox_usize(lean_0_res));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQbinaryTuples(b_lean_obj_arg lean_0_res, lean_obj_arg world) {
    (void)world;
    int c_result = PQbinaryTuples((const struct pg_result*)lean_unbox_usize(lean_0_res));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQfname(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_field_num, lean_obj_arg world) {
    (void)world;
    char* c_result = PQfname((const struct pg_result*)lean_unbox_usize(lean_0_res), (int)lean_int64_of_int(lean_1_field_num));
    lean_obj_res ffi_lean_result_0 = lean_mk_string(c_result == NULL ? "" : c_result);
    return lean_io_result_mk_ok(ffi_lean_result_0);
}

lean_obj_res lean_ffi_PQfnumber(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_field_name, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_field_name, &ffi_string_bytes_0);
    int c_result = PQfnumber((const struct pg_result*)lean_unbox_usize(lean_0_res), ffi_string_cstr_1);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQftable(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_field_num, lean_obj_arg world) {
    (void)world;
    Oid c_result = PQftable((const struct pg_result*)lean_unbox_usize(lean_0_res), (int)lean_int64_of_int(lean_1_field_num));
    return lean_io_result_mk_ok(lean_uint64_to_nat((uint64_t)(c_result)));
}

lean_obj_res lean_ffi_PQftablecol(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_field_num, lean_obj_arg world) {
    (void)world;
    int c_result = PQftablecol((const struct pg_result*)lean_unbox_usize(lean_0_res), (int)lean_int64_of_int(lean_1_field_num));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQfformat(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_field_num, lean_obj_arg world) {
    (void)world;
    int c_result = PQfformat((const struct pg_result*)lean_unbox_usize(lean_0_res), (int)lean_int64_of_int(lean_1_field_num));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQftype(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_field_num, lean_obj_arg world) {
    (void)world;
    Oid c_result = PQftype((const struct pg_result*)lean_unbox_usize(lean_0_res), (int)lean_int64_of_int(lean_1_field_num));
    return lean_io_result_mk_ok(lean_uint64_to_nat((uint64_t)(c_result)));
}

lean_obj_res lean_ffi_PQfsize(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_field_num, lean_obj_arg world) {
    (void)world;
    int c_result = PQfsize((const struct pg_result*)lean_unbox_usize(lean_0_res), (int)lean_int64_of_int(lean_1_field_num));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQfmod(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_field_num, lean_obj_arg world) {
    (void)world;
    int c_result = PQfmod((const struct pg_result*)lean_unbox_usize(lean_0_res), (int)lean_int64_of_int(lean_1_field_num));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQcmdStatus(b_lean_obj_arg lean_0_res, lean_obj_arg world) {
    (void)world;
    char* c_result = PQcmdStatus((struct pg_result*)lean_unbox_usize(lean_0_res));
    lean_obj_res ffi_lean_result_0 = lean_mk_string(c_result == NULL ? "" : c_result);
    return lean_io_result_mk_ok(ffi_lean_result_0);
}

lean_obj_res lean_ffi_PQoidValue(b_lean_obj_arg lean_0_res, lean_obj_arg world) {
    (void)world;
    Oid c_result = PQoidValue((const struct pg_result*)lean_unbox_usize(lean_0_res));
    return lean_io_result_mk_ok(lean_uint64_to_nat((uint64_t)(c_result)));
}

lean_obj_res lean_ffi_PQcmdTuples(b_lean_obj_arg lean_0_res, lean_obj_arg world) {
    (void)world;
    char* c_result = PQcmdTuples((struct pg_result*)lean_unbox_usize(lean_0_res));
    lean_obj_res ffi_lean_result_0 = lean_mk_string(c_result == NULL ? "" : c_result);
    return lean_io_result_mk_ok(ffi_lean_result_0);
}

lean_obj_res lean_ffi_PQgetlength(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_tup_num, b_lean_obj_arg lean_2_field_num, lean_obj_arg world) {
    (void)world;
    int c_result = PQgetlength((const struct pg_result*)lean_unbox_usize(lean_0_res), (int)lean_int64_of_int(lean_1_tup_num), (int)lean_int64_of_int(lean_2_field_num));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQgetisnull(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_tup_num, b_lean_obj_arg lean_2_field_num, lean_obj_arg world) {
    (void)world;
    int c_result = PQgetisnull((const struct pg_result*)lean_unbox_usize(lean_0_res), (int)lean_int64_of_int(lean_1_tup_num), (int)lean_int64_of_int(lean_2_field_num));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQnparams(b_lean_obj_arg lean_0_res, lean_obj_arg world) {
    (void)world;
    int c_result = PQnparams((const struct pg_result*)lean_unbox_usize(lean_0_res));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQparamtype(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_param_num, lean_obj_arg world) {
    (void)world;
    Oid c_result = PQparamtype((const struct pg_result*)lean_unbox_usize(lean_0_res), (int)lean_int64_of_int(lean_1_param_num));
    return lean_io_result_mk_ok(lean_uint64_to_nat((uint64_t)(c_result)));
}

lean_obj_res lean_ffi_PQdescribePrepared(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_stmt, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_stmt, &ffi_string_bytes_0);
    struct pg_result* c_result = PQdescribePrepared((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

lean_obj_res lean_ffi_PQdescribePortal(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_portal, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_portal, &ffi_string_bytes_0);
    struct pg_result* c_result = PQdescribePortal((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

lean_obj_res lean_ffi_PQsendDescribePrepared(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_stmt, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_stmt, &ffi_string_bytes_0);
    int c_result = PQsendDescribePrepared((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQsendDescribePortal(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_portal, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_portal, &ffi_string_bytes_0);
    int c_result = PQsendDescribePortal((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQclosePrepared(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_stmt, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_stmt, &ffi_string_bytes_0);
    struct pg_result* c_result = PQclosePrepared((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

lean_obj_res lean_ffi_PQclosePortal(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_portal, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_portal, &ffi_string_bytes_0);
    struct pg_result* c_result = PQclosePortal((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

lean_obj_res lean_ffi_PQsendClosePrepared(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_stmt, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_stmt, &ffi_string_bytes_0);
    int c_result = PQsendClosePrepared((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQsendClosePortal(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_portal, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_portal, &ffi_string_bytes_0);
    int c_result = PQsendClosePortal((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQclear(b_lean_obj_arg lean_0_res, lean_obj_arg world) {
    (void)world;
    PQclear((struct pg_result*)lean_unbox_usize(lean_0_res));
    return lean_io_result_mk_ok(lean_box(0));
}

lean_obj_res lean_ffi_PQfreemem(b_lean_obj_arg lean_0_ptr, lean_obj_arg world) {
    (void)world;
    PQfreemem((void*)lean_unbox_usize(lean_0_ptr));
    return lean_io_result_mk_ok(lean_box(0));
}

lean_obj_res lean_ffi_PQmakeEmptyPGresult(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_status, lean_obj_arg world) {
    (void)world;
    lean_object * ffi_enum_arg_0 = lean_1_status;
    lean_inc(ffi_enum_arg_0);
    lean_obj_res ffi_enum_int_1 = ffi_from_ExecStatusType(ffi_enum_arg_0);
    struct pg_result* c_result = PQmakeEmptyPGresult((struct pg_conn*)lean_unbox_usize(lean_0_conn), (ExecStatusType)lean_scalar_to_int64(ffi_enum_int_1));
    lean_dec(ffi_enum_int_1);
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

lean_obj_res lean_ffi_PQcopyResult(b_lean_obj_arg lean_0_src, b_lean_obj_arg lean_1_flags, lean_obj_arg world) {
    (void)world;
    struct pg_result* c_result = PQcopyResult((const struct pg_result*)lean_unbox_usize(lean_0_src), (int)lean_int64_of_int(lean_1_flags));
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

lean_obj_res lean_ffi_PQsetResultAttrs(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_numAttributes, b_lean_obj_arg lean_2_attDescs, lean_obj_arg world) {
    (void)world;
    int c_result = PQsetResultAttrs((struct pg_result*)lean_unbox_usize(lean_0_res), (int)lean_int64_of_int(lean_1_numAttributes), (struct pgresAttDesc*)lean_unbox_usize(lean_2_attDescs));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQresultAlloc(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_nBytes, lean_obj_arg world) {
    (void)world;
    void* c_result = PQresultAlloc((struct pg_result*)lean_unbox_usize(lean_0_res), (size_t)lean_uint64_of_nat(lean_1_nBytes));
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

lean_obj_res lean_ffi_PQresultMemorySize(b_lean_obj_arg lean_0_res, lean_obj_arg world) {
    (void)world;
    size_t c_result = PQresultMemorySize((const struct pg_result*)lean_unbox_usize(lean_0_res));
    return lean_io_result_mk_ok(lean_uint64_to_nat((uint64_t)(c_result)));
}

lean_obj_res lean_ffi_PQsetvalue(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_tup_num, b_lean_obj_arg lean_2_field_num, b_lean_obj_arg lean_3_value, b_lean_obj_arg lean_4_len, lean_obj_arg world) {
    (void)world;
    int c_result = PQsetvalue((struct pg_result*)lean_unbox_usize(lean_0_res), (int)lean_int64_of_int(lean_1_tup_num), (int)lean_int64_of_int(lean_2_field_num), (char*)lean_unbox_usize(lean_3_value), (int)lean_int64_of_int(lean_4_len));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQescapeLiteral(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_str, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_str, &ffi_string_bytes_0);
    char* c_result = PQescapeLiteral((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1, ffi_string_bytes_0);
    free((void *)ffi_string_cstr_1);
    lean_obj_res ffi_lean_result_2 = lean_mk_string(c_result == NULL ? "" : c_result);
    PQfreemem((void *)c_result);
    return lean_io_result_mk_ok(ffi_lean_result_2);
}

lean_obj_res lean_ffi_PQescapeIdentifier(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_str, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_str, &ffi_string_bytes_0);
    char* c_result = PQescapeIdentifier((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1, ffi_string_bytes_0);
    free((void *)ffi_string_cstr_1);
    lean_obj_res ffi_lean_result_2 = lean_mk_string(c_result == NULL ? "" : c_result);
    PQfreemem((void *)c_result);
    return lean_io_result_mk_ok(ffi_lean_result_2);
}

lean_obj_res lean_ffi_PQdisplayTuples(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_fp, b_lean_obj_arg lean_2_fillAlign, b_lean_obj_arg lean_3_fieldSep, b_lean_obj_arg lean_4_printHeader, b_lean_obj_arg lean_5_quiet, lean_obj_arg world) {
    (void)world;
    PQdisplayTuples((const struct pg_result*)lean_unbox_usize(lean_0_res), (struct __sFILE*)lean_unbox_usize(lean_1_fp), (int)lean_int64_of_int(lean_2_fillAlign), (const char*)lean_unbox_usize(lean_3_fieldSep), (int)lean_int64_of_int(lean_4_printHeader), (int)lean_int64_of_int(lean_5_quiet));
    return lean_io_result_mk_ok(lean_box(0));
}

lean_obj_res lean_ffi_PQprintTuples(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_fout, b_lean_obj_arg lean_2_PrintAttNames, b_lean_obj_arg lean_3_TerseOutput, b_lean_obj_arg lean_4_colWidth, lean_obj_arg world) {
    (void)world;
    PQprintTuples((const struct pg_result*)lean_unbox_usize(lean_0_res), (struct __sFILE*)lean_unbox_usize(lean_1_fout), (int)lean_int64_of_int(lean_2_PrintAttNames), (int)lean_int64_of_int(lean_3_TerseOutput), (int)lean_int64_of_int(lean_4_colWidth));
    return lean_io_result_mk_ok(lean_box(0));
}

lean_obj_res lean_ffi_lo_open(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_lobjId, b_lean_obj_arg lean_2_mode, lean_obj_arg world) {
    (void)world;
    int c_result = lo_open((struct pg_conn*)lean_unbox_usize(lean_0_conn), (Oid)lean_uint64_of_nat(lean_1_lobjId), (int)lean_int64_of_int(lean_2_mode));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_lo_close(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_fd, lean_obj_arg world) {
    (void)world;
    int c_result = lo_close((struct pg_conn*)lean_unbox_usize(lean_0_conn), (int)lean_int64_of_int(lean_1_fd));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_lo_read(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_fd, b_lean_obj_arg lean_2_buf, b_lean_obj_arg lean_3_len, lean_obj_arg world) {
    (void)world;
    int c_result = lo_read((struct pg_conn*)lean_unbox_usize(lean_0_conn), (int)lean_int64_of_int(lean_1_fd), (char*)lean_unbox_usize(lean_2_buf), (size_t)lean_uint64_of_nat(lean_3_len));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_lo_write(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_fd, b_lean_obj_arg lean_2_buf, b_lean_obj_arg lean_3_len, lean_obj_arg world) {
    (void)world;
    int c_result = lo_write((struct pg_conn*)lean_unbox_usize(lean_0_conn), (int)lean_int64_of_int(lean_1_fd), (const char*)lean_unbox_usize(lean_2_buf), (size_t)lean_uint64_of_nat(lean_3_len));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_lo_lseek(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_fd, b_lean_obj_arg lean_2_offset, b_lean_obj_arg lean_3_whence, lean_obj_arg world) {
    (void)world;
    int c_result = lo_lseek((struct pg_conn*)lean_unbox_usize(lean_0_conn), (int)lean_int64_of_int(lean_1_fd), (int)lean_int64_of_int(lean_2_offset), (int)lean_int64_of_int(lean_3_whence));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_lo_lseek64(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_fd, b_lean_obj_arg lean_2_offset, b_lean_obj_arg lean_3_whence, lean_obj_arg world) {
    (void)world;
    int64_t c_result = lo_lseek64((struct pg_conn*)lean_unbox_usize(lean_0_conn), (int)lean_int64_of_int(lean_1_fd), (int64_t)lean_int64_of_int(lean_2_offset), (int)lean_int64_of_int(lean_3_whence));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_lo_creat(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_mode, lean_obj_arg world) {
    (void)world;
    Oid c_result = lo_creat((struct pg_conn*)lean_unbox_usize(lean_0_conn), (int)lean_int64_of_int(lean_1_mode));
    return lean_io_result_mk_ok(lean_uint64_to_nat((uint64_t)(c_result)));
}

lean_obj_res lean_ffi_lo_create(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_lobjId, lean_obj_arg world) {
    (void)world;
    Oid c_result = lo_create((struct pg_conn*)lean_unbox_usize(lean_0_conn), (Oid)lean_uint64_of_nat(lean_1_lobjId));
    return lean_io_result_mk_ok(lean_uint64_to_nat((uint64_t)(c_result)));
}

lean_obj_res lean_ffi_lo_tell(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_fd, lean_obj_arg world) {
    (void)world;
    int c_result = lo_tell((struct pg_conn*)lean_unbox_usize(lean_0_conn), (int)lean_int64_of_int(lean_1_fd));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_lo_tell64(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_fd, lean_obj_arg world) {
    (void)world;
    int64_t c_result = lo_tell64((struct pg_conn*)lean_unbox_usize(lean_0_conn), (int)lean_int64_of_int(lean_1_fd));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_lo_truncate(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_fd, b_lean_obj_arg lean_2_len, lean_obj_arg world) {
    (void)world;
    int c_result = lo_truncate((struct pg_conn*)lean_unbox_usize(lean_0_conn), (int)lean_int64_of_int(lean_1_fd), (size_t)lean_uint64_of_nat(lean_2_len));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_lo_truncate64(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_fd, b_lean_obj_arg lean_2_len, lean_obj_arg world) {
    (void)world;
    int c_result = lo_truncate64((struct pg_conn*)lean_unbox_usize(lean_0_conn), (int)lean_int64_of_int(lean_1_fd), (int64_t)lean_int64_of_int(lean_2_len));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_lo_unlink(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_lobjId, lean_obj_arg world) {
    (void)world;
    int c_result = lo_unlink((struct pg_conn*)lean_unbox_usize(lean_0_conn), (Oid)lean_uint64_of_nat(lean_1_lobjId));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_lo_import(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_filename, lean_obj_arg world) {
    (void)world;
    Oid c_result = lo_import((struct pg_conn*)lean_unbox_usize(lean_0_conn), (const char*)lean_unbox_usize(lean_1_filename));
    return lean_io_result_mk_ok(lean_uint64_to_nat((uint64_t)(c_result)));
}

lean_obj_res lean_ffi_lo_import_with_oid(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_filename, b_lean_obj_arg lean_2_lobjId, lean_obj_arg world) {
    (void)world;
    Oid c_result = lo_import_with_oid((struct pg_conn*)lean_unbox_usize(lean_0_conn), (const char*)lean_unbox_usize(lean_1_filename), (Oid)lean_uint64_of_nat(lean_2_lobjId));
    return lean_io_result_mk_ok(lean_uint64_to_nat((uint64_t)(c_result)));
}

lean_obj_res lean_ffi_lo_export(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_lobjId, b_lean_obj_arg lean_2_filename, lean_obj_arg world) {
    (void)world;
    int c_result = lo_export((struct pg_conn*)lean_unbox_usize(lean_0_conn), (Oid)lean_uint64_of_nat(lean_1_lobjId), (const char*)lean_unbox_usize(lean_2_filename));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQlibVersion(lean_obj_arg world) {
    (void)world;
    int c_result = PQlibVersion();
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQsocketPoll(b_lean_obj_arg lean_0_sock, b_lean_obj_arg lean_1_forRead, b_lean_obj_arg lean_2_forWrite, b_lean_obj_arg lean_3_end_time, lean_obj_arg world) {
    (void)world;
    int c_result = PQsocketPoll((int)lean_int64_of_int(lean_0_sock), (int)lean_int64_of_int(lean_1_forRead), (int)lean_int64_of_int(lean_2_forWrite), (pg_usec_time_t)lean_int64_of_int(lean_3_end_time));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQgetCurrentTimeUSec(lean_obj_arg world) {
    (void)world;
    pg_usec_time_t c_result = PQgetCurrentTimeUSec();
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQmblen(b_lean_obj_arg lean_0_s, b_lean_obj_arg lean_1_encoding, lean_obj_arg world) {
    (void)world;
    int c_result = PQmblen((const char*)lean_unbox_usize(lean_0_s), (int)lean_int64_of_int(lean_1_encoding));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQmblenBounded(b_lean_obj_arg lean_0_s, b_lean_obj_arg lean_1_encoding, lean_obj_arg world) {
    (void)world;
    int c_result = PQmblenBounded((const char*)lean_unbox_usize(lean_0_s), (int)lean_int64_of_int(lean_1_encoding));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQdsplen(b_lean_obj_arg lean_0_s, b_lean_obj_arg lean_1_encoding, lean_obj_arg world) {
    (void)world;
    int c_result = PQdsplen((const char*)lean_unbox_usize(lean_0_s), (int)lean_int64_of_int(lean_1_encoding));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQenv2encoding(lean_obj_arg world) {
    (void)world;
    int c_result = PQenv2encoding();
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQencryptPassword(b_lean_obj_arg lean_0_passwd, b_lean_obj_arg lean_1_user, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_0_passwd, &ffi_string_bytes_0);
    size_t ffi_string_bytes_2 = 0;
    char * ffi_string_cstr_3 = lean_ffi_copy_lean_string(lean_1_user, &ffi_string_bytes_2);
    char* c_result = PQencryptPassword(ffi_string_cstr_1, ffi_string_cstr_3);
    free((void *)ffi_string_cstr_3);
    free((void *)ffi_string_cstr_1);
    lean_obj_res ffi_lean_result_4 = lean_mk_string(c_result == NULL ? "" : c_result);
    PQfreemem((void *)c_result);
    return lean_io_result_mk_ok(ffi_lean_result_4);
}

lean_obj_res lean_ffi_PQencryptPasswordConn(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_passwd, b_lean_obj_arg lean_2_user, b_lean_obj_arg lean_3_algorithm, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_passwd, &ffi_string_bytes_0);
    size_t ffi_string_bytes_2 = 0;
    char * ffi_string_cstr_3 = lean_ffi_copy_lean_string(lean_2_user, &ffi_string_bytes_2);
    size_t ffi_string_bytes_4 = 0;
    char * ffi_string_cstr_5 = lean_ffi_copy_lean_string(lean_3_algorithm, &ffi_string_bytes_4);
    char* c_result = PQencryptPasswordConn((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1, ffi_string_cstr_3, ffi_string_cstr_5);
    free((void *)ffi_string_cstr_5);
    free((void *)ffi_string_cstr_3);
    free((void *)ffi_string_cstr_1);
    lean_obj_res ffi_lean_result_6 = lean_mk_string(c_result == NULL ? "" : c_result);
    PQfreemem((void *)c_result);
    return lean_io_result_mk_ok(ffi_lean_result_6);
}

lean_obj_res lean_ffi_PQchangePassword(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_user, b_lean_obj_arg lean_2_passwd, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_user, &ffi_string_bytes_0);
    size_t ffi_string_bytes_2 = 0;
    char * ffi_string_cstr_3 = lean_ffi_copy_lean_string(lean_2_passwd, &ffi_string_bytes_2);
    struct pg_result* c_result = PQchangePassword((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1, ffi_string_cstr_3);
    free((void *)ffi_string_cstr_3);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

/* Omitted PQsetAuthDataHook: type is not pointer-like */

/* Omitted PQgetAuthDataHook: type is not pointer-like */

extern lean_obj_res ffi_to_PGauthData(lean_obj_arg value);
extern lean_obj_res ffi_from_PGauthData(lean_obj_arg value);

lean_obj_res lean_ffi_PQdefaultAuthDataHook(b_lean_obj_arg lean_0_type, b_lean_obj_arg lean_1_conn, b_lean_obj_arg lean_2_data, lean_obj_arg world) {
    (void)world;
    lean_object * ffi_enum_arg_0 = lean_0_type;
    lean_inc(ffi_enum_arg_0);
    lean_obj_res ffi_enum_int_1 = ffi_from_PGauthData(ffi_enum_arg_0);
    int c_result = PQdefaultAuthDataHook((PGauthData)lean_scalar_to_int64(ffi_enum_int_1), (struct pg_conn*)lean_unbox_usize(lean_1_conn), (void*)lean_unbox_usize(lean_2_data));
    lean_dec(ffi_enum_int_1);
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_pg_char_to_encoding(b_lean_obj_arg lean_0_name, lean_obj_arg world) {
    (void)world;
    int c_result = pg_char_to_encoding((const char*)lean_unbox_usize(lean_0_name));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_pg_encoding_to_char(b_lean_obj_arg lean_0_encoding, lean_obj_arg world) {
    (void)world;
    const char* c_result = pg_encoding_to_char((int)lean_int64_of_int(lean_0_encoding));
    lean_obj_res ffi_lean_result_0 = lean_mk_string(c_result == NULL ? "" : c_result);
    return lean_io_result_mk_ok(ffi_lean_result_0);
}

lean_obj_res lean_ffi_pg_valid_server_encoding_id(b_lean_obj_arg lean_0_encoding, lean_obj_arg world) {
    (void)world;
    int c_result = pg_valid_server_encoding_id((int)lean_int64_of_int(lean_0_encoding));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQdefaultSSLKeyPassHook_OpenSSL(b_lean_obj_arg lean_0_buf, b_lean_obj_arg lean_1_size, b_lean_obj_arg lean_2_conn, lean_obj_arg world) {
    (void)world;
    int c_result = PQdefaultSSLKeyPassHook_OpenSSL((char*)lean_unbox_usize(lean_0_buf), (int)lean_int64_of_int(lean_1_size), (struct pg_conn*)lean_unbox_usize(lean_2_conn));
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_lean_ffi_char_ptr_to_string(b_lean_obj_arg lean_0_ptr, lean_obj_arg world) {
    (void)world;
    const char* c_result = lean_ffi_char_ptr_to_string((const char*)lean_unbox_usize(lean_0_ptr));
    lean_obj_res ffi_lean_result_0;
    if (c_result != NULL) {
        lean_obj_res ffi_string = lean_mk_string(c_result == NULL ? "" : c_result);
        ffi_lean_result_0 = lean_ffi_option_some(ffi_string);
    } else {
        ffi_lean_result_0 = lean_ffi_option_none();
    }
    return lean_io_result_mk_ok(ffi_lean_result_0);
}

extern lean_obj_res ffi_to__PQconninfoOption(lean_obj_arg, lean_obj_arg, lean_obj_arg, lean_obj_arg, lean_obj_arg, lean_obj_arg, lean_obj_arg);
extern lean_obj_res ffi_get_keyword__PQconninfoOption(lean_obj_arg value);
extern lean_obj_res ffi_get_envvar__PQconninfoOption(lean_obj_arg value);
extern lean_obj_res ffi_get_compiled__PQconninfoOption(lean_obj_arg value);
extern lean_obj_res ffi_get_val__PQconninfoOption(lean_obj_arg value);
extern lean_obj_res ffi_get_label__PQconninfoOption(lean_obj_arg value);
extern lean_obj_res ffi_get_dispchar__PQconninfoOption(lean_obj_arg value);
extern lean_obj_res ffi_get_dispsize__PQconninfoOption(lean_obj_arg value);

lean_obj_res lean_ffi_PQconndefaults_(lean_obj_arg world) {
    (void)world;
    lean_obj_res returnValue = lean_box(0);
    size_t ffi_out_length_out_0 = {0};
    struct _PQconninfoOption* ffi_out_freeingHandle_1 = {0};
    struct _PQconninfoOption* c_result = PQconndefaults_(&ffi_out_length_out_0, &ffi_out_freeingHandle_1);
    returnValue = lean_ffi_tuple_prepend(returnValue, lean_box_usize((size_t)(ffi_out_freeingHandle_1)));
    size_t ffi_array_len_3 = c_result == NULL ? 0 : (size_t)(ffi_out_length_out_0);
    lean_obj_res ffi_lean_array_2 = lean_ffi_mk_array_with_capacity(ffi_array_len_3);
    for (size_t ffi_i_4 = 0; ffi_i_4 < ffi_array_len_3; ++ffi_i_4) {
        struct _PQconninfoOption ffi_array_elem_5 = c_result[ffi_i_4];
        lean_obj_res ffi_lean_struct_6 = ffi_to__PQconninfoOption(lean_box_usize((size_t)((ffi_array_elem_5).keyword)), lean_box_usize((size_t)((ffi_array_elem_5).envvar)), lean_box_usize((size_t)((ffi_array_elem_5).compiled)), lean_box_usize((size_t)((ffi_array_elem_5).val)), lean_box_usize((size_t)((ffi_array_elem_5).label)), lean_box_usize((size_t)((ffi_array_elem_5).dispchar)), lean_int64_to_int((int64_t)((ffi_array_elem_5).dispsize)));
        ffi_lean_array_2 = lean_array_push(ffi_lean_array_2, ffi_lean_struct_6);
    }
    returnValue = lean_ffi_tuple_prepend(returnValue, ffi_lean_array_2);
    return lean_io_result_mk_ok(returnValue);
}

lean_obj_res lean_ffi_PQconninfo_(b_lean_obj_arg lean_0_conn, lean_obj_arg world) {
    (void)world;
    lean_obj_res returnValue = lean_box(0);
    size_t ffi_out_length_out_0 = {0};
    struct _PQconninfoOption* ffi_out_freeingHandle_1 = {0};
    struct _PQconninfoOption* c_result = PQconninfo_((struct pg_conn*)lean_unbox_usize(lean_0_conn), &ffi_out_length_out_0, &ffi_out_freeingHandle_1);
    returnValue = lean_ffi_tuple_prepend(returnValue, lean_box_usize((size_t)(ffi_out_freeingHandle_1)));
    size_t ffi_array_len_3 = c_result == NULL ? 0 : (size_t)(ffi_out_length_out_0);
    lean_obj_res ffi_lean_array_2 = lean_ffi_mk_array_with_capacity(ffi_array_len_3);
    for (size_t ffi_i_4 = 0; ffi_i_4 < ffi_array_len_3; ++ffi_i_4) {
        struct _PQconninfoOption ffi_array_elem_5 = c_result[ffi_i_4];
        lean_obj_res ffi_lean_struct_6 = ffi_to__PQconninfoOption(lean_box_usize((size_t)((ffi_array_elem_5).keyword)), lean_box_usize((size_t)((ffi_array_elem_5).envvar)), lean_box_usize((size_t)((ffi_array_elem_5).compiled)), lean_box_usize((size_t)((ffi_array_elem_5).val)), lean_box_usize((size_t)((ffi_array_elem_5).label)), lean_box_usize((size_t)((ffi_array_elem_5).dispchar)), lean_int64_to_int((int64_t)((ffi_array_elem_5).dispsize)));
        ffi_lean_array_2 = lean_array_push(ffi_lean_array_2, ffi_lean_struct_6);
    }
    returnValue = lean_ffi_tuple_prepend(returnValue, ffi_lean_array_2);
    return lean_io_result_mk_ok(returnValue);
}

lean_obj_res lean_ffi_PQconninfoParse_(b_lean_obj_arg lean_0_conninfo, lean_obj_arg world) {
    (void)world;
    lean_obj_res returnValue = lean_box(0);
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_0_conninfo, &ffi_string_bytes_0);
    char* ffi_out_errmsg_2 = {0};
    size_t ffi_out_length_out_3 = {0};
    struct _PQconninfoOption* ffi_out_freeingHandle_4 = {0};
    struct _PQconninfoOption* c_result = PQconninfoParse_(ffi_string_cstr_1, &ffi_out_errmsg_2, &ffi_out_length_out_3, &ffi_out_freeingHandle_4);
    free((void *)ffi_string_cstr_1);
    returnValue = lean_ffi_tuple_prepend(returnValue, lean_box_usize((size_t)(ffi_out_freeingHandle_4)));
    lean_obj_res ffi_lean_result_10;
    if (ffi_out_errmsg_2 != NULL) {
        lean_obj_res ffi_string = lean_mk_string(ffi_out_errmsg_2 == NULL ? "" : ffi_out_errmsg_2);
        ffi_lean_result_10 = lean_ffi_option_some(ffi_string);
    } else {
        ffi_lean_result_10 = lean_ffi_option_none();
    }
    returnValue = lean_ffi_tuple_prepend(returnValue, ffi_lean_result_10);
    PQfreemem((void *)ffi_out_errmsg_2);
    size_t ffi_array_len_6 = c_result == NULL ? 0 : (size_t)(ffi_out_length_out_3);
    lean_obj_res ffi_lean_array_5 = lean_ffi_mk_array_with_capacity(ffi_array_len_6);
    for (size_t ffi_i_7 = 0; ffi_i_7 < ffi_array_len_6; ++ffi_i_7) {
        struct _PQconninfoOption ffi_array_elem_8 = c_result[ffi_i_7];
        lean_obj_res ffi_lean_struct_9 = ffi_to__PQconninfoOption(lean_box_usize((size_t)((ffi_array_elem_8).keyword)), lean_box_usize((size_t)((ffi_array_elem_8).envvar)), lean_box_usize((size_t)((ffi_array_elem_8).compiled)), lean_box_usize((size_t)((ffi_array_elem_8).val)), lean_box_usize((size_t)((ffi_array_elem_8).label)), lean_box_usize((size_t)((ffi_array_elem_8).dispchar)), lean_int64_to_int((int64_t)((ffi_array_elem_8).dispsize)));
        ffi_lean_array_5 = lean_array_push(ffi_lean_array_5, ffi_lean_struct_9);
    }
    returnValue = lean_ffi_tuple_prepend(returnValue, ffi_lean_array_5);
    return lean_io_result_mk_ok(returnValue);
}

extern lean_obj_res ffi_to_PGparam(lean_obj_arg, lean_obj_arg, lean_obj_arg, lean_obj_arg);
extern lean_obj_res ffi_get_paramType_PGparam(lean_obj_arg value);
extern lean_obj_res ffi_get_paramValue_PGparam(lean_obj_arg value);
extern lean_obj_res ffi_get_paramLength_PGparam(lean_obj_arg value);
extern lean_obj_res ffi_get_paramFormat_PGparam(lean_obj_arg value);

lean_obj_res lean_ffi_PQmakeTextParam_(b_lean_obj_arg lean_0_paramType, b_lean_obj_arg lean_1_paramValue, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_paramValue, &ffi_string_bytes_0);
    struct PGparam c_result = PQmakeTextParam_((Oid)lean_uint64_of_nat(lean_0_paramType), ffi_string_cstr_1, ffi_string_bytes_0);
    lean_obj_res ffi_lean_struct_2 = ffi_to_PGparam(lean_uint64_to_nat((uint64_t)((c_result).paramType)), lean_box_usize((size_t)((c_result).paramValue)), lean_int64_to_int((int64_t)((c_result).paramLength)), lean_int64_to_int((int64_t)((c_result).paramFormat)));
    return lean_io_result_mk_ok(ffi_lean_struct_2);
}

lean_obj_res lean_ffi_PQmakeBinaryParam_(b_lean_obj_arg lean_0_paramType, b_lean_obj_arg lean_1_paramValue, lean_obj_arg world) {
    (void)world;
    size_t ffi_array_len_0 = 0;
    char * ffi_array_data_1 = (char *)lean_ffi_byte_array_to_c(lean_1_paramValue, &ffi_array_len_0);
    struct PGparam c_result = PQmakeBinaryParam_((Oid)lean_uint64_of_nat(lean_0_paramType), ffi_array_data_1, ffi_array_len_0);
    lean_obj_res ffi_lean_struct_2 = ffi_to_PGparam(lean_uint64_to_nat((uint64_t)((c_result).paramType)), lean_box_usize((size_t)((c_result).paramValue)), lean_int64_to_int((int64_t)((c_result).paramLength)), lean_int64_to_int((int64_t)((c_result).paramFormat)));
    return lean_io_result_mk_ok(ffi_lean_struct_2);
}

lean_obj_res lean_ffi_PQfreePGparam_(b_lean_obj_arg lean_0_param, lean_obj_arg world) {
    (void)world;
    struct PGparam ffi_struct_value_0 = {0};
    lean_object * ffi_struct_arg_1 = lean_0_param;
    lean_inc(ffi_struct_arg_1);
    lean_obj_res ffi_field_value_2 = ffi_get_paramType_PGparam(ffi_struct_arg_1);
    ffi_struct_value_0.paramType = (Oid)lean_uint64_of_nat(ffi_field_value_2);
    lean_dec(ffi_field_value_2);
    lean_object * ffi_struct_arg_3 = lean_0_param;
    lean_inc(ffi_struct_arg_3);
    lean_obj_res ffi_field_value_4 = ffi_get_paramValue_PGparam(ffi_struct_arg_3);
    ffi_struct_value_0.paramValue = (const char*)lean_unbox_usize(ffi_field_value_4);
    lean_dec(ffi_field_value_4);
    lean_object * ffi_struct_arg_5 = lean_0_param;
    lean_inc(ffi_struct_arg_5);
    lean_obj_res ffi_field_value_6 = ffi_get_paramLength_PGparam(ffi_struct_arg_5);
    ffi_struct_value_0.paramLength = (int)lean_int64_of_int(ffi_field_value_6);
    lean_dec(ffi_field_value_6);
    lean_object * ffi_struct_arg_7 = lean_0_param;
    lean_inc(ffi_struct_arg_7);
    lean_obj_res ffi_field_value_8 = ffi_get_paramFormat_PGparam(ffi_struct_arg_7);
    ffi_struct_value_0.paramFormat = (int)lean_int64_of_int(ffi_field_value_8);
    lean_dec(ffi_field_value_8);
    PQfreePGparam_(ffi_struct_value_0);
    return lean_io_result_mk_ok(lean_box(0));
}

lean_obj_res lean_ffi_PQexecParams_(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_command, b_lean_obj_arg lean_2_params, b_lean_obj_arg lean_4_resultFormat, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_command, &ffi_string_bytes_0);
    size_t ffi_array_len_2 = 0;
    struct PGparam * ffi_array_data_3 = NULL;
    ffi_array_len_2 = lean_array_size(lean_2_params);
    ffi_array_data_3 = LEAN_FFI_MALLOC_ARRAY_OR_NULL(struct PGparam, ffi_array_len_2);
    for (size_t ffi_i_4 = 0; ffi_i_4 < ffi_array_len_2; ++ffi_i_4) {
        lean_object * ffi_elem = lean_array_get_core(lean_2_params, ffi_i_4);
        struct PGparam ffi_struct_value_5 = {0};
        lean_object * ffi_struct_arg_6 = ffi_elem;
        lean_inc(ffi_struct_arg_6);
        lean_obj_res ffi_field_value_7 = ffi_get_paramType_PGparam(ffi_struct_arg_6);
        ffi_struct_value_5.paramType = (Oid)lean_uint64_of_nat(ffi_field_value_7);
        lean_dec(ffi_field_value_7);
        lean_object * ffi_struct_arg_8 = ffi_elem;
        lean_inc(ffi_struct_arg_8);
        lean_obj_res ffi_field_value_9 = ffi_get_paramValue_PGparam(ffi_struct_arg_8);
        ffi_struct_value_5.paramValue = (const char*)lean_unbox_usize(ffi_field_value_9);
        lean_dec(ffi_field_value_9);
        lean_object * ffi_struct_arg_10 = ffi_elem;
        lean_inc(ffi_struct_arg_10);
        lean_obj_res ffi_field_value_11 = ffi_get_paramLength_PGparam(ffi_struct_arg_10);
        ffi_struct_value_5.paramLength = (int)lean_int64_of_int(ffi_field_value_11);
        lean_dec(ffi_field_value_11);
        lean_object * ffi_struct_arg_12 = ffi_elem;
        lean_inc(ffi_struct_arg_12);
        lean_obj_res ffi_field_value_13 = ffi_get_paramFormat_PGparam(ffi_struct_arg_12);
        ffi_struct_value_5.paramFormat = (int)lean_int64_of_int(ffi_field_value_13);
        lean_dec(ffi_field_value_13);
        ffi_array_data_3[ffi_i_4] = ffi_struct_value_5;
    }
    struct pg_result* c_result = PQexecParams_((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1, ffi_array_data_3, ffi_array_len_2, (int)lean_int64_of_int(lean_4_resultFormat));
    free((void *)ffi_array_data_3);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

lean_obj_res lean_ffi_PQexecPrepared_(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_stmtName, b_lean_obj_arg lean_2_params, b_lean_obj_arg lean_4_resultFormat, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_stmtName, &ffi_string_bytes_0);
    size_t ffi_array_len_2 = 0;
    struct PGparam * ffi_array_data_3 = NULL;
    ffi_array_len_2 = lean_array_size(lean_2_params);
    ffi_array_data_3 = LEAN_FFI_MALLOC_ARRAY_OR_NULL(struct PGparam, ffi_array_len_2);
    for (size_t ffi_i_4 = 0; ffi_i_4 < ffi_array_len_2; ++ffi_i_4) {
        lean_object * ffi_elem = lean_array_get_core(lean_2_params, ffi_i_4);
        struct PGparam ffi_struct_value_5 = {0};
        lean_object * ffi_struct_arg_6 = ffi_elem;
        lean_inc(ffi_struct_arg_6);
        lean_obj_res ffi_field_value_7 = ffi_get_paramType_PGparam(ffi_struct_arg_6);
        ffi_struct_value_5.paramType = (Oid)lean_uint64_of_nat(ffi_field_value_7);
        lean_dec(ffi_field_value_7);
        lean_object * ffi_struct_arg_8 = ffi_elem;
        lean_inc(ffi_struct_arg_8);
        lean_obj_res ffi_field_value_9 = ffi_get_paramValue_PGparam(ffi_struct_arg_8);
        ffi_struct_value_5.paramValue = (const char*)lean_unbox_usize(ffi_field_value_9);
        lean_dec(ffi_field_value_9);
        lean_object * ffi_struct_arg_10 = ffi_elem;
        lean_inc(ffi_struct_arg_10);
        lean_obj_res ffi_field_value_11 = ffi_get_paramLength_PGparam(ffi_struct_arg_10);
        ffi_struct_value_5.paramLength = (int)lean_int64_of_int(ffi_field_value_11);
        lean_dec(ffi_field_value_11);
        lean_object * ffi_struct_arg_12 = ffi_elem;
        lean_inc(ffi_struct_arg_12);
        lean_obj_res ffi_field_value_13 = ffi_get_paramFormat_PGparam(ffi_struct_arg_12);
        ffi_struct_value_5.paramFormat = (int)lean_int64_of_int(ffi_field_value_13);
        lean_dec(ffi_field_value_13);
        ffi_array_data_3[ffi_i_4] = ffi_struct_value_5;
    }
    struct pg_result* c_result = PQexecPrepared_((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1, ffi_array_data_3, ffi_array_len_2, (int)lean_int64_of_int(lean_4_resultFormat));
    free((void *)ffi_array_data_3);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_box_usize((size_t)(c_result)));
}

lean_obj_res lean_ffi_PQsendQueryParams_(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_command, b_lean_obj_arg lean_2_params, b_lean_obj_arg lean_4_resultFormat, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_command, &ffi_string_bytes_0);
    size_t ffi_array_len_2 = 0;
    struct PGparam * ffi_array_data_3 = NULL;
    ffi_array_len_2 = lean_array_size(lean_2_params);
    ffi_array_data_3 = LEAN_FFI_MALLOC_ARRAY_OR_NULL(struct PGparam, ffi_array_len_2);
    for (size_t ffi_i_4 = 0; ffi_i_4 < ffi_array_len_2; ++ffi_i_4) {
        lean_object * ffi_elem = lean_array_get_core(lean_2_params, ffi_i_4);
        struct PGparam ffi_struct_value_5 = {0};
        lean_object * ffi_struct_arg_6 = ffi_elem;
        lean_inc(ffi_struct_arg_6);
        lean_obj_res ffi_field_value_7 = ffi_get_paramType_PGparam(ffi_struct_arg_6);
        ffi_struct_value_5.paramType = (Oid)lean_uint64_of_nat(ffi_field_value_7);
        lean_dec(ffi_field_value_7);
        lean_object * ffi_struct_arg_8 = ffi_elem;
        lean_inc(ffi_struct_arg_8);
        lean_obj_res ffi_field_value_9 = ffi_get_paramValue_PGparam(ffi_struct_arg_8);
        ffi_struct_value_5.paramValue = (const char*)lean_unbox_usize(ffi_field_value_9);
        lean_dec(ffi_field_value_9);
        lean_object * ffi_struct_arg_10 = ffi_elem;
        lean_inc(ffi_struct_arg_10);
        lean_obj_res ffi_field_value_11 = ffi_get_paramLength_PGparam(ffi_struct_arg_10);
        ffi_struct_value_5.paramLength = (int)lean_int64_of_int(ffi_field_value_11);
        lean_dec(ffi_field_value_11);
        lean_object * ffi_struct_arg_12 = ffi_elem;
        lean_inc(ffi_struct_arg_12);
        lean_obj_res ffi_field_value_13 = ffi_get_paramFormat_PGparam(ffi_struct_arg_12);
        ffi_struct_value_5.paramFormat = (int)lean_int64_of_int(ffi_field_value_13);
        lean_dec(ffi_field_value_13);
        ffi_array_data_3[ffi_i_4] = ffi_struct_value_5;
    }
    int c_result = PQsendQueryParams_((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1, ffi_array_data_3, ffi_array_len_2, (int)lean_int64_of_int(lean_4_resultFormat));
    free((void *)ffi_array_data_3);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQsendQueryPrepared_(b_lean_obj_arg lean_0_conn, b_lean_obj_arg lean_1_stmtName, b_lean_obj_arg lean_2_params, b_lean_obj_arg lean_4_resultFormat, lean_obj_arg world) {
    (void)world;
    size_t ffi_string_bytes_0 = 0;
    char * ffi_string_cstr_1 = lean_ffi_copy_lean_string(lean_1_stmtName, &ffi_string_bytes_0);
    size_t ffi_array_len_2 = 0;
    struct PGparam * ffi_array_data_3 = NULL;
    ffi_array_len_2 = lean_array_size(lean_2_params);
    ffi_array_data_3 = LEAN_FFI_MALLOC_ARRAY_OR_NULL(struct PGparam, ffi_array_len_2);
    for (size_t ffi_i_4 = 0; ffi_i_4 < ffi_array_len_2; ++ffi_i_4) {
        lean_object * ffi_elem = lean_array_get_core(lean_2_params, ffi_i_4);
        struct PGparam ffi_struct_value_5 = {0};
        lean_object * ffi_struct_arg_6 = ffi_elem;
        lean_inc(ffi_struct_arg_6);
        lean_obj_res ffi_field_value_7 = ffi_get_paramType_PGparam(ffi_struct_arg_6);
        ffi_struct_value_5.paramType = (Oid)lean_uint64_of_nat(ffi_field_value_7);
        lean_dec(ffi_field_value_7);
        lean_object * ffi_struct_arg_8 = ffi_elem;
        lean_inc(ffi_struct_arg_8);
        lean_obj_res ffi_field_value_9 = ffi_get_paramValue_PGparam(ffi_struct_arg_8);
        ffi_struct_value_5.paramValue = (const char*)lean_unbox_usize(ffi_field_value_9);
        lean_dec(ffi_field_value_9);
        lean_object * ffi_struct_arg_10 = ffi_elem;
        lean_inc(ffi_struct_arg_10);
        lean_obj_res ffi_field_value_11 = ffi_get_paramLength_PGparam(ffi_struct_arg_10);
        ffi_struct_value_5.paramLength = (int)lean_int64_of_int(ffi_field_value_11);
        lean_dec(ffi_field_value_11);
        lean_object * ffi_struct_arg_12 = ffi_elem;
        lean_inc(ffi_struct_arg_12);
        lean_obj_res ffi_field_value_13 = ffi_get_paramFormat_PGparam(ffi_struct_arg_12);
        ffi_struct_value_5.paramFormat = (int)lean_int64_of_int(ffi_field_value_13);
        lean_dec(ffi_field_value_13);
        ffi_array_data_3[ffi_i_4] = ffi_struct_value_5;
    }
    int c_result = PQsendQueryPrepared_((struct pg_conn*)lean_unbox_usize(lean_0_conn), ffi_string_cstr_1, ffi_array_data_3, ffi_array_len_2, (int)lean_int64_of_int(lean_4_resultFormat));
    free((void *)ffi_array_data_3);
    free((void *)ffi_string_cstr_1);
    return lean_io_result_mk_ok(lean_int64_to_int((int64_t)(c_result)));
}

lean_obj_res lean_ffi_PQgetTextValue_(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_tup_num, b_lean_obj_arg lean_2_field_num, lean_obj_arg world) {
    (void)world;
    char* c_result = PQgetTextValue_((const struct pg_result*)lean_unbox_usize(lean_0_res), (int)lean_int64_of_int(lean_1_tup_num), (int)lean_int64_of_int(lean_2_field_num));
    lean_obj_res ffi_lean_result_0;
    if (c_result != NULL) {
        lean_obj_res ffi_string = lean_mk_string(c_result == NULL ? "" : c_result);
        ffi_lean_result_0 = lean_ffi_option_some(ffi_string);
    } else {
        ffi_lean_result_0 = lean_ffi_option_none();
    }
    return lean_io_result_mk_ok(ffi_lean_result_0);
}

lean_obj_res lean_ffi_PQgetBinaryValue_(b_lean_obj_arg lean_0_res, b_lean_obj_arg lean_1_tup_num, b_lean_obj_arg lean_2_field_num, lean_obj_arg world) {
    (void)world;
    int ffi_out_length_0 = {0};
    char* c_result = PQgetBinaryValue_((const struct pg_result*)lean_unbox_usize(lean_0_res), (int)lean_int64_of_int(lean_1_tup_num), (int)lean_int64_of_int(lean_2_field_num), &ffi_out_length_0);
    size_t ffi_array_len_2 = 0;
    lean_obj_res ffi_lean_array_1;
    if (c_result != NULL) {
        ffi_array_len_2 = (size_t)(ffi_out_length_0);
        lean_obj_res ffi_bytes = lean_ffi_mk_byte_array((const uint8_t *)c_result, ffi_array_len_2);
        ffi_lean_array_1 = lean_ffi_option_some(ffi_bytes);
    } else {
        ffi_lean_array_1 = lean_ffi_option_none();
    }
    return lean_io_result_mk_ok(ffi_lean_array_1);
}