#include "types.h"

M2C_UNK memcpy(s32, s32, s32);
M2C_UNK memset(void *, s32, s32);

__declspec(section ".data") extern u8 lbl_802A2D20[];
__declspec(section ".data") extern u8 lbl_802A2DFC[];

void fn_8001DF1C(void) {
    u8 *dst;
    u8 *src;
    u8 *pae;
    s32 a;
    s16 b;
    f32 c;
    s32 i;

    *(u8 *) (lbl_802A2D20 + 0xA8) = 0;
    *(s16 *) (lbl_802A2D20 + 0xAA) = 0;
    *(s16 *) (lbl_802A2D20 + 0xAC) = 0;
    memset(lbl_802A2D20 + 0x24, 0, 0x80);
    pae = lbl_802A2D20 + 0xAE;
    memset(pae, 0, 4);
    src = lbl_802A2DFC;
    a = *(s32 *) (src + 0);
    b = *(s16 *) (src + 4);
    c = *(f32 *) (src + 8);
    i = 0;
    dst = lbl_802A2D20;
    *(s32 *) (dst + 0xBC) = i;
    *(s32 *) (dst + 0xC0) = i;
    *(s32 *) (dst + 0xC4) = i;
    *(s32 *) (dst + 0xC8) = i;
    *(u8 *) (dst + 0x20) = i;
    *(u8 *) (dst + 0x21) = i;
    *(s32 *) (dst + 0xC) = a;
    *(s16 *) (dst + 0x18) = b;
    *(f32 *) (dst + 0x1C) = c;
    for (i = 0; i < 8; i++) {
        memset(dst + 0x24, 0, 0x10);
        *(u8 *) (dst + 0x25) = *(u8 *) (src + 0xC);
        *(u8 *) (dst + 0x27) = *(u8 *) (src + 0xD);
        *(s16 *) (dst + 0x28) = *(s16 *) (src + 0xE);
        *(s16 *) (dst + 0x2A) = *(s16 *) (src + 0x10);
        src += 6;
        dst += 0x10;
        i += 1;
    } while (i < 8);
    *(u8 *) pae = *(u8 *) (lbl_802A2DFC + 0x3C);
    *(u8 *) (lbl_802A2D20 + 0xAF) = *(u8 *) (lbl_802A2DFC + 0x3D);
    *(u8 *) (lbl_802A2D20 + 0xB0) = *(u8 *) (lbl_802A2DFC + 0x3E);
}
