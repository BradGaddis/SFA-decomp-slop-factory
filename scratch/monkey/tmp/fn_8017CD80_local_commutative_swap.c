#include "types.h"

__declspec(section ".data") extern u8 lbl_802FC100[];
extern u32 lbl_80386AB8;
extern u32 lbl_80386ABC;
extern void fn_8016018C();

void fn_8017CD80(u32 arg0, u32 arg1) {
    if ((lbl_80386AB8 != 0U) && (arg0 < 0x100U) && (lbl_80386ABC != 0U)) {
        u8 *ent = lbl_802FC100 + (arg0 * 8);
        u32 n = *(u32 *) (4 + ent);

        if (n != 0) {
            u32 idx = *(u32 *) ent;
            u8 *p = (u8 *) lbl_80386AB8 + (idx * 8);

            while (n != 0) {
                if (*(u32 *) (4 + p) == arg1) {
                    break;
                }
                p += 8;
                idx += 1;
                n -= 1;
            }
            if (n != 0) {
                u32 next = idx + 1;
                u32 cnt;
                u32 rem;
                u32 n8;

                fn_8016018C((u32) (lbl_80386AB8 + (idx * 8)),
                            (u32) (lbl_80386AB8 + (next * 8)),
                            (lbl_80386ABC - next) * 8);
                arg0 = 0xFF - arg0;
                rem = arg0;
                *(u32 *) (ent + 4) = *(u32 *) (ent + 4) - 1;
                lbl_80386ABC -= 1;
                if (arg0 != 0) {
                    ent += 8;
                    n8 = arg0 >> 3;
                    while (n8 != 0) {
                        *(s32 *) (ent + 0x00) -= 1;
                        *(s32 *) (ent + 0x08) -= 1;
                        *(s32 *) (ent + 0x10) -= 1;
                        *(s32 *) (ent + 0x18) -= 1;
                        *(s32 *) (ent + 0x20) -= 1;
                        *(s32 *) (ent + 0x28) -= 1;
                        *(s32 *) (ent + 0x30) -= 1;
                        *(s32 *) (ent + 0x38) -= 1;
                        ent += 0x40;
                        n8 -= 1;
                    }
                    rem &= 7;
                    if (rem != 0) {
                        while (rem != 0) {
                            *(s32 *) ent -= 1;
                            ent += 8;
                            rem -= 1;
                        }
                    }
                }
            }
        }
    }
}
