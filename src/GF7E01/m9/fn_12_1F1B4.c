#include "types.h"

extern u8 lbl_12_data_CB4;
extern const f32 lbl_12_rodata_C18;

extern void fn_80106DBC(s32 *, f32 *);
extern void fn_12_1F2D8(void *, s16, s16, s16 *, s16 *, f32);

typedef struct Ent {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    f32 unk8;
} Ent;

typedef struct Grp {
    Ent *ent;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 cnt;
    s16 unk12;
} Grp;

void fn_12_1F1B4(u8 *self) {
    s32 n;
    f32 f;
    s16 sh[3];
    s32 i;
    Grp *g;
    Ent *e;

    *(f32 *) (self + 0x3C) = *(f32 *) (self + 0x38);
    fn_80106DBC(&n, &f);
    *(f32 *) (self + 0x38) = (f32) n + f;
    g = (Grp *) &lbl_12_data_CB4;
    for (i = 0; i < 2; i++) {
        sh[0] = 0;
        sh[1] = g->cnt;
        for (e = g->ent; e->unk8 > lbl_12_rodata_C18; e++) {
            if (e->unk8 > *(f32 *) (self + 0x3C) &&
                e->unk8 <= *(f32 *) (self + 0x38)) {
                sh[2] = e->unk4;
                fn_12_1F2D8(self, e->unk0, e->unk2, &g->unk4, sh, e->unk8);
            }
        }
        g++;
    }
}
