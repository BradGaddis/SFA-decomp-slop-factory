#include "types.h"

typedef void (*Fn)(void);

__declspec(section ".data") extern u32 *lbl_80386140;
extern u8 lbl_20_text_3478[];
extern u8 lbl_20_text_349C[];
extern void fn_20_1088();
extern void fn_20_1C34();
extern void fn_20_1014();
extern void fn_20_5B64();
extern void fn_20_3538();

void fn_20_34BC(void) {
    lbl_80386140[0] = (u32) lbl_20_text_3478;
    lbl_80386140[1] = (u32) lbl_20_text_349C;
    lbl_80386140[3] = (u32) fn_20_1088;
    lbl_80386140[4] = (u32) fn_20_1C34;
    lbl_80386140[5] = (u32) fn_20_1014;
    lbl_80386140[6] = (u32) fn_20_5B64;
    lbl_80386140[7] = (u32) fn_20_3538;
}
