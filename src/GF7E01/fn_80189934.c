#include "types.h"

typedef struct {
    /* 0x0 */ u8 pad[8];
    /* 0x8 */ u8* cursor;
} Stream_80386AF0;

extern Stream_80386AF0* lbl_80386AF0;

void fn_80189934(void) {
    *lbl_80386AF0->cursor++ = 0x48;
}
