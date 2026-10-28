#include "types.h"

__declspec(section ".data") extern u8 lbl_802FA130[];
__declspec(section ".data") extern u8 lbl_802FA230[];
__declspec(section ".data") extern u8 lbl_802FA270[];
extern void fn_8015CE60(void *, void *, void *);

void fn_8017508C(void) {
    fn_8015CE60(lbl_802FA130, lbl_802FA230, lbl_802FA270);
}
