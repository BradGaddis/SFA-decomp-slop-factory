#include "types.h"

struct T { u32 a[4]; };

extern "C" void fn_8_3B768(void*, void*);
extern "C" void* fn_8_3B57C(void*, void*, int, int);
extern "C" void fn_8_39BB0(void*, int);

extern "C" void fn_8_2710C(void* a, void* b, void* c) {
    T tmp;
    fn_8_3B768(&tmp, b);
    fn_8_3B768(a, fn_8_3B57C(&tmp, c, 0, -1));
    fn_8_39BB0(&tmp, -1);
}
