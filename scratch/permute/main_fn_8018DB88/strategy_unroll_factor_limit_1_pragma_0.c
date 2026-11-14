#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct Ent {
    u8   unk_00[0x10];
    u16  state;
    u8   unk_12[0x3A];
    void *unk_4C;
    void *unk_50;
    u8   unk_54[0x94];
    s32  unk_E8;
    u8   unk_EC[0x28];
} Ent;

extern Ent lbl_80328460[];
extern s32 lbl_80386B30;
extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);
extern void fn_80192CCC(void *, s32);

u32 fn_8018DB88(s32 id) {
    s32 enabled;
    s32 i;

    if (id == -1) {
        for (i = 0; i < lbl_80386B30; i++) {
            enabled = OSDisableInterrupts();
            lbl_80328460[i].state = 5;
            if (lbl_80328460[i].unk_4C != NULL) {
                fn_80192CCC(lbl_80328460[i].unk_4C, -0x3AC);
            }
            if (lbl_80328460[i].unk_50 != NULL) {
                fn_80192CCC(lbl_80328460[i].unk_50, -0x3AC);
            }
            OSRestoreInterrupts(enabled);
        }
    } else {
        enabled = OSDisableInterrupts();
        lbl_80328460[id].state = 5;
        if (lbl_80328460[id].unk_4C != NULL) {
            fn_80192CCC(lbl_80328460[id].unk_4C, -0x3AC);
        }
        if (lbl_80328460[id].unk_50 != NULL) {
            fn_80192CCC(lbl_80328460[id].unk_50, -0x3AC);
        }
        OSRestoreInterrupts(enabled);
    }
    return 0;
}
