#include "types.h"

typedef struct { u32 a, b, c, d; } Q;

typedef struct {
    u8 pad00[0xE0];
    s32 iE0;
    u8 padE4[0x110 - 0xE4];
    Q q110;
} G;

extern G *lbl_80386018;
extern void fn_80162468(u32, u32, Q *);

void fn_800A2C7C(u32 arg0, u32 arg1) {
    Q buf;

    if (lbl_80386018 == NULL || lbl_80386018->iE0 < 0) {
        return;
    }
    buf = lbl_80386018->q110;
    fn_80162468(arg0, arg1, &buf);
}
