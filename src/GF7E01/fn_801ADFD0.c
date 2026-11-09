#include "types.h"

extern void fn_801AE1C8(void);
extern void fn_801AF360(void);
extern void fn_801AF42C(void);
extern void fn_801E7858(s32);
extern void *memset(void *, s32, u32);
extern u8 lbl_80219D10[];
extern u8 lbl_80365798[];

void fn_801ADFD0(void) {
    u8 *base = lbl_80365798;
    u8 *p;

    if (*(s32 *)base < 1) {
        *(u8 **)(base + 0x3F0) = lbl_80219D10;
        memset((void *)(base + 8), 0, 0x3E8);
        p = base + 8;
        *(s32 *)(p + 4) = 8;
        *(s32 *)(p + 0x14) = 1;
        fn_801E7858((s32)p);
        fn_801AF42C();
        fn_801AF360();
        fn_801AE1C8();
        *(s32 *)(base + 4) = 0;
        *(s32 *)base += 1;
    }
}
