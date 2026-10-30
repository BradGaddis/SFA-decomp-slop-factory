#include "types.h"

extern void fn_8001FE7C(u16);
extern u8 lbl_12_rodata_88[];

void fn_12_E74(void) {
    u32 i;

    for (i = 0; i < 0x28u; i++) {
        fn_8001FE7C(*(u16 *) (lbl_12_rodata_88 + i * 8));
    }
}
