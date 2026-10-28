#include "types.h"

typedef struct {
    u32 pad[0x44];
    u32 field;
} Elem;

__declspec(section ".data") extern M2C_UNK lbl_80328460;

void fn_8018E7F0(u32 arg0) {
    Elem *p = (Elem *) &lbl_80328460;
    p[M2C_FIELD(arg0, s32 *, 4)].field = 0;
}
