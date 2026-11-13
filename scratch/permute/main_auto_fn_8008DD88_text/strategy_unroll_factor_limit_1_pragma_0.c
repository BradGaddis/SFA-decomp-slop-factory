#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022CC40;
extern u8 *lbl_80385190;
extern u32 lbl_80385F00;
extern const f32 lbl_80388550;
extern const f32 lbl_80388560;

void fn_80177604(void);
void fn_801775E4(void);
void fn_80019BE0(void);
void fn_80019898(s32 a, s32 b);
void fn_80019C24(M2C_UNK *arg);
void fn_80019B90(void);
f32 fn_80070C78(void *dst, f32 a, f32 b);
f32 fn_80070B80(void *p, f32 v);
void fn_8001475C(void *out, void *in);
void fn_8016106C(s32 id, s32 mode);
void fn_80016D70(s32 id, void *src, f32 scale);

typedef struct {
    u8 hdr[0x24];
    f32 v[3];
} obj_t;

void fn_8008DD88(u8 *arg0) {
    obj_t sp8;
    f32 temp_f31;
    f32 temp_f30;
    u8 *p;
    s32 i;

    if (arg0 == (u8 *)lbl_80385F00) {
        fn_80177604();
        fn_801775E4();
        fn_80019BE0();
        fn_80019898(0, 0);
        fn_80019C24(&lbl_8022CC40);
    }
    temp_f30 = lbl_80388550;
    p = arg0 + 0x3C;
    for (i = 0; i < (s16) M2C_FIELD(arg0, s16 *, 0x38); i++) {
        if ((M2C_FIELD(p, f32 *, 0x38) *
                 (M2C_FIELD(p, f32 *, 0x2C) - M2C_FIELD(lbl_80385190, f32 *, 0x58)) +
             (M2C_FIELD(p, f32 *, 0x30) *
                  (M2C_FIELD(p, f32 *, 0x24) - M2C_FIELD(lbl_80385190, f32 *, 0x50)) +
              M2C_FIELD(p, f32 *, 0x34) *
                  (M2C_FIELD(p, f32 *, 0x28) - M2C_FIELD(lbl_80385190, f32 *, 0x54)))) <
            temp_f30) {
            if (M2C_FIELD(p, f32 *, 0x3C) > temp_f30) {
                temp_f31 = fn_80070C78(p + 0x24, M2C_FIELD(p, f32 *, 0x40), lbl_80388560);
                if (temp_f31 >= lbl_80388550) {
                    fn_8001475C(&sp8, p);
                    sp8.v[0] = lbl_80388560 * M2C_FIELD(lbl_80385190, f32 *, 0x44) + sp8.v[0];
                    sp8.v[1] = lbl_80388560 * M2C_FIELD(lbl_80385190, f32 *, 0x48) + sp8.v[1];
                    sp8.v[2] = lbl_80388560 * M2C_FIELD(lbl_80385190, f32 *, 0x4C) + sp8.v[2];
                    temp_f31 = fn_80070B80(lbl_80385190, temp_f31);
                    fn_8016106C(M2C_FIELD(p, s16 *, 0x44), 3);
                    fn_80016D70(M2C_FIELD(p, s16 *, 0x44), &sp8,
                                M2C_FIELD(p, f32 *, 0x3C) * temp_f31);
                }
            }
        }
    next:
        p += 0x48;
    }
    if (M2C_FIELD(arg0, u16 *, 8) == 0) {
        fn_80019898(0, 1);
        fn_80019B90();
        fn_80177604();
        fn_801775E4();
    }
}
