#include "types.h"

typedef struct S_fn_801AADB4_0 {
    u8 pad_000[0x4];
    s32 f_004;
} S_fn_801AADB4_0;
extern s32 fn_801AB4BC(s32, s32, s32, ...);
extern u8 lbl_8021987C[];
extern u8 lbl_803632C0[];

void fn_801AADB4(S_fn_801AADB4_0 * __restrict arg0, s32 arg1) {
    S_fn_801AADB4_0 *self = arg0;
    if (((M2C_UNK (*)(s32)) M2C_FIELD(lbl_803632C0, M2C_UNK (**)(s32), 0xD0)) != NULL) {
        M2C_FIELD(lbl_803632C0, M2C_UNK (**)(s32), 0xD0)(M2C_FIELD((lbl_803632C0 + 0xD0), s32 *, 4));
        if ((s32) M2C_FIELD(lbl_803632C0, s32 *, 4) == 0) {
            M2C_FIELD(lbl_803632C0, s32 *, 8) = 1;
        }
        M2C_FIELD(lbl_803632C0, s32 *, 4) = (s32) (M2C_FIELD(lbl_803632C0, s32 *, 4) + 1);
    }
    M2C_FIELD(lbl_803632C0, S_fn_801AADB4_0 **, 0xC0) = self;
    M2C_FIELD((lbl_803632C0 + 0xC0), s32 *, 4) = arg1;
    if (((M2C_UNK (*)(s32)) M2C_FIELD(lbl_803632C0, M2C_UNK (**)(s32), 0xC8)) != NULL) {
        M2C_FIELD(lbl_803632C0, s32 *, 4) = (s32) (M2C_FIELD(lbl_803632C0, s32 *, 4) - 1);
        if ((s32) M2C_FIELD(lbl_803632C0, s32 *, 4) == 0) {
            if ((s32) M2C_FIELD(lbl_803632C0, s32 *, 8) != 1) {
                fn_801AB4BC((s32) lbl_8021987C, M2C_FIELD(lbl_803632C0, s32 *, 8), 1);
            }
            M2C_FIELD(lbl_803632C0, s32 *, 8) = 0;
        }
        M2C_FIELD(lbl_803632C0, M2C_UNK (**)(s32), 0xC8)(M2C_FIELD((lbl_803632C0 + 0xC8), s32 *, 4));
    }
}
