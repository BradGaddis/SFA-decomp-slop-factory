#include "types.h"

extern u8 lbl_8037EF30[];
extern void fn_801AAA9C(void);

void fn_801E0774(void)
{
    u32 *p = (u32 *) lbl_8037EF30;

    fn_801AAA9C();
    p[0x10C / 4] = 0;
    p[0x108 / 4] = 0;
    p[0x104 / 4] = 0;
    p[0x100 / 4] = 0;
}
