#include "types.h"

extern void fn_801A49EC(u32);
extern void (*lbl_8034C564[3])(void *);

void fn_8019C22C(u8 *p)
{
    if (*(u32 *)(p + 0xdc) != 0) {
        lbl_8034C564[0](p);
    }
    fn_801A49EC(*(u32 *)(p + 8));
    *(u32 *)(p + 4) = 0;
}
