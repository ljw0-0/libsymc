#include "impl.h"
#include <string.h>

static expr_t str_assign(const objstr *s) {
    size_t len = strlen(s->s);
    objstr *ex = new_s(len);
    if (unlikely(!ex)) return NULL;
    set_type(ex, s->obj.type)
    memcpy(ex->s, s->s, len+1);
    return (expr_t)ex;
}

static expr_t mpz_assign(const objmpz *z) {
    objmpz *ex = new_z;
    if (unlikely(!ex)) return NULL;
    if (unlikely(lmpz_init_set(&ex->z, &z->z))) {
        free(ex);
        return NULL;
    }
    set_type(ex, z->obj.type)
    return (expr_t)ex;
}

static expr_t mpq_assign(const objmpq *q) {
    objmpq *ex = new_q;
    if (unlikely(!ex)) return NULL;
    if (unlikely(lmpq_init_set(&ex->q, &q->q))) {
        free(ex);
        return NULL;
    }
    set_type(ex, q->obj.type)
    return (expr_t)ex;
}

expr_t expr_assign(expr_t ex) {
    if (expr_is_singleton(ex)) return ex;
    if (unlikely(expr_refcount(ex) == UINT_MAX)) {
        switch (expr_format(ex)) {
            case EXPR_STRING: return str_assign((const objstr*)ex);
            case EXPR_MPZ: return mpz_assign((const objmpz*)ex);
            case EXPR_MPQ: return mpq_assign((const objmpq*)ex);
        }
    }
    ++expr_refcount(ex);
    return ex;
}