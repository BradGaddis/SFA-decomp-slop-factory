#include "types.h"

extern f32 fn_80070A88(s16, void *, f32);
extern void fn_80016D70(s16, void *);
extern f32 lbl_12_rodata_B88[];

void fn_12_1CB10(u8 *arg0) {
    f32 r = fn_80070A88(*(s16 *) (arg0 + 0x126), arg0 + 0xE4, *(f32 *) (arg0 + 0x120));

    if (r * *(f32 *) (arg0 + 0x114) > lbl_12_rodata_B88[0]) {
        fn_80016D70(*(s16 *) (arg0 + 0x126), arg0 + 0xE4);
    }
}
