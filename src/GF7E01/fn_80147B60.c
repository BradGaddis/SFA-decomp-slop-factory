#include "types.h"

extern s32 lbl_80386810;
extern s32 lbl_80386814;
extern s32 lbl_80386818;
extern s32 lbl_8038681C;
extern s32 lbl_80386820;
extern s32 lbl_80386824;
extern s32 lbl_80386828;
extern s32 lbl_8038682C;
extern s32 lbl_80386830;

void fn_80147B60(void *arg0) {
    lbl_80386810 += M2C_FIELD(arg0, s16 *, 0x52);
    lbl_8038681C += M2C_FIELD(arg0, s16 *, 0x54);
    lbl_80386828 += M2C_FIELD(arg0, s16 *, 0x56);
    lbl_80386814 += M2C_FIELD(arg0, s16 *, 0x58);
    lbl_80386820 += M2C_FIELD(arg0, s16 *, 0x5A);
    lbl_8038682C += M2C_FIELD(arg0, s16 *, 0x5C);
    lbl_80386818 += M2C_FIELD(arg0, s16 *, 0x5E);
    lbl_80386824 += M2C_FIELD(arg0, s16 *, 0x60);
    lbl_80386830 += M2C_FIELD(arg0, s16 *, 0x62);
}
