#include "types.h"

typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x1C];
    u32 unk24;
} Ctx;

extern s32 lbl_80386B70;
extern void fn_801AB624(void);
extern void fn_801AB594(void);
extern s32 fn_801953FC(u32);

void fn_801965D4(Ctx *arg0) {
    fn_801AB624();
    if (lbl_80386B70 == 1) {
        fn_801AB594();
    } else {
        lbl_80386B70 = 1;
        fn_801AB594();
        if (fn_801953FC(arg0->unk24) == 0) {
            arg0->unk4 = 1;
        }
        lbl_80386B70 = 0;
    }
}
