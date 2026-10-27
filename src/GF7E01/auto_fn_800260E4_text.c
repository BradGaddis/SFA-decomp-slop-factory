#include "types.h"

void fn_80020080();                                 /* extern */
void fn_80024BB0();                                 /* extern */

__declspec(section ".data") extern M2C_UNK lbl_80223CE8;

typedef struct {
    u8 pad0[6];
    u16 unk6;
    u8 pad8[0xC0 - 8];
    M2C_UNK *unkC0;
    u8 padC4[0xDC - 0xC4];
    s16 unkDC;
} Obj;

void fn_800260E4(Obj *arg0, s32 arg1) {
    u8 *temp_r3;

    fn_80020080();
    arg0->unkDC = -1;
    if ((arg1 > 0) && (arg1 < 0xD8)) {
        temp_r3 = (u8 *) arg0 + 0xC0;
        fn_80024BB0(temp_r3, arg1);
        *(void **) temp_r3 = (void *) ((u8 *) &lbl_80223CE8 + (arg1 << 5));
        arg0->unk6 = (u16) (arg0->unk6 | 2);
        return;
    }
    arg0->unk6 = (u16) (arg0->unk6 & 0xFFFFFFFD);
}
