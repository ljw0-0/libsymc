#ifndef LIBSYMC_H
#define LIBSYMC_H
#include "lmp.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ------ ERRNO ------ */

extern int libsymc_errno;

/* ------ CONSTANT ------ */

extern unsigned int libsymc_expr_zero;
extern unsigned int libsymc_expr_one;
extern unsigned int libsymc_expr_negative_one;
extern unsigned int libsymc_expr_inf;
extern unsigned int libsymc_expr_ninf;
extern unsigned int libsymc_expr_cinf;
extern unsigned int libsymc_expr_nan;

/* ------ EXPR ------ */

typedef unsigned int *expr_t;

#define EXPR_FMT_BITS 4

enum {
    EXPR_ZERO,
    EXPR_ONE,
    EXPR_NEGATIVE_ONE,
    EXPR_INF,
    EXPR_NINF,
    EXPR_CINF,
    EXPR_NAN,
    EXPR_INTEGER,
    EXPR_RATIONAL,
    EXPR_ADD,
    EXPR_MUL,
    EXPR_POW,
    EXPR_EXP,
    EXPR_LOG,
};

enum {
    EXPR_SINGLETON,
    EXPR_MPZ,
    EXPR_MPQ,
    EXPR_UNARY,
    EXPR_BINARY,
    EXPR_TERNARY,
    EXPR_FORMATS,
};

#define expr_label_format(label)       ((label) & ((1<<EXPR_FMT_BITS)-1))
#define expr_label_type(label)         ((label) >> EXPR_FMT_BITS)
#define expr_label_make(type, format)  ((type) << EXPR_FMT_BITS | (format))

#define expr_format(ex)  expr_label_format(*(ex))
#define expr_type(ex)    expr_label_type(*(ex))

/* memory */

void expr_clear(expr_t ex);

/* set */

#define expr_zero          (&libsymc_expr_zero)
#define expr_one           (&libsymc_expr_one)
#define expr_negative_one  (&libsymc_expr_negative_one)
#define expr_inf           (&libsymc_expr_inf)
#define expr_ninf          (&libsymc_expr_ninf)
#define expr_cinf          (&libsymc_expr_cinf)
#define expr_nan           (&libsymc_expr_nan)

expr_t expr_si(slimb_t d);
expr_t expr_ui(limb_t d);

expr_t expr_lmpz(const lmpz_t z);
expr_t expr_lmpq(const lmpq_t q);

/* Returns a heap-allocated string; the caller must free it. */
char *expr_get_str(expr_t ex);

#ifdef __cplusplus
}
#endif

#endif