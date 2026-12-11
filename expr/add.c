#include "impl.h"

static expr_t add_lmpz_si(const lmpz_t z, slimb_t d) {
    expr_t result;
    int status;
    lmpz_t sum;

    lmpz_init(sum);
    status = lmpz_add_si(sum, z, d);
    if (unlikely(status)) {
        lmpz_clear(sum);
        return NULL;
    }
    result = expr_lmpz(sum);
    lmpz_clear(sum);
    return result;
}

static expr_t add_lmpz_lmpz(const lmpz_t x, const lmpz_t y) {
    expr_t result;
    int status;
    lmpz_t sum;

    lmpz_init(sum);
    status = lmpz_add(sum, x, y);
    if (unlikely(status)) {
        lmpz_clear(sum);
        return NULL;
    }
    result = expr_lmpz(sum);
    lmpz_clear(sum);
    return result;
}

static expr_t add_lmpq_si(const lmpq_t q, slimb_t d) {
    expr_t result;
    int status;
    lmpq_t sum;

    lmpq_init(sum);
    status = lmpq_add_si(sum, q, d);
    if (unlikely(status)) {
        lmpq_clear(sum);
        return NULL;
    }
    result = expr_lmpq(sum);
    lmpq_clear(sum);
    return result;
}

static expr_t add_lmpq_lmpz(const lmpq_t q, const lmpz_t z) {
    expr_t result;
    int status;
    lmpq_t sum;

    lmpq_init(sum);
    status = lmpq_add_lmpz(sum, q, z);
    if (unlikely(status)) {
        lmpq_clear(sum);
        return NULL;
    }
    result = expr_lmpq(sum);
    lmpq_clear(sum);
    return result;
}

static expr_t add_lmpq_lmpq(const lmpq_t x, const lmpq_t y) {
    expr_t result;
    int status;
    lmpq_t sum;

    lmpq_init(sum);
    status = lmpq_add(sum, x, y);
    if (unlikely(status)) {
        lmpq_clear(sum);
        return NULL;
    }
    result = expr_lmpq(sum);
    lmpq_clear(sum);
    return result;
}

static expr_t one_add_lmpz(const lmpz_t z) {
    if (lmpz_equal_si(z, -2)) return expr_negative_one;
    return add_lmpz_si(z, 1);
}

static expr_t one_add(expr_t x) {
    switch (expr_type(x)) {
        case EXPR_ZERO:         return expr_one;
        case EXPR_ONE:          return expr_ui(2);
        case EXPR_NEGATIVE_ONE: return expr_zero;
        case EXPR_INF:          return expr_inf;
        case EXPR_NINF:         return expr_ninf;
        case EXPR_CINF:         return expr_cinf;
        case EXPR_NAN:          return expr_nan;
        case EXPR_INTEGER:      return one_add_lmpz(obj_zref(x));
        case EXPR_RATIONAL:     return add_lmpq_si(obj_qref(x), 1);
        default:                return NULL;
    }
}

static expr_t n1_add_lmpz(const lmpz_t z) {
    if (lmpz_equal_si(z, 2)) return expr_one;
    return add_lmpz_si(z, -1);
}

static expr_t n1_add(expr_t x) {
    switch (expr_type(x)) {
        case EXPR_ZERO:         return expr_negative_one;
        case EXPR_ONE:          return expr_zero;
        case EXPR_NEGATIVE_ONE: return expr_si(-2);
        case EXPR_INF:          return expr_inf;
        case EXPR_NINF:         return expr_ninf;
        case EXPR_CINF:         return expr_cinf;
        case EXPR_NAN:          return expr_nan;
        case EXPR_INTEGER:      return n1_add_lmpz(obj_zref(x));
        case EXPR_RATIONAL:     return add_lmpq_si(obj_qref(x), -1);
        default:                return NULL;
    }
}

expr_t expr_add(expr_t x, expr_t y) {
    switch (expr_type(x)) {
        case EXPR_ZERO:
            return expr_assign(y);
        case EXPR_ONE:
            return one_add(y);
        case EXPR_NEGATIVE_ONE:
            return n1_add(y);
        case EXPR_INF:
            switch (expr_type(y)) {
                case EXPR_NAN: return expr_nan;
                case EXPR_NINF: return expr_nan;
                case EXPR_CINF: return expr_cinf;
                default: return expr_inf;
            }
        case EXPR_NINF:
            switch (expr_type(y)) {
                case EXPR_NAN: return expr_nan;
                case EXPR_INF: return expr_nan;
                case EXPR_CINF: return expr_cinf;
                default: return expr_ninf;
            }
        case EXPR_CINF:
            return expr_type(y) == EXPR_NAN ? expr_nan : expr_cinf;
        case EXPR_NAN:
            return expr_nan;
        case EXPR_INTEGER:
            switch (expr_type(y)) {
                case EXPR_ZERO:         return expr_assign(x);
                case EXPR_ONE:          return add_lmpz_si(obj_zref(x), 1);
                case EXPR_NEGATIVE_ONE: return add_lmpz_si(obj_zref(x), -1);
                case EXPR_INTEGER:      return add_lmpz_lmpz(obj_zref(x), obj_zref(y));
                case EXPR_RATIONAL:     return add_lmpq_lmpz(obj_qref(y), obj_zref(x));
                case EXPR_INF:          return expr_inf;
                case EXPR_NINF:         return expr_ninf;
                case EXPR_CINF:         return expr_cinf;
                case EXPR_NAN:          return expr_nan;
                default:                return NULL;
            }
        case EXPR_RATIONAL:
            switch (expr_type(y)) {
                case EXPR_ZERO:         return expr_assign(x);
                case EXPR_ONE:          return add_lmpq_si(obj_qref(x), 1);
                case EXPR_NEGATIVE_ONE: return add_lmpq_si(obj_qref(x), -1);
                case EXPR_INTEGER:      return add_lmpq_lmpz(obj_qref(x), obj_zref(y));
                case EXPR_RATIONAL:     return add_lmpq_lmpq(obj_qref(x), obj_qref(y));
                case EXPR_INF:          return expr_inf;
                case EXPR_NINF:         return expr_ninf;
                case EXPR_CINF:         return expr_cinf;
                case EXPR_NAN:          return expr_nan;
                default:                return NULL;
            }
        default:
            return NULL;
    }
}
