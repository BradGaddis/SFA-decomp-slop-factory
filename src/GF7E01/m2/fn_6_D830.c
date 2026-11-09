#include "types.h"

extern u32 lbl_6_data_0[];

typedef struct {
    u32 value;
    u32 pad;
} Entry;

void fn_6_D830(void);

__declspec(section ".ctors") static void (*const ctor_6_D830)(void) = fn_6_D830;

void fn_6_D830(void)
{
    Entry *dst = (Entry *) &lbl_6_data_0[0x13];

    dst[0].value = lbl_6_data_0[0x0B];
    dst[1].value = lbl_6_data_0[0x0C];
    dst[2].value = lbl_6_data_0[0x0D];
    dst[3].value = lbl_6_data_0[0x0E];
}
