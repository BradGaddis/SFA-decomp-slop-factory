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

extern void fn_801488D8(void *p, s32 flag);

u32 fn_8018DC98(s32 arg0, s32 arg1) {
    s32 i;
    Ent *e;
    u16 *st;

    if (arg0 == -1) {
        for (i = 0; i < lbl_80386B30; i++) {
            e = &lbl_80328460[i];
            if (arg1 != 0 && (e->state == 3 || e->state == 2 || e->state == 1)) {
                if (e->unk_4C != NULL) {
                    fn_801488D8(e->unk_4C, 0);
                }
                if (e->unk_50 != NULL) {
                    fn_801488D8(e->unk_50, 0);
                }
                e->state = 4;
            } else if (arg1 == 0 && e->state == 4) {
                if (e->unk_E8 == 1) {
                    if (e->unk_4C != NULL) {
                        fn_801488D8(e->unk_4C, 1);
                    }
                    if (e->unk_50 != NULL) {
                        fn_801488D8(e->unk_50, 1);
                    }
                    e->state = 3;
                } else {
                    e->state = 1;
                }
            }
        }
    } else if (arg1 != 0) {
        st = (u16 *) ((u8 *) lbl_80328460 + 0x10) + arg0 * 0x8A;
        if (*st == 3 || *st == 2 || *st == 1) {
            if (lbl_80328460[arg0].unk_4C != NULL) {
                fn_801488D8(lbl_80328460[arg0].unk_4C, 0);
            }
            if (lbl_80328460[arg0].unk_50 != NULL) {
                fn_801488D8(lbl_80328460[arg0].unk_50, 0);
            }
            *st = 4;
        }
    } else if (arg1 == 0) {
        st = (u16 *) ((u8 *) lbl_80328460 + 0x10) + arg0 * 0x8A;
        if (*st == 4) {
            if (lbl_80328460[arg0].unk_E8 == 1) {
                if (lbl_80328460[arg0].unk_4C != NULL) {
                    fn_801488D8(lbl_80328460[arg0].unk_4C, 1);
                }
                if (lbl_80328460[arg0].unk_50 != NULL) {
                    fn_801488D8(lbl_80328460[arg0].unk_50, 1);
                }
                *st = 3;
            } else {
                *st = 1;
            }
        }
    }
    return 0U;
}
