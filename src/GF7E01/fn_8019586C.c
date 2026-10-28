#include "types.h"

typedef M2C_UNK (*Fn)(void *);

M2C_UNK fn_801759A0(s32);                           /* extern */
extern s32 lbl_80386B60;

typedef struct {
    u8 pad0[0x50];
    void *p50;
} Unk;

__declspec(section ".data") extern Unk lbl_80335F60;

void fn_8019586C(void) {
    void *p;

    p = lbl_80335F60.p50;
    if (p != NULL) {
        ((Fn) M2C_FIELD(M2C_FIELD(p, void **, 0), Fn *, 0x14))(p);
        lbl_80335F60.p50 = NULL;
        fn_801759A0(lbl_80386B60);
    }
}
