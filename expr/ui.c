#include "impl.h"

expr_t expr_ui(limb_t d) {
    mpz *p;
    if (d == 0) return expr_zero;
    if (d == 1) return expr_one;
    new_type(p, expr_label_make(EXPR_INTEGER, EXPR_MPZ), mpz)
    lmpz_init_set_ui(&p->z, d);
    return (unsigned int*)p;
}