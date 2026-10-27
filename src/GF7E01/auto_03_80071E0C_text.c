#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802BD11C;
__declspec(section ".data") extern M2C_UNK lbl_802BD134;
extern s32 lbl_80385DCC;
extern s32 lbl_80385DD0;
extern s32 lbl_80385E4C;

s32 fn_80071E0C(s32 arg0) {
    if ((arg0 >= 0) && (arg0 < (s32) lbl_80385E4C)) {
        lbl_80385DD0 = ((s32 *) &lbl_802BD11C)[arg0];
        lbl_80385DCC = (s32) ((s16 *) &lbl_802BD134)[arg0];
        return 0;
    }
    return -1;
}
