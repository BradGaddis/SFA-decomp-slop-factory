#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

void *memcpy(void *, const void *, u32);
s32 memcmp(const void *, const void *, u32);

__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_8029E460;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern u8 lbl_802D26D0;
extern void *lbl_80386140;
extern const u8 lbl_80389188;
extern const u8 lbl_80389190;

void fn_8003CE84(u32, u32);
void fn_8003CFD0(u32, u32);
void fn_80141770(s32);

void fn_800C44BC(u32 arg0) {
    s32 var_r23;
    s32 var_r0;
    u8 *var_p;
    u8 *var_q;
    u32 v;
    u32 val;
    u32 t8, t4, t2, t1, t810;
    u32 b9, b8, b12;
    u8 *pc;
    s32 var_x;

    switch (M2C_FIELD(arg0, s32 *, 0x34)) {
    case 0:
        M2C_FIELD(lbl_80386140, M2C_UNK (**)(void *), 0)(lbl_80386140);
        M2C_FIELD(lbl_80386140, M2C_UNK (**)(void *, s32, M2C_UNK, s32, s32), 0xC)(M2C_FIELD(arg0, void **, 0x3C), M2C_FIELD(arg0, s32 *, 0x40), 0, M2C_FIELD(arg0, s32 *, 0x68), M2C_FIELD(arg0, s32 *, 0x6C));
        memcpy(&lbl_802D26D0, (u8 *) &lbl_8029E460 + 0xC8, 0x10);
        if ((u8) (lbl_802D26D0 == 0)) {
            lbl_802D26D0 = 1;
            memcpy((u8 *) &lbl_802D26D0 + 1, &lbl_80389188, 8);
            memcpy((u8 *) &lbl_802D26D0 + 9, &lbl_80389190, 7);
        }
        M2C_FIELD(arg0, s32 *, 0x44) = 0;
        M2C_FIELD(arg0, s32 *, 0x34) = M2C_FIELD(arg0, s32 *, 0x34) + 1;
        return;
    case 1:
        break;
    }

    for (var_r23 = 0; var_r23 < 4; var_r23++) {
        v = M2C_FIELD((u8 *) &lbl_8029A8B0 + (var_r23 * 0x98), u32 *, 8);
        val = 0;
        val |= (v & 0x80008) ? 0x08000000 : 0;
        val |= (v & 0x40004) ? 0x04000000 : 0;
        val |= (v & 0x10001) ? 0x02000000 : 0;
        val |= (v & 0x20002) ? 0x01000000 : 0;
        val |= ((v >> 9U) & 1) ? 0x40000000 : 0;
        val |= ((v >> 8U) & 1) ? 0x80000000 : 0;
        val |= (v & 0x810) ? 0x20000000 : 0;
        val |= ((v >> 0xCU) & 1) ? 0x10000000 : 0;
        switch (var_r23) {
        case 0:
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C), s32 *, 0x20) = val;
            break;
        case 1:
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C), s32 *, 0x28) = val;
            break;
        case 2:
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C), s32 *, 0x24) = val;
            break;
        case 3:
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C), s32 *, 0x2C) = val;
            break;
        }
    }

    if ((s32) M2C_FIELD(arg0, s32 *, 0x70) != 0) {
        memcpy((u8 *) &lbl_8029E460 + 0xC8, &lbl_802D26D0, 0x10);
        fn_8003CE84((u32) &lbl_802B2900, arg0);
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
        return;
    }
    pc = (u8 *) &lbl_8029A8B0;
    if ((s32) (M2C_FIELD(pc, s32 *, 8) & 0x60) == 0x60) {
        M2C_FIELD(arg0, s32 *, 0x74) = M2C_FIELD(arg0, s32 *, 0x74) + 1;
        if ((s32) M2C_FIELD(arg0, s32 *, 0x74) >= 0x1E) {
            M2C_FIELD(arg0, s32 *, 0x70) = 1;
            M2C_FIELD(lbl_80386140, M2C_UNK (**)(void *), 4)(lbl_80386140);
        }
    } else {
        M2C_FIELD(arg0, s32 *, 0x74) = 0;
    }
    if ((s32) (M2C_FIELD(pc, s32 *, 8) & 0x20) == 0x20) {
        M2C_FIELD(arg0, s32 *, 0x78) = M2C_FIELD(arg0, s32 *, 0x78) + 1;
        if ((s32) M2C_FIELD(arg0, s32 *, 0x78) > 0x23) {
            M2C_FIELD(lbl_80386140, M2C_UNK (**)(s32, void *), 0x14)(M2C_FIELD(arg0, s32 *, 0x40), lbl_80386140);
            fn_80141770(1);
            M2C_FIELD(arg0, s32 *, 0x7C) = 5;
        }
    } else {
        M2C_FIELD(arg0, s32 *, 0x78) = 0;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x7C) == 0) {
        fn_80141770(0);
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x70) != 0) {
        return;
    }
    M2C_FIELD(lbl_80386140, M2C_UNK (**)(void *, s32, M2C_UNK), 0x10)(M2C_FIELD(arg0, void **, 0x3C), M2C_FIELD(arg0, s32 *, 0x40), 0);
    var_x = M2C_FIELD(arg0, s32 *, 0x38);
    if (var_x == 1) {
        var_q = (u8 *) M2C_FIELD(arg0, u32 *, 0x40);
        if (((s32) M2C_FIELD(arg0, s32 *, 0x44) == 0) && (memcmp(var_q + 0x4B, &lbl_80389188, 8) == 0)) {
            M2C_FIELD(arg0, s32 *, 0x44) = 1;
            memcpy(var_q + 0x4B, (u8 *) &lbl_802D26D0 + 1, 8);
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 != 0) {
            M2C_FIELD(lbl_80386140, M2C_UNK (**)(s32, void *), 0x14)(M2C_FIELD(arg0, s32 *, 0x40), lbl_80386140);
        }
        var_q = (u8 *) M2C_FIELD(arg0, u32 *, 0x40);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x44) != 0) {
            var_p = (u8 *) &lbl_802D26D0 + 1;
            var_r0 = memcmp(var_p, var_q + 0x4B, 8);
            if (var_r0 < 0) {
                memcpy(var_p, var_q + 0x4B, 8);
                return;
            }
            if (var_r0 > 0) {
                memcpy(var_q + 0x4B, var_p, 8);
            }
        }
        return;
    }
    if (var_x != 0) {
        return;
    }
    var_q = (u8 *) M2C_FIELD(arg0, u32 *, 0x40);
    if (((s32) M2C_FIELD(arg0, s32 *, 0x44) == 0) && (memcmp(var_q + 0x3D, &lbl_80389190, 7) == 0)) {
        M2C_FIELD(arg0, s32 *, 0x44) = 1;
        memcpy(var_q + 0x3D, (u8 *) &lbl_802D26D0 + 9, 7);
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        M2C_FIELD(lbl_80386140, M2C_UNK (**)(s32, void *), 0x14)(M2C_FIELD(arg0, s32 *, 0x40), lbl_80386140);
    }
    var_q = (u8 *) M2C_FIELD(arg0, u32 *, 0x40);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x44) != 0) {
        if (memcmp(var_q + 0x15, var_q + 0x1D, 7) < 0) {
            var_p = var_q + 0x1D;
        } else {
            var_p = var_q + 0x15;
        }
        if (memcmp(var_p, var_q + 0x3D, 7) < 0) {
            var_p = var_q + 0x3D;
        }
        var_q = (u8 *) &lbl_802D26D0 + 9;
        var_r0 = memcmp(var_q, var_p, 7);
        if (var_r0 < 0) {
            memcpy(var_q, var_p, 7);
            return;
        }
        if (var_r0 > 0) {
            memcpy(var_p, var_q, 7);
        }
    }
}