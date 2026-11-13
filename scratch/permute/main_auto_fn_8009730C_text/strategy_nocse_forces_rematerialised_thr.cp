#include "types.h"

extern "C" s32 fn_80015AFC(s32);
extern "C" void fn_800679D4(s32);
extern "C" void fn_80067A14(s32);
extern "C" void fn_80096F04(u32);

__declspec(section ".data") extern u8 lbl_802344E0;
__declspec(section ".data") extern u8 lbl_802CF7A0;

extern "C" s32 lbl_80385AFC;
extern "C" f32 lbl_80385B00;
extern "C" const f32 lbl_803886F4;
extern "C" const f32 lbl_80388718;

extern "C" u32 fn_8009730C(u32 arg0) {
    u8 *p;
    u8 *q;
    s32 i;
    s32 j;
    s32 count;
    s32 k;
    s8 idx0;
    u8 idx1;
    u8 *cell;
    u32 old;

    if (*(s16 *) (arg0 + 0x102) != 0) {
        fn_800679D4(*(s16 *) (arg0 + 0x10A));
        if (*(s16 *) (arg0 + 0x104) < *(s16 *) (arg0 + 0x106)) {
            fn_80096F04(arg0 + 0x114);
            *(s16 *) (arg0 + 0x104) = (s16) (*(s16 *) (arg0 + 0x104) + 1);
        }
    } else {
        fn_80067A14(*(s16 *) (arg0 + 0x10A));
        if (*(s16 *) (arg0 + 0x104) > 0) {
            count = 0;
            p = &lbl_802CF7A0;
            for (i = 5; i >= 0; i--) {
                u8 *q = p;
                for (j = 4; j >= 0; j--) {
                    if (*(s8 *) (arg0 + i * 0x3C + j * 0xC + 0x11C) == 3) {
                        q[0] = (u8) j;
                        count += 1;
                        p += 2;
                        q[1] = (u8) i;
                        q += 2;
                        keep the source, add -opt nocse so 0x10 is reloaded per chain {
                            j = -1;
                            i = j;
                        }
                    }
                }
            }
            if (count > 0) {
                k = ((s32) (count * fn_80015AFC(2U)) >> 8) * 2;
                idx0 = ((s8 *) &lbl_802CF7A0)[k];
                idx1 = *((u8 *) (&lbl_802CF7A0 + k + 1));
                cell = (u8 *) (arg0 + idx1 * 0x3C + idx0 * 0xC);
                cell[0x11D] = 0;
                cell[0x11C] = *(&lbl_802344E0 + idx1 * 5 + idx0);
            }
            *(s16 *) (arg0 + 0x104) = (s16) (*(s16 *) (arg0 + 0x104) - 1);
        }
    }
    {
        u32 base = arg0;
        s32 n;
        for (n = 0; n < 6; n++) {
            f32 v;
            v = *(f32 *) (base + 0x114);
            *(f32 *) (base + 0x114) = (f32) ((lbl_80385B00 * (lbl_803886F4 * ((f32) (s8) * (u8 *) (base + 0x11D) - v))) + v);
            v = *(f32 *) (base + 0x118);
            *(f32 *) (base + 0x118) = (f32) ((lbl_80385B00 * (lbl_80388718 * ((f32) (s8) * (u8 *) (base + 0x11D) - v))) + v);
            v = *(f32 *) (base + 0x120);
            *(f32 *) (base + 0x120) = (f32) ((lbl_80385B00 * (lbl_803886F4 * ((f32) (s8) * (u8 *) (base + 0x129) - v))) + v);
            v = *(f32 *) (base + 0x124);
            *(f32 *) (base + 0x124) = (f32) ((lbl_80385B00 * (lbl_80388718 * ((f32) (s8) * (u8 *) (base + 0x129) - v))) + v);
            v = *(f32 *) (base + 0x12C);
            *(f32 *) (base + 0x12C) = (f32) ((lbl_80385B00 * (lbl_803886F4 * ((f32) (s8) * (u8 *) (base + 0x135) - v))) + v);
            v = *(f32 *) (base + 0x130);
            *(f32 *) (base + 0x130) = (f32) ((lbl_80385B00 * (lbl_80388718 * ((f32) (s8) * (u8 *) (base + 0x135) - v))) + v);
            v = *(f32 *) (base + 0x138);
            *(f32 *) (base + 0x138) = (f32) ((lbl_80385B00 * (lbl_803886F4 * ((f32) (s8) * (u8 *) (base + 0x141) - v))) + v);
            v = *(f32 *) (base + 0x13C);
            *(f32 *) (base + 0x13C) = (f32) ((lbl_80385B00 * (lbl_80388718 * ((f32) (s8) * (u8 *) (base + 0x141) - v))) + v);
            v = *(f32 *) (base + 0x144);
            *(f32 *) (base + 0x144) = (f32) ((lbl_80385B00 * (lbl_803886F4 * ((f32) (s8) * (u8 *) (base + 0x14D) - v))) + v);
            v = *(f32 *) (base + 0x148);
            *(f32 *) (base + 0x148) = (f32) ((lbl_80385B00 * (lbl_80388718 * ((f32) (s8) * (u8 *) (base + 0x14D) - v))) + v);
            base += 0x3C;
        }
    }
    old = *(u32 *) (arg0 + 0x10C);
    *(u32 *) (arg0 + 0x10C) = old + lbl_80385AFC;
    return old;
}
