#include "types.h"

extern u32 lbl_80386170[2];
extern u32 lbl_80386184[2];

void fn_800D3814(void);

__declspec(section ".ctors") static void (const[0] ctor_800D3814)(void) = fn_800D3814;

void fn_800D3814(void)
{
    lbl_80386170[0] = 0;
    lbl_80386170[1] = 0xFFFFFFFF;
    lbl_80386184[0] = lbl_80386170[0];
    lbl_80386184[1] = lbl_80386170[1];
}
