#include "impl.h"

expr_t expr_lmpq(const lmpq_t q) {
    objmpq *p;
    if (lmpq_is_zero(q)) return expr_zero;
    if (lmpq_is_one(q)) return expr_one;
    if (lmpq_is_pm1(q)) return expr_negative_one;
    if (lmpz_is_one(lmpq_get_den(q))) return expr_lmpz(lmpq_get_num(q));
    if (unlikely(lmpz_is_zero(lmpq_get_den(q)))) return lmpz_is_zero(lmpq_get_num(q)) ? expr_nan : expr_cinf;
    if (unlikely(!(p = new_q))) return NULL;
    set_type(p, expr_label_make(EXPR_RATIONAL, EXPR_MPQ))
    if (unlikely(lmpq_init_set(&p->q, q))) {
        free(p);
        return NULL;
    }
    return (unsigned int*)p;
}