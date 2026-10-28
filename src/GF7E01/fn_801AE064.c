#include "types.h"

typedef struct {
    u8 pad[0x14];
    u8 unk14;
    u8 unk15;
    u8 unk16;
} Unk801AE0;

extern void fn_801E62E4(u32, u8, u8, u8);

void fn_801AE064(Unk801AE0 *p, u32 arg1, u32 arg2) {
    fn_801E62E4(arg2, p->unk14, p->unk15, p->unk16);
}
