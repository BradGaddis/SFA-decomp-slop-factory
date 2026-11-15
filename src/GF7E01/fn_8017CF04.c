#include "types.h"

__declspec(section ".data") extern u8 lbl_802FC100[];
extern u32 lbl_80386AB8;
extern u32 lbl_80386ABC;
extern void fn_8016018C();

void fn_8017CF04(u32 arg0) {
    u8 *ent;
    u32 off;
    u32 cnt;
    u32 end;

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
    cnt = *(u32 *) (4 + ent);
    if (cnt == 0) {
        return;
    }
    off = *(u32 *) ent;
    end = off + cnt;
    fn_8016018C((u32) (lbl_80386AB8 + (off * 8)),
                (u32) (lbl_80386AB8 + (end * 8)),
                (lbl_80386ABC - end) * 8);
    cnt = *(u32 *) (4 + ent);
    arg0 = 0xFF - arg0;
    *(u32 *) (ent + 4) = 0;
    lbl_80386ABC = lbl_80386ABC - cnt;
    ent += 8;
    while (arg0 != 0) {
        *(s32 *) ent -= cnt;
        ent += 8;
        arg0 -= 1;
    }
}
