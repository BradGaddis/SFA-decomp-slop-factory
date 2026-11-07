#include "types.h"

typedef struct { u32 x, y, z; } V3;

extern u32 fn_80122B14(void);
extern u32 fn_80065284(u32, u32, u32, u32, f32);
extern void fn_80124060(void *, void *, s32, f32);
extern void fn_801227AC(void *, V3 *, f32);
extern void fn_80123D9C(void *, u32, s32, s32);
extern void fn_80121C0C(void *, void *, s32);
extern void fn_8003CFD0(void *, void *);
extern u8 lbl_80223CE8[];
extern u8 lbl_802B2900[];
extern V3 lbl_12_rodata_4E8;
extern f32 lbl_12_rodata_5A8[];

void fn_12_C2C4(u8 *arg0) {
    V3 v __attribute__((aligned(16)));
    u8 buf[0x40];
    u16 flags;

    if (fn_80122B14() != 0 && *(s8 *) (arg0 + 0xFE) == 1) {
        flags = *(u16 *) (arg0 + 0x100);
        if (!(flags & 0x4000)) {
            if ((flags & 0x8) &&
                (fn_80065284((u32) (arg0 + 0x80), (u32) buf, (u32) arg0, 0x1020,
                             *(f32 *) (lbl_80223CE8 + 0xBD8)),
                 *(s16 *) buf >= 0)) {
                *(u16 *) (arg0 + 0x100) |= 0x6000;
            } else {
                fn_80124060(arg0, arg0 + 0x80, 0x3F, *(f32 *) (lbl_80223CE8 + 0xBD8));
                v = lbl_12_rodata_4E8;
                fn_801227AC(arg0, &v, lbl_12_rodata_5A8[0]);
            }
        }
    }
    flags = *(u16 *) (arg0 + 0x100);
    if (flags & 0x4000) {
        if (flags & 0x2000) {
            fn_80123D9C(arg0 + 0x80, *(u32 *) (arg0 + 0xA8), 0x39, 0x230);
            fn_80121C0C(arg0 + 0x80, arg0 + 0x110, 2);
            *(u16 *) (arg0 + 0x100) &= ~0x2000;
        } else {
            fn_8003CFD0(lbl_802B2900, arg0);
        }
    }
}
