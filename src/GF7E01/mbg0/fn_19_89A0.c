#include "types.h"

extern u8 lbl_19_bss_49C[];
extern s32 fn_8013416C(void *, void *, s32);
void fn_19_9560(u8, u8);

void fn_19_89A0(void) {
    u8 buf[8];
    for (;;) {
        if (fn_8013416C(lbl_19_bss_49C, buf, 0) == 0) {
            break;
        }
        fn_19_9560(buf[0], buf[1]);
    }
}

__declspec(section ".text") static const u8 pad[12] = {0};
