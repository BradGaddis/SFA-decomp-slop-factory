#include "types.h"

extern u8 lbl_802A2B60[];
extern u8 lbl_802A2E54[];
extern u8 lbl_4_data_88[];

__declspec(section ".rodata") extern const f64 lbl_4_rodata_D8;
__declspec(section ".rodata") extern const f32 lbl_4_rodata_E0;
__declspec(section ".rodata") extern const f32 lbl_4_rodata_E4;
__declspec(section ".rodata") extern const f64 lbl_4_rodata_E8;
__declspec(section ".rodata") extern const f32 lbl_4_rodata_B0;
__declspec(section ".rodata") extern const f32 lbl_4_rodata_BC;

void *fn_80058D40(void *a, void *b, s32 c, s32 d, s32 e);
void fn_80058FB0(void *a, void *b, s32 c, s32 d);
void fn_4_1BCC(void);
void fn_4_1A70(void);

void fn_4_18E4(u8 *self, s32 a, s32 b) {
    u8 *p;
    u8 *d;
    u8 *c;

    c = lbl_802A2B60;
    d = lbl_802A2E54;
    if (c[0x153] == d[7]) {
        p = (u8 *)fn_80058D40(self, lbl_4_data_88, 2, 0x01020004, 0x140);
    } else {
        p = (u8 *)fn_80058D40(self, lbl_4_data_88 + 0xA0, 2, 0x01020004, 0x140);
    }
    if (p == NULL) {
        return;
    }
    *(void **)(p + 0x20) = (void *)fn_4_1BCC;
    *(void **)(p + 0x2C) = (void *)fn_4_1A70;
    if (c[0x153] == d[7]) {
        *(f32 *)(p + 0x50) = 48.0f * (f32)a;
    } else {
        *(f32 *)(p + 0xA0) = 64.0f * (f32)lbl_802A2E54[0x14 + a];
    }
    fn_80058FB0(p + 0xE0, lbl_4_data_88 + ((b + 2) << 5), 1, 0x01020004);
    *(s32 *)(p + 0x38) = 3;
    *(s32 *)(p + 0x3C) = b;
    *(s32 *)(p + 0x130) = a;
    *(f32 *)(p + 0x134) = lbl_4_rodata_B0;
    *(f32 *)(p + 0x138) = lbl_4_rodata_BC;
}
