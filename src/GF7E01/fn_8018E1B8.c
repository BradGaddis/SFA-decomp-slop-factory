#include "types.h"

typedef struct Ent {
    u8   unk_00[0x10];
    u16  state;
    u8   unk_12[0x06];
    s32  unk_18;
    u8   unk_1C[0x30];
    void *unk_4C;
    void *unk_50;
    u8   unk_54[0x74];
    f32  unk_C8;
    f32  unk_CC;
    u8   unk_D0[0x44];
} Ent;

extern Ent lbl_80328460[];
extern s32 lbl_80386B30;
extern const f32 lbl_8038B038;
extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);
extern void fn_80192CCC(void *, s32);
extern s32 fn_80192D24(void *);

#define ENT_KILL(idx, sp, bp)                                 \
    do {                                                      \
        s32 enabled_;                                         \
        s32 j_;                                               \
        if ((idx) == -1) {                                    \
            Ent *q_ = (Ent *) (bp);                           \
            for (j_ = 0; j_ < lbl_80386B30; j_++) {           \
                enabled_ = OSDisableInterrupts();             \
                q_->state = 5;                                \
                if (q_->unk_4C != NULL) {                     \
                    fn_80192CCC(q_->unk_4C, -0x3AC);          \
                }                                             \
                if (q_->unk_50 != NULL) {                     \
                    fn_80192CCC(q_->unk_50, -0x3AC);          \
                }                                             \
                OSRestoreInterrupts(enabled_);                \
                q_++;                                         \
            }                                                 \
        } else {                                              \
            enabled_ = OSDisableInterrupts();                 \
            *(sp) = 5;                                        \
            if (lbl_80328460[idx].unk_4C != NULL) {           \
                fn_80192CCC(lbl_80328460[idx].unk_4C, -0x3AC); \
            }                                                 \
            if (lbl_80328460[idx].unk_50 != NULL) {           \
                fn_80192CCC(lbl_80328460[idx].unk_50, -0x3AC); \
            }                                                 \
            OSRestoreInterrupts(enabled_);                    \
        }                                                     \
    } while (0)

u32 fn_8018E1B8(s32 id, s32 arg1) {
    u8 *p;
    u16 *st;
    s32 enabled;
    s32 v;
    s32 i;
    f32 t;

    if (id == -1) {
        u8 *base = (u8 *) lbl_80328460;
        Ent *e = (Ent *) base;
        t = lbl_8038B038 * (f32) arg1;
        st = (u16 *) (base + 0x10) + id * 0x8A;
        for (i = 0; i < lbl_80386B30; i++, e++) {
            if (e->state != 2) {
                ENT_KILL(i, &e->state, base);
            }
            if (e->state == 3 || *st == 4) {
                enabled = OSDisableInterrupts();
                if (e->unk_4C != NULL) {
                    e->unk_18 = arg1;
                    v = fn_80192D24(e->unk_4C) + 0x3AC;
                    e->unk_CC = (f32) v / t;
                    e->unk_C8 = e->unk_CC;
                }
                OSRestoreInterrupts(enabled);
            }
        }
    } else {
        st = (u16 *) ((u8 *) lbl_80328460 + 0x10) + id * 0x8A;
        if (*st == 2 || *st == 1) {
            ENT_KILL(id, st, (u8 *) lbl_80328460);
            *st = 0;
            return 0x8000000C;
        }
        if (*st == 3 || *st == 4) {
            enabled = OSDisableInterrupts();
            p = (u8 *) lbl_80328460 + id * 0x114;
            if (*(void **) (p += 0x4C) != NULL) {
                *(s32 *) ((u8 *) lbl_80328460 + id * 0x114 + 0x18) = arg1;
                v = fn_80192D24(*(void **) p) + 0x3AC;
                *(f32 *) ((u8 *) lbl_80328460 + id * 0x114 + 0xCC) =
                    (f32) v / (lbl_8038B038 * (f32) arg1);
                *(f32 *) ((u8 *) lbl_80328460 + id * 0x114 + 0xC8) =
                    *(f32 *) ((u8 *) lbl_80328460 + id * 0x114 + 0xCC);
            }
            OSRestoreInterrupts(enabled);
        } else {
            return 0x8000000C;
        }
    }
    return 0;
}
