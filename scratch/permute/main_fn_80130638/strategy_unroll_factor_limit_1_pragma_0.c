#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern s32 fn_8013E710(void *, void *, s32, s32, s32, s32);
extern s32 DVDCheckDisk(void);
extern s32 DVDGetCommandBlockStatus(void *);
extern void fn_80134818(s32);

s32 fn_80130638(void *a, s32 b, s32 c) {
    u8 buf[0x34];
    (void)a;
    fn_8013E710(buf, a, b, c, 0, 0);
    while (DVDGetCommandBlockStatus(buf) != 0) {
        if (DVDCheckDisk() == 0) {
            fn_80134818(0);
        }
    }
    return 0;
}
