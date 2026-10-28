#include "types.h"

__declspec(section ".data") extern u8 lbl_802FA0B0[];
__declspec(section ".data") extern u8 lbl_802FA2B0[];
extern void fn_8015CE60(void *, void *, void *);

void fn_8015CDF8(void) {
    fn_8015CE60(lbl_802FA2B0, lbl_802FA0B0, lbl_802FA0B0);
}
