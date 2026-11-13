#include "types.h"

typedef struct S_fn_801754B0_0 {
    u8 pad_000[0x28];
    s32 f_028;
} S_fn_801754B0_0;
typedef struct S_fn_801754B0_1 {
    u8 pad_000[0x10];
    s32 f_010;
    s32 f_014;
} S_fn_801754B0_1;
extern void DCFlushRange(s32, s32);
extern s32 lbl_80386920;
extern u8 lbl_802FB050[];

void fn_801754B0(void * __restrict arg0, u8 * __restrict arg1) {
    void *self = arg0;
    s32 temp_r31;
    void *temp_r6;
    void *temp_r8;

    temp_r31 = arg1 - self;
    DCFlushRange((s32) self, temp_r31);
    temp_r8 = M2C_FIELD(M2C_FIELD(lbl_802FB050, void **, 0x20), void **, 0x14);
    temp_r6 = (void *)(M2C_FIELD((lbl_802FB050 + (lbl_80386920 * 4)), s32 *, 0x28) - 0xC);
    if (temp_r8 == NULL) {
        M2C_FIELD(M2C_FIELD(lbl_802FB050, void **, 0x20), void **, 0x10) = temp_r6;
    } else {
        M2C_FIELD(temp_r8, void **, 4) = temp_r6;
    }
    M2C_FIELD(temp_r6, s32 *, 4) = 0;
    M2C_FIELD(temp_r6, void **, 0) = self;
    M2C_FIELD(temp_r6, s32 *, 8) = temp_r31;
    M2C_FIELD(M2C_FIELD(lbl_802FB050, void **, 0x20), void **, 0x14) = temp_r6;
    M2C_FIELD((lbl_802FB050 + (lbl_80386920 * 4)), void **, 0x28) = temp_r6;
}
