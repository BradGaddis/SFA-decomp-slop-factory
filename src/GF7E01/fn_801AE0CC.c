#include "types.h"

typedef struct {
    u8 pad[4];
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
} Unk801AE0;

extern void fn_801E6AD0(u32, u32, u32, u32);

void fn_801AE0CC(Unk801AE0 *p, u32 arg1, u32 arg2) {
    fn_801E6AD0(p->unk8, p->unkC, p->unk10, arg2);
    p->unk4 = 0;
}
