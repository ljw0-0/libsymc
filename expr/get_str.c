#include "impl.h"
#include <stdlib.h>
#include <string.h>

static char *write_str(char *c, const char *str) {
    size_t len = strlen(str) + 1;
    if (!c) c = malloc(len);
    if (likely(c)) memcpy(c, str, len);
    return c;
}

char *expr_get_str(char *c, expr_t ex) {
    switch (expr_type(ex)) {
        case EXPR_ZERO:          return write_str(c, "0");
        case EXPR_ONE:           return write_str(c, "1");
        case EXPR_NEGATIVE_ONE:  return write_str(c, "-1");
        case EXPR_INF:           return write_str(c, "oo");
        case EXPR_NINF:          return write_str(c, "-oo");
        case EXPR_CINF:          return write_str(c, "zoo");
        case EXPR_NAN:           return write_str(c, "nan");
        case EXPR_SYMBOL:        return write_str(c, obj_s(ex));
        case EXPR_INTEGER:       return lmpz_get_str(c, 10, obj_zref(ex));
        case EXPR_RATIONAL:      return lmpq_get_str(c, 10, obj_qref(ex));
        default:                 return NULL;
    }
}