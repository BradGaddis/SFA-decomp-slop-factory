#include "types.h"

__declspec(section ".data") extern u8 lbl_802FC100[];
extern u32 lbl_80386AB8;
extern u32 lbl_80386ABC;
extern void fn_8016018C();

void fn_8017CD80(u32 arg0, u32 arg1) {
    u8 *ent;
    u32 n;
    u32 idx;
    u32 n8;
    u32 rem;
    u32 cnt;
    u8 *p;

    if (lbl_80386AB8 == 0U) {
        return;
    }
    if (arg0 >= 0x100U) {
        return;
    }
    if (lbl_80386ABC == 0U) {
        return;
    }
    ent = lbl_802FC100 + (arg0 * 8);
    n = *(u32 *) (4 + ent);
    if (n == 0) {
        return;
    }
    idx = *(u32 *) ent;
    p = (u8 *) lbl_80386AB8 + (idx * 8);
    while (n != 0) {
        if (*(u32 *) (p + 4) == arg1) {
            break;
        }
        p += 8;
        idx += 1;
        n -= 1;
    }
    if (n == 0) {
        return;
    }
    fn_8016018C((u32) (lbl_80386AB8 + (idx * 8)),
                (u32) (lbl_80386AB8 + ((idx + 1) * 8)),
                (lbl_80386ABC - (idx + 1)) * 8);
    arg0 = 0xFF - arg0;
    rem = arg0;
    cnt = arg0;
    *(u32 *) (ent + 4) = *(u32 *) (ent + 4) - 1;
    lbl_80386ABC -= 1;
    ent += 8;
    if (arg0 == 0) {
        return;
    }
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
    while (rem != 0) {
        *(s32 *) ent -= 1;
        ent += 8;
        rem -= 1;
    }
}
