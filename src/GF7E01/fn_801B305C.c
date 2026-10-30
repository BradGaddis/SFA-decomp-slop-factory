#include "types.h"

extern u32 lbl_8036A570[];
extern void fn_801B867C(void);
extern void fn_801B7F60(void);
extern void fn_801B834C(void);
extern void fn_801B7E30(void);

void fn_801B305C(void)
{
    lbl_8036A570[0] = (u32) fn_801B867C;
    lbl_8036A570[1] = (u32) fn_801B7F60;
    lbl_8036A570[2] = (u32) fn_801B834C;
    lbl_8036A570[3] = (u32) fn_801B7E30;
    lbl_8036A570[4] = (u32) fn_801B867C;
    lbl_8036A570[5] = (u32) fn_801B7F60;
    lbl_8036A570[6] = (u32) fn_801B834C;
    lbl_8036A570[7] = (u32) fn_801B834C;
}
