#include "types.h"

__declspec(section ".data") extern u8 lbl_802FC9A0;
__declspec(section ".data") extern u8 lbl_802FCB08;
extern u32 lbl_80386AD8;
extern u32 lbl_80386ADC;
extern u32 lbl_80386AE0;

void fn_801428D8(u8 *);
void fn_8018125C(u8 *);
void fn_80142564(u32);

void fn_801811D0(void) {
    u32 i;
    u8 *p = &lbl_802FC9A0;

    if (lbl_80386ADC != 0U) {
        fn_801428D8(&lbl_802FCB08);
        lbl_80386AE0 = 0;
        i = 0;
        while (i < lbl_80386AD8) {
            fn_8018125C(p);
            i++;
            p += 0x48;
        }
        if (lbl_80386AE0 != 0U) {
            fn_80142564(lbl_80386AE0);
        }
    }
}
