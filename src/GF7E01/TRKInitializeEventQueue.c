#include "types.h"

typedef struct {
    u8 pad0[4];
    s32 field_04;
    s32 field_08;
    u8 pad0C[0x24 - 0x0C];
    s32 field_24;
} Unk80381FE0;

extern Unk80381FE0 lbl_80381FE0;

extern void fn_801EB6D0(Unk80381FE0 *p);
extern void fn_801EB6C8(Unk80381FE0 *p);
extern void fn_801EB6C0(Unk80381FE0 *p);

s32 TRKInitializeEventQueue(void) {
    fn_801EB6D0(&lbl_80381FE0);
    fn_801EB6C8(&lbl_80381FE0);
    lbl_80381FE0.field_04 = 0;
    lbl_80381FE0.field_08 = 0;
    lbl_80381FE0.field_24 = 0x100;
    fn_801EB6C0(&lbl_80381FE0);
    return 0;
}
