#include "types.h"

typedef struct {
    u8 pad0[4];
    s32 field_04;
    s32 field_08;
    u8 pad0C[0x24 - 0x0C];
    s32 field_24;
} Unk80381FE0;

extern Unk80381FE0 lbl_80381FE0;

extern void fn_801EB6C8(Unk80381FE0 *p);
extern void fn_801EB6C0(Unk80381FE0 *p);
extern void fn_80003488(void *dst, const void *src, u32 n);

u32 TRKGetNextEvent(void *event) {
    s32 result = 0;

    fn_801EB6C8(&lbl_80381FE0);
    if (lbl_80381FE0.field_04 > 0) {
        fn_80003488(event, (u8 *)&lbl_80381FE0 + lbl_80381FE0.field_08 * 0xC + 0xC, 0xC);
        lbl_80381FE0.field_04--;
        lbl_80381FE0.field_08++;
        if (lbl_80381FE0.field_08 == 2) {
            lbl_80381FE0.field_08 = 0;
        }
        result = 1;
    }
    fn_801EB6C0(&lbl_80381FE0);
    return result;
}
