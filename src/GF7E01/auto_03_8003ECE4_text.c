#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2B00;
extern s32 lbl_80385B10;
extern s32 lbl_80385B14;
extern s32 lbl_80385D38;
extern s32 lbl_80385D3C;


void fn_8003ECE4(void) {
    lbl_80385D3C = 0;
    lbl_80385B10 = 0;
    lbl_80385B14 = 0;
}

void fn_8003ECF8(void) {
    s32 v;

    if (lbl_80385D38 == 0) {
        v = *(u8 *)((u8 *)&lbl_802A2B60 + 0x153);
    } else {
        v = 1;
    }
    lbl_80385D3C = v;
}

void fn_8003ED20(void *arg0) {
    ((s32 *)&lbl_802B2B00)[*(s32 *)((u8 *)arg0 + 0x114)] = 0;
}
