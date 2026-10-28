#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
extern s32 lbl_8038692C;
extern u8 *lbl_80386934;
typedef struct { f64 v[8]; } Blk;

void fn_8015CD98(void) {
    lbl_8038692C += 1;
    lbl_80386934 -= 0x40;
    *(Blk *) &lbl_802FA0B0 = *(Blk *) lbl_80386934;
}