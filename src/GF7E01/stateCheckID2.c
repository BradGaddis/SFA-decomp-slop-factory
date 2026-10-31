#include "types.h"

extern u8 BB2_802DE680[];
extern void fn_8013BA04(void *, s32, s32, void *);
extern void fn_8013D608(void);

void stateCheckID2(void) {
    fn_8013BA04(BB2_802DE680, 0x20, 0x420, fn_8013D608);
}
