#include "types.h"

extern void fn_8001A598();

typedef struct {
    u8 pad[0x38];
    s16 f;
    u8 pad2[0xE];
} Blk;

u32 fn_80127158(u32 arg0) {
    Blk sp8;

    fn_8001A598(arg0, &sp8);
    return (u32) ((3 - sp8.f) | (sp8.f - 3)) >> 0x1FU;
}
