#include "symc.h"

#if defined(__GNUC__) || defined(__clang__)
# define likely(x)   __builtin_expect(!!(x), 1)
# define unlikely(x) __builtin_expect(!!(x), 0)
#else
# define likely(x)   (x)
# define unlikely(x) (x)
#endif

typedef struct {
    unsigned int type;
    unsigned int refcount;
} object;

typedef struct {
    object obj;
    lmpz z;
} mpz;

typedef struct {
    object obj;
    lmpq q;
} mpq;

#define set_type(p, t) p->obj.type = t; p->obj.refcount = 1;
#define new_type(p, t, stru) p = malloc(sizeof(stru)); if (unlikely(!p)) return NULL; set_type(p, t)