#include "types.h"
extern __declspec(section ".data") u8 lbl_8021A538[];
extern __declspec(section ".data") s32 lbl_8037EEC8;
extern void fn_801CEB3C(s32, s32);
void fn_801D87CC(void) {
    if (*(s32 *)(lbl_8021A538 + 0x180) != 0x5A5A5A5A) fn_801CEB3C(0, 0xFF000201);
    lbl_8037EEC8 = 0;
}
