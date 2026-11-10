#include "types.h"

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    s16 h14;
} Data460;

extern Data460 lbl_18_data_460;
extern const f32 lbl_18_rodata_74;
extern const f32 lbl_18_rodata_90;
extern const f32 lbl_18_rodata_108;
extern const f32 lbl_18_rodata_168;
extern u8 lbl_802B2900[];
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;
extern f32 fn_8003C92C(f32, f32);
extern void fn_800159AC(void *, void *);
extern void fn_8003C754(void *, void *);
extern void fn_8003CFD0(void *, void *);

void fn_18_5C08(u8 *self) {
    u8 *p;
    u8 *q;
    struct {
        s32 x;
        s32 y;
        f32 z;
    } s;

    switch (*(s32 *)(self + 0x34)) {
    case 0:
        fn_800159AC(self + 0xD0, *(u8 **)(self + 0xC0) + 0x40);
        p = *(u8 **)(self + 0xC0);
        q = *(u8 **)(p + 0x104);
        s.y = 0;
        s.x = (s32)(lbl_18_rodata_90 *
                    ((lbl_18_rodata_108 * (*(f32 *)(self + 0x150) * lbl_18_data_460.f00)) +
                     (*(f32 *)(q + 0x100) + *(f32 *)(p + 0x10C))));
        s.z = fn_8003C92C(lbl_18_data_460.f04, lbl_18_data_460.f08);
        fn_8003C754(self + 0x15C, &s);
        *(f32 *)(self + 0x160) = fn_8003C92C(lbl_18_data_460.f0C, lbl_18_data_460.f10);
        *(s32 *)(self + 0x34) += 1;
        break;
    case 1:
        if (*(f32 *)(self + 0x84) > lbl_18_rodata_74) {
            *(f32 *)(self + 0x160) -= lbl_18_rodata_168 * lbl_80385B08;
            *(f32 *)(self + 0x168) += *(f32 *)(self + 0x15C) * lbl_80385B08;
            *(f32 *)(self + 0x16C) += *(f32 *)(self + 0x160) * lbl_80385B08;
            *(f32 *)(self + 0x170) += *(f32 *)(self + 0x164) * lbl_80385B08;
            *(s32 *)(self + 0x90) += (lbl_18_data_460.h14 * lbl_80385AFC) >> 8;
        } else {
            fn_8003CFD0(lbl_802B2900, self);
        }
        break;
    }
}
