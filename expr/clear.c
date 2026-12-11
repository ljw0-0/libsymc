#include "impl.h"

void expr_clear(expr_t ex) {
    if (expr_is_singleton(ex)) return;
    if (expr_refcount(ex) > 1) {
        --expr_refcount(ex);
        return;
    }
    switch (expr_format(ex)) {
        case EXPR_MPZ: lmpz_clear(obj_zref(ex));
        case EXPR_MPQ: lmpq_clear(obj_qref(ex));
    }
    free(ex);
}