#include "types.h"
extern s32 fn_8013E710(void *, void *, s32, s32, s32, s32);
extern s32 DVDCheckDisk(void);
extern s32 DVDGetCommandBlockStatus(void *);
extern void fn_80134818(s32);
s32 fn_80130638(void *a, s32 b, s32 c) {
    u8 buf[0x34];
    s32 t;
    fn_8013E710(buf, a, b, c, 0, 0);
    goto L2;
L1:
    if (DVDCheckDisk() == 0) fn_80134818(0);
L2:
    t = DVDGetCommandBlockStatus(buf);
    if (t != 0) goto L1;
    return 0;
}