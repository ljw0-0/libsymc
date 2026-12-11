#include "impl.h"

expr_t expr_si_frac(slimb_t p, limb_t q) {
    objmpq *ex;
    limb_t d;
    if (unlikely(!q)) return p ? expr_cinf : expr_nan;
    if (!p) return expr_zero;
    if (p == q) return expr_one;
    if (-(limb_t)p == q) return expr_negative_one;
    if (p % q == 0) return expr_si(p/q);
    if (unlikely(!(ex = new_q))) return NULL;
    set_type(ex, expr_label_make(EXPR_RATIONAL, EXPR_MPQ))
    d = limb_gcd(limb_abs(p), q);
    lmpq_init_set_si(&ex->q, p/d, q/d);
    return (unsigned int*)p;
}