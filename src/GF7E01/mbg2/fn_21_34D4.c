#include "types.h"

typedef void (*Fn)(void);

__declspec(section ".data") extern u32 *lbl_80386140;
extern u8 lbl_21_text_3490[];
extern u8 lbl_21_text_34B4[];
extern void fn_21_1088();
extern void fn_21_1C28();
extern void fn_21_1014();
extern void fn_21_5B7C();
extern void fn_21_3550();

void fn_21_34D4(void) {
    lbl_80386140[0] = (u32) lbl_21_text_3490;
    lbl_80386140[1] = (u32) lbl_21_text_34B4;
    lbl_80386140[3] = (u32) fn_21_1088;
    lbl_80386140[4] = (u32) fn_21_1C28;
    lbl_80386140[5] = (u32) fn_21_1014;
    lbl_80386140[6] = (u32) fn_21_5B7C;
    lbl_80386140[7] = (u32) fn_21_3550;
}
