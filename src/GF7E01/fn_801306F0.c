#include "types.h"

extern s32 lbl_803864DC;
extern void *fn_8012EE04(s32, s32);
extern s32 fn_8013E710(void *, void *, s32, s32, s32, s32);
extern s32 DVDCheckDisk(void);
extern s32 DVDGetCommandBlockStatus(void *);
extern void fn_80134818(s32);

s32 fn_801306F0(void) {
    u8 sp8[0x38];
    void *temp;

    if (lbl_803864DC != 0) {
        return lbl_803864DC;
    }
    if (*(s32 *)0x800030F4 != 0) {
        temp = fn_8012EE04(0x40, 0x20);
        fn_8013E710(sp8, temp, 0x40, *(s32 *)0x800030F4, 0, 0);
        while (DVDGetCommandBlockStatus(sp8) != 0) {
            if (DVDCheckDisk() == 0) {
                fn_80134818(0);
            }
        }
        lbl_803864DC = *(s32 *)0x800030F4 + *(s32 *)((u8 *)temp + 0x38);
    } else {
        lbl_803864DC = 0x2440;
    }
    return lbl_803864DC;
}
