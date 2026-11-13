#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern s32 fn_8013E710(void *, void *, s32, s32, s32, s32);
extern s32 DVDCheckDisk(void);
extern s32 DVDGetCommandBlockStatus(void *);
extern void fn_80134818(s32);

void fn_80130638(void *addr, s32 length, s32 offset) {
    u8 block[0x30];

    fn_8013E710(block, addr, length, offset, 0, 0);
    while (DVDGetCommandBlockStatus(block) != 0) {
        if (DVDCheckDisk() == 0) {
            fn_80134818(0);
        }
    }
}
