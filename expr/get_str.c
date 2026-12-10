#include "impl.h"
#include <stdlib.h>
#include <string.h>

static char *copy_str(const char *str) {
    size_t len = strlen(str) + 1;
    char *copy = malloc(len);
    if (copy) memcpy(copy, str, len);
    return copy;
}

char *expr_get_str(expr_t ex) {
    switch (expr_type(ex)) {
        case EXPR_ZERO:          return copy_str("0");
        case EXPR_ONE:           return copy_str("1");
        case EXPR_NEGATIVE_ONE:  return copy_str("-1");
        case EXPR_INF:           return copy_str("oo");
        case EXPR_NINF:          return copy_str("-oo");
        case EXPR_CINF:          return copy_str("zoo");
        case EXPR_NAN:           return copy_str("nan");
        case EXPR_INTEGER:       return lmpz_get_str(NULL, 10, &((mpz*)ex)->z);
        default:                 return NULL;
    }
}