#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021987C;
__declspec(section ".data") extern M2C_UNK lbl_803632C0;
extern void fn_801AB4BC(void *, s32, ...);

typedef struct {
    void (*fn)(s32);
    s32 arg;
} Ent;

u32 fn_801AA8C0(u32 *arg0) {
    u8 *b = (u8 *) &lbl_803632C0;
    u32 t;
    u32 r;

    if (M2C_FIELD(b, u32 (**)(), 0x3C) != NULL) {
        r = M2C_FIELD(b, u32 (**)(), 0x3C)();
    } else {
        if (M2C_FIELD(b, void (**)(s32), 0xD0) != NULL) {
            ((Ent *) (b + 0xD0))->fn(((Ent *) (b + 0xD0))->arg);
            if (M2C_FIELD(b, s32 *, 4) == 0) {
                M2C_FIELD(b, s32 *, 8) = 1;
            }
            M2C_FIELD(b, s32 *, 4) = (s32) (M2C_FIELD(b, s32 *, 4) + 1);
        }
        t = M2C_FIELD(arg0, u32 *, 0);
        M2C_FIELD(arg0, u32 *, 0) = 1;
        r = (u32) ((1 - t) | (t - 1)) >> 0x1FU;
        if (M2C_FIELD(b, void (**)(s32), 0xC8) != NULL) {
            M2C_FIELD(b, s32 *, 4) = (s32) (M2C_FIELD(b, s32 *, 4) - 1);
            if (M2C_FIELD(b, s32 *, 4) == 0) {
                if (M2C_FIELD(b, s32 *, 8) != 1) {
                    fn_801AB4BC(&lbl_8021987C, M2C_FIELD(b, s32 *, 8), 1);
                }
                M2C_FIELD(b, s32 *, 8) = 0;
            }
            ((Ent *) (b + 0xC8))->fn(((Ent *) (b + 0xC8))->arg);
        }
    }
    return r;
}
