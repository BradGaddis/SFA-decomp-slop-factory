#include "types.h"

extern u8 lbl_80335F60[];

typedef struct {
    u8 pad[0x50];
    u8 *unk50;
} S;

void fn_80195998(u32 arg0) {
    S *base;
    u8 *p;

    base = (S *) lbl_80335F60;
    p = base->unk50;
    if (p != NULL) {
        M2C_FIELD(M2C_FIELD(p, u8 **, 0), void (**)(u8 *, u32), 0x2C)(p, arg0);
    }
}
