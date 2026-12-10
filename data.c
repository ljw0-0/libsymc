#include "symc.h"

int libsymc_errno = 0;

#define single(nm, tp) unsigned int libsymc_expr_##nm = expr_label_make(EXPR_##tp, EXPR_SINGLETON);

single(zero, ZERO)
single(one, ONE)
single(negative_one, NEGATIVE_ONE)
single(inf, INF)
single(ninf, NINF)
single(cinf, CINF)
single(nan, NAN)