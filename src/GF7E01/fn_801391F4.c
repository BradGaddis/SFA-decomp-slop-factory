#include "types.h"

extern u32 lbl_80386560;
extern u32 lbl_80386564;
extern u32 lbl_80386568;
extern s32 EXILock(u32, u32, u32);
extern s32 EXISelect(u32, u32, u32);
extern s32 EXIImm(u32, void *, u32, u32, u32);
extern s32 EXISync(u32);
extern s32 EXIDeselect(u32);
extern s32 EXIUnlock(u32);

u32 fn_801391F4(char * buf, u32 len) {
    char * p;
    u32 cmd;
    u32 st;
    s32 r0;
    s32 size;
    u32 n;
    u32 err;
    if (lbl_80386568 != 0xA5FF005A) {
        return 2;
    }
    if (EXILock(lbl_80386560, lbl_80386564, 0) == 0) {
        return 0;
    }
    p = buf;
    while ((u32) (p - buf) < len) {
        if (*p == 0xA) {
            *p = 0xD;
        }
        p++;
    }
    cmd = 0xA0010000;
    err = 0;
    while (len != 0) {
        if (EXISelect(lbl_80386560, lbl_80386564, 3) == 0) {
            r0 = -1;
        } else {
            st = 0x20010000;
            EXIImm(lbl_80386560, &st, 4, 1, 0);
            EXISync(lbl_80386560);
            EXIImm(lbl_80386560, &st, 1, 0, 0);
            EXISync(lbl_80386560);
            EXIDeselect(lbl_80386560);
            r0 = 0x10 - (st >> 24);
        }
        size = r0;
        if (size < 0) {
            err = 3;
            break;
        }
        if (size < 12 && size < len) {
            continue;
        }
        if (EXISelect(lbl_80386560, lbl_80386564, 3) == 0) {
            err = 3;
            break;
        }
        EXIImm(lbl_80386560, &cmd, 4, 1, 0);
        EXISync(lbl_80386560);
        while (size != 0 && len != 0) {
            if (size < 4 && size < len) {
                break;
            }
            n = (len < 4) ? len : 4;
            EXIImm(lbl_80386560, buf, n, 1, 0);
            buf += n;
            len -= n;
            size -= n;
            EXISync(lbl_80386560);
        }
        EXIDeselect(lbl_80386560);
    }
    EXIUnlock(lbl_80386560);
    return err;
}
