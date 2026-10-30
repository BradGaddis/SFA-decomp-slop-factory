#include "types.h"

extern u8 *lbl_9_bss_260;
extern u8 lbl_802B2900[];
extern s8 lbl_80386148;
extern u8 lbl_80385B2C[];
extern const f32 lbl_9_rodata_CC;
extern const f32 lbl_9_rodata_D0;

u32 fn_800C54D8(void);
s32 fn_800C5564(void);
void fn_800C53EC(u32 a, void *p);
void fn_9_61C(void);
u32 fn_8001A128(void);
void fn_8001A24C(void);
void fn_800C6808(void *p, s32 a);
void fn_8017BC00(void);
void fn_8003CE84(void *p, void *q);
void fn_8003CFD0(void *p, void *q);

void fn_9_42C(u8 *obj) {
    u32 v;

    if (*(s16 *) (obj + 0x4C) != 0) {
        *(u16 *) (obj + 0x06) &= ~1;
        if (*(u16 *) (obj + 0x08) != 0) {
            return;
        }
        if (lbl_80386148 != 0 && fn_800C5564() == 0) {
            return;
        }
        v = fn_800C54D8();
        *(u32 *) (lbl_9_bss_260 + 0xD8) =
            *(u32 *) (lbl_9_bss_260 + 0xD4) + v;
        fn_800C53EC(*(u32 *) (lbl_9_bss_260 + 0xD4), fn_9_61C);
        fn_800C53EC(*(u32 *) (lbl_9_bss_260 + 0xD8), fn_9_61C);
        fn_800C53EC(*(u32 *) (lbl_9_bss_260 + 0xD8), fn_9_61C);
        v = fn_8001A128();
        *(u32 *) (obj + 0x3C) = v;
        *(u32 *) (obj + 0x38) = v;
        *(f32 *) (obj + 0x44) = lbl_9_rodata_CC;
        *(u32 *) (obj + 0x40) = 0x1E;
        if (*(s16 *) (obj + 0x4A) != 0) {
            *(u16 *) (obj + 0x06) |= 1;
            fn_800C6808(obj, 0);
        }
        *(u16 *) (obj + 0x4C) = 0;
        return;
    }
    *(u16 *) (obj + 0x06) |= 1;
    fn_8001A24C();
    v = fn_8001A128();
    *(u32 *) (obj + 0x3C) = v;
    if (*(s32 *) (obj + 0x38) > 0) {
        *(f32 *) (obj + 0x44) = lbl_9_rodata_D0
            - (f32) (*(s32 *) (obj + 0x3C)) / (f32) (*(s32 *) (obj + 0x38));
    } else {
        *(f32 *) (obj + 0x44) = lbl_9_rodata_D0;
    }
    if (*(s32 *) (obj + 0x3C) <= 0) {
        *(u32 *) (obj + 0x40) -= 1;
    }
    if (*(s32 *) (obj + 0x40) <= 0) {
        fn_8017BC00();
        fn_8003CE84(lbl_802B2900, obj);
        fn_8003CFD0(lbl_802B2900, obj);
        lbl_80385B2C[1] &= ~4;
    }
}
