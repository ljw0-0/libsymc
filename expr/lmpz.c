#include "impl.h"

expr_t expr_lmpz(const lmpz_t z) {
    objmpz *p;
    if (lmpz_is_zero(z)) return expr_zero;
    if (lmpz_is_one(z)) return expr_one;
    if (lmpz_is_pm1(z)) return expr_negative_one;
    if (unlikely(!(p = new_z))) return NULL;
    set_type(p, expr_label_make(EXPR_INTEGER, EXPR_MPZ))
    if (unlikely(lmpz_init_set(&p->z, z))) {
        free(p);
        return NULL;
    }
    return (unsigned int*)p;
}