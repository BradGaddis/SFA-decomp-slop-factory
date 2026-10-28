#include "types.h"

extern u32 IDShouldBe_803865FC;
extern void fn_8013C0D8(u32, u32, void *);
extern void fn_8013D46C(void);

void fn_8013D438(void) {
    fn_8013C0D8(*(u8 *)(IDShouldBe_803865FC + 8), 10, (void *)fn_8013D46C);
}
