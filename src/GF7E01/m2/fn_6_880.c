#include "types.h"

extern const f32 lbl_6_rodata_510[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385B2C[];

void fn_8001A24C(void);
u32 fn_800C5468(void);
void fn_8017BC00(void);
void fn_80176218(s32 a);
void fn_8003CE84(void *p, void *q);
void fn_8003CFD0(void *p, void *q);

void fn_6_880(u8 *obj) {
    fn_8001A24C();
    *(u32 *) (obj + 0x3C) = fn_800C5468();
    *(f32 *) (obj + 0x44) = lbl_6_rodata_510[0]
        - (f32) (*(s32 *) (obj + 0x3C)) / (f32) (*(s32 *) (obj + 0x38));
    if (*(s32 *) (obj + 0x3C) == 0) {
        *(u32 *) (obj + 0x40) -= 1;
    }
    if (*(s32 *) (obj + 0x40) <= 0) {
        fn_8017BC00();
        fn_80176218(3);
        fn_8003CE84(lbl_802B2900, obj);
        fn_8003CFD0(lbl_802B2900, obj);
        lbl_80385B2C[1] &= ~4;
    }
}
