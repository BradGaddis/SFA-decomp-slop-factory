#include "types.h"

extern "C" M2C_UNK fn_8003CE84(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80160030(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" u8 *lbl_80386424;
extern "C" s32 lbl_80386428;
extern "C" const f32 lbl_8038A568;

extern "C" void fn_80114CD8(void)
{
    u8 *p;
    u8 *q;
    s32 i;
    f32 f;

    p = lbl_80386424;
    if (p == NULL) {
        return;
    }
    for (i = 0; i < lbl_80386428; i++) {
        if ((*(u16 *) p & 0x8000) && (q = *(u8 **) (p + 4)) != NULL) {
            if (*(u32 *) q == *(u32 *) (p + 8)) {
                fn_8003CE84((u32) &lbl_802B2900, (u32) q);
                fn_8003CFD0((u32) &lbl_802B2900, (u32) *(u8 **) (p + 4));
            }
            *(u16 *) p = (u16) (*(u16 *) p | 0x2000);
        }
        p += 0x40;
    }
    p = lbl_80386424;
    f = lbl_8038A568;
    for (i = 0; i < lbl_80386428; i++) {
        *(s16 *) (p + 0x00) = 0;
        *(s16 *) (p + 0x02) = 0;
        *(s32 *) (p + 0x04) = 0;
        *(s32 *) (p + 0x08) = -1;
        *(s16 *) (p + 0x0C) = 0;
        *(s16 *) (p + 0x0E) = 0;
        *(f32 *) (p + 0x18) = f;
        *(f32 *) (p + 0x14) = f;
        *(f32 *) (p + 0x10) = f;
        *(s32 *) (p + 0x28) = 0;
        *(s32 *) (p + 0x24) = 0;
        *(s32 *) (p + 0x20) = 0;
        *(s16 *) (p + 0x2C) = 0;
        *(s32 *) (p + 0x30) = 0;
        *(s16 *) (p + 0x38) = 0;
        *(f32 *) (p + 0x34) = f;
        *(s32 *) (p + 0x3C) = 0;
        p += 0x40;
    }
    fn_80160030((s32) lbl_80386424);
    lbl_80386424 = 0;
    lbl_80386428 = 0;
}
