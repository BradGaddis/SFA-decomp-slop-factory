#include "types.h"




#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" u8 lbl_802A3050[];
extern "C" u8 lbl_802A2B60[];
extern "C" const f64 lbl_803870C0;
extern "C" const f32 lbl_803870C8;
extern "C" const f32 lbl_803870B8;
extern "C" const f32 lbl_803870E8;

extern "C" void *memset(void *, s32, u32);
extern "C" s32 fn_80025494(void *);
extern "C" void fn_8009145C(s32, f32 *, s32, s32, f32, f32);
extern "C" void fn_800CDEF4(s32, s32, s32, f32 *, s32, s32);
extern "C" f32 fn_80026E94(u32, s32, f32 *, s32, s32, s32);

typedef struct {
    s32 a;          /* 0x00 */
    f32 b;          /* 0x04 */
    f32 c;          /* 0x08 */
    f32 d;          /* 0x0c */
    f32 e;          /* 0x10 */
    u8 pad[12];     /* 0x14 */
    u8 f;           /* 0x20 */
    u8 pad2[3];     /* 0x21 */
    s32 g;          /* 0x24 */
    s16 h;          /* 0x28 */
    u8 i;           /* 0x2a */
    u8 pad3[1];     /* 0x2b */
} T;

extern "C" f32 fn_80026CA0(s32 arg0, f32 * __restrict arg1, s32 arg2, s32 arg3, s32 arg4) {
    f32 *self = arg1;
    T __attribute__((aligned(16))) sp;
    s32 __attribute__((aligned(16))) k;
    f32 __attribute__((aligned(16))) v;

    memset((void *)((void *)((void *)(&sp))),0,sizeof(sp));
    k = arg3 * 40;
    sp.a = arg0;
    sp.b = *self;
    sp.c = self[1];
    sp.d = self[2];
    sp.e = (f32)*(s16 *)(k + lbl_802A3050 + 6);
    sp.f = 1;
    sp.g = 3952;
    sp.h = (s16)arg3;
    sp.i = 5;
    if (fn_80025494((void *)((void *)((void *)(&sp)))) > 0) {
        fn_8009145C(130, self, 0, 0, lbl_803870C8, lbl_803870B8);
        fn_800CDEF4(0, arg3, 30, self, 0, 1);
        v = (f32)*(s16 *)(lbl_802A3050 + k + 32);
        return v / lbl_803870E8;
    }
    return fn_80026E94(*(u32 *)(lbl_802A2B60 + 400), arg0, self, arg2, arg3, arg4);
}
