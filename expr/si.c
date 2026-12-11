#include "impl.h"

expr_t expr_si(slimb_t d) {
    objmpz *p;
    if (d == 0) return expr_zero;
    if (d == 1) return expr_one;
    if (d == -1) return expr_negative_one;
    if (unlikely(!(p = new_z))) return NULL;
    set_type(p, expr_label_make(EXPR_INTEGER, EXPR_MPZ))
    lmpz_init_set_si(&p->z, d);
    return (unsigned int*)p;
}