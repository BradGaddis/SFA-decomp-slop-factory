#include "types.h"

typedef struct {
    u8 pad0[0xC];
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
} Unk;

__declspec(section ".data") extern M2C_UNK lbl_802168DC;
extern void (*lbl_80386B68)(s32, void *, s32);
extern s32 lbl_80386B6C;

void fn_801964F4(Unk *arg0, s32 arg1) {
    s32 prod;

    if (arg0 == NULL) {
        if (lbl_80386B68 != NULL) {
            lbl_80386B68(lbl_80386B6C, &lbl_802168DC, 0);
        }
        return;
    }
    prod = arg0->field_18 * arg0->field_C;
    arg0->field_C = arg1;
    arg0->field_14 = (arg0->field_C - 1 + arg0->field_10) / arg0->field_C;
    arg0->field_18 = prod / arg0->field_C;
    arg0->field_1C = arg0->field_20 * arg1;
}
