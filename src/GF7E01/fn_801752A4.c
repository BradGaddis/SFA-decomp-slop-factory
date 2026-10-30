#include "types.h"

extern u32 lbl_80386920;
extern u8 lbl_802FB050[];

typedef struct {
    /* 0x0 */ u8 pad[8];
    /* 0x8 */ u32 cursor;
} Stream_80386AF0;

extern Stream_80386AF0* lbl_80386AF0;

u32 fn_801752A4(void) {
    u32 index = lbl_80386920;
    u32 value = *(u32*) (lbl_802FB050 + index * 4 + 0x28);

    return value - lbl_80386AF0->cursor;
}
