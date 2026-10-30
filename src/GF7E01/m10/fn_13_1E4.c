#include "types.h"

extern s32 fn_13_29FC(u32);
extern u8 lbl_13_rodata_70[];

void fn_13_1E4(void) {
    u32 i;
    for (i = 0; i < 0x14; i++) {
        fn_13_29FC(*(u16 *)(lbl_13_rodata_70 + i * 8));
    }
}
