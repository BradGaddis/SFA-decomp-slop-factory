#include "types.h"

typedef struct { f32 x, y, z; } V3;

extern u8 lbl_802B2900[];
extern f32 lbl_8021D22C[];
extern f32 lbl_80385B08;
extern f32 lbl_12_rodata_870;
extern f32 lbl_12_rodata_87C;
extern f32 lbl_12_rodata_8A8;
extern void fn_80106FBC(void *);
extern u32 fn_80122B14(u8 *);
extern void fn_80123974(V3 *, void *, u8);
extern void fn_800131C4(V3 *, V3 *, V3 *);
extern void fn_800679D4(s32);
extern void fn_80067A14(s32);
extern void fn_8003CFD0(void *, void *);

void fn_12_13348(u8 *arg0) {
    f32 dst[32] __attribute__((aligned(16)));
    f32 m[9];
    V3 v;
    u16 f;

    fn_80106FBC(dst);
    fn_80122B14(arg0);
    if (*(s8 *) (arg0 + 0xFE) == 1) {
        *(s32 *) (arg0 + 0x90) = (s32) ((f32) *(s32 *) (arg0 + 0x90) +
                                        lbl_12_rodata_8A8 * lbl_80385B08);
        fn_80123974((V3 *) m, arg0 + 0x90, *(u8 *) (arg0 + 0xAC));
        v.x = lbl_12_rodata_870;
        v.y = lbl_12_rodata_870;
        v.z = lbl_12_rodata_87C;
        fn_800131C4(&v, &v, (V3 *) m);
        *(f32 *) (arg0 + 0x110) = v.x;
        *(f32 *) (arg0 + 0x114) = v.y;
        *(f32 *) (arg0 + 0x118) = v.z;
    }
    f = *(u16 *) (arg0 + 0x100);
    if (f & 0x100) {
        if (*(s32 *) (arg0 + 0x1F8) >= 0) {
            fn_800679D4(*(s32 *) (arg0 + 0x1F8));
        }
    } else {
        if (*(s32 *) (arg0 + 0x1F8) >= 0) {
            fn_80067A14(*(s32 *) (arg0 + 0x1F8));
        }
    }
    if (*(s32 *) (dst + 0x1B) - *(s16 *) (arg0 + 0x1FC) > 4) {
        *(u16 *) (arg0 + 0x100) |= 0x4000;
    }
    if (*(u16 *) (arg0 + 0x100) & 0x4000) {
        fn_8003CFD0(lbl_802B2900, arg0);
    }
}
