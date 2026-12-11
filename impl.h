#include "symc.h"

#if defined(__GNUC__) || defined(__clang__)
# define likely(x)   __builtin_expect(!!(x), 1)
# define unlikely(x) __builtin_expect(!!(x), 0)
#else
# define likely(x)   (x)
# define unlikely(x) (x)
#endif

/* ------ Object ------ */

typedef struct {
    unsigned int type;
    unsigned int refcount;
} object;

/* ------ Symbol ------ */

typedef struct {
    object obj;
    char s[];
} objstr;

#define obj_s(ex)  (((objstr*)(ex))->s)

#define new_s(len) malloc(sizeof(objstr)+(len)+1)

/* ------ Integer ------ */

typedef struct {
    object obj;
    lmpz z;
} objmpz;

#define obj_z(ex)     (((objmpz*)(ex))->z)
#define obj_zref(ex)  (&((objmpz*)(ex))->z)

#define new_z         malloc(sizeof(objmpz))

/* ------ Rational ------ */

typedef struct {
    object obj;
    lmpq q;
} objmpq;

#define obj_q(ex)     (((objmpq*)(ex))->q)
#define obj_qref(ex)  (&((objmpq*)(ex))->q)

#define new_q         malloc(sizeof(objmpq))

#define set_type(p, t) p->obj.type = t; p->obj.refcount = 1;
#define new_type(p, t, stru) p = malloc(sizeof(stru)); if (unlikely(!p)) {return NULL;} set_type(p, t)

#define expr_refcount(ex) (((object*)(ex))->refcount)