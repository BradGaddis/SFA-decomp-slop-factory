#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80219848;
__declspec(section ".data") extern M2C_UNK lbl_803632C0;

typedef struct {
    void *fn;
    void *ctx;
} Cb;

extern void fn_801AB4BC(u8 *, s32, ...);

u32 fn_801AAFEC(s32 arg0, s32 arg1, u32 arg2, u32 arg3) {
    u8 *msg = (u8 *)&lbl_80219848;
    u8 *base = (u8 *)&lbl_803632C0;
    Cb *cb = (Cb *)(base + 0xC0);
    u8 *slot;
    u32 phi_r3;

    if ((arg1 < 0) || (arg1 >= 6)) {
        fn_801FA8A0(base + 0x40, msg + 0xD0, 0x7F);
        if (cb->fn != NULL) {
            ((u32 (*)(void *, void *)) cb->fn)(cb->ctx, base + 0x40);
        }
    }
    if ((arg0 < 0) || (arg1 >= 8)) {
        fn_801FA8A0(base + 0x40, msg + 0xF4, 0x7F);
        if (cb->fn != NULL) {
            ((u32 (*)(void *, void *)) cb->fn)(cb->ctx, base + 0x40);
        }
    }
    if (M2C_FIELD(base, M2C_UNK (**)(s32), 0xD0) != NULL) {
        M2C_FIELD(base, M2C_UNK (**)(s32), 0xD0)(M2C_FIELD(base, s32 *, 0xD4));
        if ((s32) M2C_FIELD(base, s32 *, 4) == 0) {
            M2C_FIELD(base, s32 *, 8) = 1;
        }
        M2C_FIELD(base, s32 *, 4) = (s32) (M2C_FIELD(base, s32 *, 4) + 1);
    }
    {
        u8 *slot_base = base + 0x118;
        phi_r3 = (u32) slot_base;
        { u32 idx = arg0 * 0x30 + arg1 * 8; slot = (u8 *)((u32)slot_base + idx); }
    }
    if ((u32) M2C_FIELD(slot, u32 *, 0) != 0) {
        phi_r3 = fn_801FA8A0(base + 0x40, msg + 0x11C, 0x7F);
        if (cb->fn != NULL) {
            phi_r3 = ((u32 (*)(void *, void *)) cb->fn)(cb->ctx, base + 0x40);
        }
    }
    M2C_FIELD(slot, u32 *, 0) = arg2;
    M2C_FIELD(slot, u32 *, 4) = arg3;
    if (((u32 (*)(s32)) M2C_FIELD(base, u32 (**)(s32), 0xC8)) != NULL) {
        M2C_FIELD(base, s32 *, 4) = (s32) (M2C_FIELD(base, s32 *, 4) - 1);
        if ((s32) *(volatile s32 *)(base + 4) == 0) {
            if ((s32) *(volatile s32 *)(base + 8) != 1) {
                fn_801AB4BC(msg + 0x34, *(volatile s32 *)(base + 8), 1);
            }
            M2C_FIELD(base, s32 *, 8) = 0;
        }
        phi_r3 = M2C_FIELD(base, u32 (**)(s32), 0xC8)(M2C_FIELD(base, s32 *, 0xCC));
    }
    return phi_r3;
}
