#include "types.h"

extern u8 lbl_802A2B60[];
extern u8 lbl_8029A8B0[];
extern const f32 lbl_80387A98;
extern const f32 lbl_80387AB4;
extern const f32 lbl_80385AF8;
extern const f32 lbl_80387AB0;
extern const f32 lbl_80387AAC;
extern const f32 lbl_80387AC4;
extern const f32 lbl_80387AE4;
extern const f64 lbl_80387AC8;
extern u32 fn_800A0984(s32, s32);
extern f32 fn_8015EFD0(void);

void fn_80058A14(u8 *arg0)
{
    u8 *r31;
    s32 st;
    s32 v;
    s32 *tbl;
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;

    r31 = *(u8 **) (arg0 + 0x10);
    st = *(s32 *) (arg0 + 0x34);
    switch (st) {
    case 0:
        *(u32 *) (arg0 + 0xE4) = 0;
        *(u32 *) (arg0 + 0xE8) = 0;
        *(f32 *) (arg0 + 0xCC) = lbl_80387A98;
        *(u32 *) (r31 + 0x40) = 0;
        *(s32 *) (arg0 + 0x34) = *(s32 *) (arg0 + 0x34) + 1;
        break;
    case 1:
        if ((*(u16 *) (lbl_802A2B60 + 0x148) & 0x100) != 0) {
            break;
        }
        if (fn_800A0984(*(s32 *) (arg0 + 0xE0), 8) != 0
            || fn_800A0984(*(s32 *) (arg0 + 0xE0), 4) != 0) {
            *(u32 *) (arg0 + 0xE8) = 0;
            *(s32 *) (arg0 + 0xE4) = 1 - *(s32 *) (arg0 + 0xE4);
        }
        f1 = lbl_80387AB4;
        f0 = lbl_80385AF8;
        f2 = lbl_80387AB0;
        f0 = f1 / f0;
        v = *(s32 *) (arg0 + 0xE8);
        f0 = f2 * f0;
        v = v + (s32) f0;
        *(s32 *) (arg0 + 0xE8) = v;
        f1 = fn_8015EFD0();
        f2 = lbl_80387AAC;
        f0 = f2 * f1 + f2;
        *(f32 *) (arg0 + 0xCC) = f0;
        tbl = (s32 *) lbl_8029A8B0;
        v = tbl[*(s32 *) (arg0 + 0xE0) * 0x26 + 4];
        if ((v & 0x100) != 0) {
            if (*(s32 *) (arg0 + 0xE4) == 1) {
                *(f32 *) (arg0 + 0xCC) = f2;
                *(u32 *) (r31 + 0x38) = 0;
                *(u32 *) (r31 + 0x44) = 1;
                *(s32 *) (arg0 + 0x34) = *(s32 *) (arg0 + 0x34) + 1;
                break;
            }
        }
        if ((v & 0x1300) != 0) {
            *(u32 *) (r31 + 0x3C) = 1;
        }
        break;
    case 2:
        *(u32 *) (r31 + 0x40) = 1;
        if ((*(u16 *) (lbl_802A2B60 + 0x148) & 0x100) != 0) {
            break;
        }
        if (fn_800A0984(*(s32 *) (arg0 + 0xE0), 2) != 0
            || fn_800A0984(*(s32 *) (arg0 + 0xE0), 1) != 0) {
            *(s32 *) (r31 + 0x44) = 1 - *(s32 *) (r31 + 0x44);
        }
        tbl = (s32 *) lbl_8029A8B0;
        v = tbl[*(s32 *) (arg0 + 0xE0) * 0x26 + 4];
        if ((v & 0x100) != 0) {
            if (*(s32 *) (r31 + 0x44) == 0) {
                *(u8 *) (lbl_802A2B60 + 0x14C) = 1;
                break;
            }
        }
        if ((v & 0x1300) != 0) {
            *(u32 *) (r31 + 0x38) = 1;
            *(s32 *) (arg0 + 0x34) = 0;
        }
        break;
    default:
        break;
    }
    *(f32 *) (arg0 + 0x40) = *(f32 *) (r31 + 0x48);
    *(f32 *) (arg0 + 0x44) = *(f32 *) (r31 + 0x4C);
    *(f32 *) (arg0 + 0x90) = *(f32 *) (r31 + 0x48);
    f3 = lbl_80387AE4;
    f0 = *(f32 *) (r31 + 0x4C) - lbl_80387AC4;
    *(f32 *) (arg0 + 0x94) = f3 * (f32) (*(s32 *) (arg0 + 0xE4)) + f0;
}
