#include "types.h"

extern void fn_21_8F40(u32, u32, u32);
extern u32 OSGetTick(void);

void fn_21_9A8(void) {
    u32 i;
    u32 j;
    u32 start;

    for (i = 0; i < 0xD; i++) {
        for (j = 0; j < 0x106; j++) {
            fn_21_8F40(0, 0, (u16) (j * 0x72));
        }
        start = OSGetTick();
        while ((OSGetTick() - start) / ((*(volatile u32 *) 0x800000F8 >> 2) / 1000) < 0x10) {
        }
    }
}
