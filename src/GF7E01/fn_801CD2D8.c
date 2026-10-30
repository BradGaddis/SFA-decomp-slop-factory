#include "types.h"

typedef struct {
    /* 0x0 */ u32 a;
    /* 0x4 */ u32 b;
    /* 0x8 */ u32 c;
    /* 0xC */ u32 d;
} Quad;

typedef struct {
    /* 0x0000 */ u8 pad[0x1318];
    /* 0x1318 */ Quad quads[1];
} Slot;

void fn_801CD2D8(u8* base, s32 index, s32 slot, Quad* out) {
    Slot* entry = (Slot*) (base + index * 0x74);

    *out = entry->quads[slot];
}
