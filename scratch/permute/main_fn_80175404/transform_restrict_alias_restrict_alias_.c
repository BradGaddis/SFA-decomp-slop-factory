#include "types.h"

typedef struct S_fn_80175404_0 {
    u8 pad_000[0x28];
    s32 f_028;
} S_fn_80175404_0;
typedef struct S_fn_80175404_1 {
    s32 f_000;
    s32 f_004;
    s32 f_008;
} S_fn_80175404_1;
typedef struct S_fn_80175404_2 {
    u8 pad_000[0x20];
    s32 f_020;
} S_fn_80175404_2;
extern void DCFlushRange(s32, s32);
extern s32 lbl_80386920;
extern u8 lbl_802FB050[];

void fn_80175404(void * __restrict arg0, u8 * __restrict arg1, u8 * __restrict arg2) {
    void *self = arg0;
    s32 temp_r31;
    void *temp_r4;
    void *temp_r6;
    void *temp_r8;

    temp_r31 = arg1 - self;
    DCFlushRange((s32) self, temp_r31);
    temp_r6 = (void *)(M2C_FIELD(lbl_802FB050, s32 *, 0x20) + ((s32) (arg2 + 1) * 8));
    temp_r8 = M2C_FIELD(temp_r6, void **, 4);
    temp_r4 = (void *)(M2C_FIELD((lbl_802FB050 + (lbl_80386920 * 4)), s32 *, 0x28) - 0xC);
    if (temp_r8 == NULL) {
        M2C_FIELD(temp_r6, void **, 0) = temp_r4;
    } else {
        M2C_FIELD(temp_r8, void **, 4) = temp_r4;
    }
    M2C_FIELD(temp_r4, s32 *, 4) = 0;
    M2C_FIELD(temp_r4, void **, 0) = self;
    M2C_FIELD(temp_r4, s32 *, 8) = temp_r31;
    M2C_FIELD(temp_r6, void **, 4) = temp_r4;
    M2C_FIELD((lbl_802FB050 + (lbl_80386920 * 4)), void **, 0x28) = temp_r4;
}
