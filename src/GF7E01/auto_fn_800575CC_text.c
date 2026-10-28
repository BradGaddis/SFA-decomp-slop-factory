#include "types.h"

extern u32 fn_8001A598();
extern u32 fn_8005927C();

s32 fn_800575CC(u32 arg0) {
    u8 sp8[0x40];

    fn_8001A598(arg0, sp8);
    if (*(s16 *) (sp8 + 0x38) == 3) {
        fn_8005927C();
        return 0;
    }
    return 1;
}
