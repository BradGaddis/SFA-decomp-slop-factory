#include "types.h"

extern void fn_801A8D30(void);
extern void fn_801A9E28(u32, u32, u32, u32);
extern void fn_801A8CE4(void);

void sndSeqVolume(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    fn_801A8D30();
    fn_801A9E28(arg0, arg1, arg2, arg3);
    fn_801A8CE4();
}
