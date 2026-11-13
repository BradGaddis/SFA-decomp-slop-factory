#include "types.h"

typedef struct {
    u32 f00;
    u32 f04;
    u16 f08;
    u16 f0A;
    u32 f0C;
    u32 f10;
    u32 f14;
    u32 f18;
    s16 f1C;
    u16 f1E;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2C;
    u32 f30;
} Copy52;

extern u32 fn_8017EE04();

u32 fn_8017F250(u8 *a, u32 arg1, u8 *src) {
    u8 *node;
    u8 *sp14;
    u8 *sp10;
    u8 *n4;

    node = *(u8 **)(a + 0x44);
    sp14 = node;
    sp10 = node;
    if (*(u32 *)(a + 0x88) != *(u32 *)(a + 0x84)) {
        node = *(u8 **)(a + 4);
        *(u32 *)(*(u32 *)(node + 4)) = *(u32 *)(node + 0);
        *(u32 *)(*(u32 *)(node + 0) + 4) = *(u32 *)(node + 4);
        *(u32 *)(a + 0x88) = *(u32 *)(a + 0x88) + 1;
    }
    if (node != 0) {
        *(Copy52 *)(node + 0xC) = *(Copy52 *)(src + 4);
        *(u32 *)(node + 0) = (u32)sp10;
        *(u32 *)(node + 4) = *(u32 *)(sp10 + 4);
        *(u32 *)(*(u32 *)(sp10 + 4)) = (u32)node;
        *(u32 *)(sp10 + 4) = (u32)node;
    } else {
        node = a + 0x44;
    }
    if (fn_8017EE04(a + 0x90, arg1, node + 8) == 0) {
        if (*(u32 *)(a + 0x88) != 0) {
            *(u32 *)(*(u32 *)(node + 4)) = *(u32 *)(node + 0);
            *(u32 *)(*(u32 *)(node + 0) + 4) = *(u32 *)(node + 4);
            n4 = *(u8 **)(a + 4);
            *(u32 *)(node + 0) = (u32)n4;
            *(u32 *)(node + 4) = *(u32 *)(n4 + 4);
            *(u32 *)(*(u32 *)(n4 + 4)) = (u32)node;
            *(u32 *)(n4 + 4) = (u32)node;
            *(u32 *)(a + 0x88) = *(u32 *)(a + 0x88) - 1;
        }
        return 0;
    }
    return (u32)(node + 8);
}
