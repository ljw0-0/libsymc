#include "impl.h"
#include <string.h>

size_t expr_get_str_len(expr_t ex) {
    switch (expr_type(ex)) {
        case EXPR_ZERO:          return 1;
        case EXPR_ONE:           return 1;
        case EXPR_NEGATIVE_ONE:  return 2;
        case EXPR_INF:           return 2;
        case EXPR_NINF:          return 3;
        case EXPR_CINF:          return 3;
        case EXPR_NAN:           return 3;
        case EXPR_SYMBOL:        return strlen(obj_s(ex));
        case EXPR_INTEGER:       return lmpz_sizeinbase(obj_zref(ex), 10) + (obj_z(ex).size > LMPZ_SIGN_BIT);
        case EXPR_RATIONAL:      return lmpz_sizeinbase(lmpq_numref(obj_qref(ex)), 10) + lmpz_sizeinbase(lmpq_denref(obj_qref(ex)), 10) + 1;
        default:                 return 0;
    }
}