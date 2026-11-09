#include "types.h"
typedef struct { f32 v[6]; } Mat6;
void fn_8_51470(void *self, u8 *arg1, f32 *arg2) {
    f32 *a = (f32 *)(arg1 + 8);
    void *obj = *(void **)((u8 *)self + 0xf4);
    Mat6 out;
    f32 r0 = arg2[0]*a[0] + arg2[1]*a[2];
    f32 r1 = arg2[0]*a[1] + arg2[1]*a[3];
    f32 r2 = arg2[2]*a[0] + arg2[3]*a[2];
    f32 r3 = arg2[2]*a[1] + arg2[3]*a[3];
    f32 r4 = arg2[0]*a[4] + arg2[1]*a[5] + arg2[4];
    f32 r5 = arg2[2]*a[4] + arg2[3]*a[5] + arg2[5];
    out.v[0]=r0; out.v[1]=r1; out.v[2]=r2; out.v[3]=r3; out.v[4]=r4; out.v[5]=r5;
    (*(void (**)(void *, u8 *, Mat6 *))(*(u32 *)obj + 0x14))(obj, arg1, &out);
}
