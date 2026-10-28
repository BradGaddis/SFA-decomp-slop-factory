#include "types.h"

extern u8 *IDShouldBe_803865FC;
extern void fn_8013C0D8(u8, s32, void *);
extern void fn_8013D6E0(void);

void fn_8013D404(void) {
    fn_8013C0D8(IDShouldBe_803865FC[8], 0xA, fn_8013D6E0);
}
