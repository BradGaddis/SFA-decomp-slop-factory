#include "types.h"

typedef struct {
    u32 a;
    u32 b;
} T;

typedef struct {
    s32 unk0;
    u32 count;
    T *data;
} Vec;

extern void fn_8_3F7E0(Vec *, T *, u32, u32);
extern void fn_8_4C01C(Vec *, T *, T *);

void fn_8_4A0E0(Vec *v, u32 n, u32 p3) {
    if (n > v->count) {
        fn_8_3F7E0(v, v->data + v->count, n - v->count, p3);
    } else if (n < v->count) {
        fn_8_4C01C(v, v->data + n, v->data + v->count);
    }
}
