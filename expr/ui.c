#include "impl.h"

expr_t expr_ui(limb_t d) {
    objmpz *p;
    if (d == 0) return expr_zero;
    if (d == 1) return expr_one;
    //new_type(p, expr_label_make(EXPR_INTEGER, EXPR_MPZ), objmpz)
    if (unlikely(!(p = new_z))) return NULL;
    set_type(p, expr_label_make(EXPR_INTEGER, EXPR_MPZ))
    lmpz_init_set_ui(&p->z, d);
    return (unsigned int*)p;
}