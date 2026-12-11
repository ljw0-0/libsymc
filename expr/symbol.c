#include "impl.h"
#include <string.h>

expr_t expr_symbol(const char *c) {
    size_t len = strlen(c);
    objstr *s = new_s(len);
    if (unlikely(!s)) return NULL;
    set_type(s, expr_label_make(EXPR_SYMBOL, EXPR_STRING))
    memcpy(s->s, c, len+1);
    return (expr_t)s;
}