#include "types.h"
typedef union { f64 d; u32 w[2]; } DCast;
f64 fn_801FF5A0(f64 x, f64 y) {
    DCast b;
    DCast a;
    a.d = x;
    b.d = y;
    a.w[0] = (a.w[0] & 0x7FFFFFFF) | (b.w[0] & 0x80000000);
    return a.d;
}
