#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    u8 pad[0x168];
    u32 arr[1];
} Q;

extern u32 lbl_80227508[4];
extern u8 lbl_802B2900[];
extern const f32 lbl_803876A8;

void *fn_8003D1D4(void *, void *, s32, u32);
void fn_8002010C(void *, s32, s16);
s16 fn_80067D2C(s16, void *, u32, void *, u32);
void fn_8015D214(u32);
void fn_8015D25C(void *);
s32 fn_80044930(void *);
void fn_80044AD0(void *);
void fn_80044A44(void *);
void fn_800449EC(void *);
void fn_80044A18(void *);

void *fn_800447A4(u8 *arg0, s32 arg1, void *arg2) {
    u8 *temp_r31;
    u8 *q;
    u32 a;
    u32 b;
    u32 idx;

    temp_r31 = fn_8003D1D4(lbl_802B2900, arg0, -1, 0xF0);
    if (temp_r31 != NULL) {
        fn_8002010C(temp_r31, 2, ((s16 *)(arg0 + 0x254))[arg1]);
        if (M2C_FIELD(arg0, s16 *, 0xDC) >= 0) {
            M2C_FIELD(temp_r31, s16 *, 0xDC) =
                fn_80067D2C(((s16 *)(arg0 + 0x25A))[arg1], temp_r31, 0,
                            temp_r31 + 0x40,
                            M2C_FIELD(arg0, u16 *, 0x102) | 0x1800);
            M2C_FIELD(temp_r31, u16 *, 0xC8) |= 0x2020;
        } else {
            M2C_FIELD(temp_r31, s16 *, 0xDC) = -1;
            M2C_FIELD(temp_r31, u16 *, 0xC8) |= 0x20;
        }
        M2C_FIELD(temp_r31, void **, 0xC4) = fn_80044930;
        M2C_FIELD(temp_r31, u32 *, 0xA8) = 0;
        M2C_FIELD(temp_r31, f32 *, 0x88) = lbl_803876A8;
        M2C_FIELD(temp_r31, f32 *, 0x84) = lbl_803876A8;
        M2C_FIELD(temp_r31, f32 *, 0x80) = lbl_803876A8;
        M2C_FIELD(temp_r31, u32 *, 0x98) = 0;
        M2C_FIELD(temp_r31, u32 *, 0x94) = 0;
        M2C_FIELD(temp_r31, u32 *, 0x90) = 0;
        M2C_FIELD(temp_r31, s32 *, 0xE0) = arg1;
        if (arg2 != NULL) {
            M2C_FIELD(temp_r31, s32 *, 0xE4) = 2;
        } else {
            M2C_FIELD(temp_r31, s32 *, 0xE4) = M2C_FIELD(temp_r31, s32 *, 0xE0);
        }
        q = M2C_FIELD(temp_r31, u8 **, 0x10);
        a = M2C_FIELD(temp_r31, u32 *, 0xE0);
        b = q[0x155];
        idx = (a != 0) + (b != 0) * 2;
        fn_8015D214(*(u32 *)((u32)q + 0x168 + lbl_80227508[idx] * 4));
        fn_8015D25C(temp_r31 + 0x40);
        M2C_FIELD(temp_r31, void **, 0x20) = fn_80044AD0;
        M2C_FIELD(temp_r31, void **, 0x24) = fn_80044A44;
        M2C_FIELD(temp_r31, void **, 0x2C) = fn_80044A18;
        M2C_FIELD(temp_r31, void **, 0x28) = fn_800449EC;
    }
    return temp_r31;
}
