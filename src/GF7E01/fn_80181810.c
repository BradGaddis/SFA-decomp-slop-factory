#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FCB38;
extern M2C_UNK *lbl_80386AE8;
extern M2C_UNK *lbl_80386AF0;

void fn_80181810(u32 arg0, u32 arg1) {
    lbl_80386AE8 = lbl_80386AF0;
    fn_8018188C((s32) &lbl_802FCB38, (s32) arg0, (s32) arg1);
    lbl_80386AF0 = &lbl_802FCB38;
}
