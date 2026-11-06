#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;

u32 fn_800D3988(u32 arg0, u32 arg1, f32 farg0, f32 farg1) {
    void *var_r25;
    void *temp_r3_2;
    void *temp_r28;
    void *temp_r27;
    void *temp_r26;
    void *temp_r24;
    void *temp_r23;
    u8 temp_r22;
    u32 temp_r4_2;
    u32 temp_r4;
    u32 temp_r3;

    temp_r3_2 = (void *)(fn_800EBFD4((s32) arg0));
    if (temp_r3_2 == NULL) {
        temp_r4 = M2C_FIELD(arg0, u32 *, 0x1A4);
        if (temp_r4 != 0) {
            fn_8003CFD0((u32) &lbl_802B2900, temp_r4);
            M2C_FIELD(arg0, u32 *, 0x1A4) = 0U;
        }
        M2C_FIELD(arg0, u8 *, 0x1A8) = 0U;
        if ((u8) M2C_FIELD(arg0, u8 *, 0x1A8) != 0) {
            M2C_FIELD(arg0, void **, 0x18C) = NULL;
            M2C_FIELD(arg0, void **, 0x190) = NULL;
            M2C_FIELD(arg0, void **, 0x194) = NULL;
            M2C_FIELD(arg0, void **, 0x198) = NULL;
            M2C_FIELD(arg0, void **, 0x19C) = NULL;
            M2C_FIELD(arg0, void **, 0x1A0) = NULL;
            M2C_FIELD(arg0, u16 *, 0x44) = (u16) (M2C_FIELD(arg0, u16 *, 0x44) | 0x800);
        } else {
            M2C_FIELD(arg0, u16 *, 0x44) = (u16) (M2C_FIELD(arg0, u16 *, 0x44) & 0xFFFFF7FF);
        }
        return 0U;
    }
    temp_r3 = fn_800EBD3C((u32) temp_r3_2, arg1, farg0, farg1);
    if (temp_r3 == 0) {
        fn_8003CFD0((u32) &lbl_802B2900, (u32) temp_r3_2);
        return 0U;
    }
    temp_r23 = (void *)(fn_800EC0E4(temp_r3_2));
    temp_r24 = (void *)(fn_800EC044(temp_r3_2));
    if ((u8) M2C_FIELD(temp_r3_2, u8 *, 0x3A) != 0) {
        var_r25 = NULL;
    } else {
        var_r25 = (void *)(fn_800EC064(temp_r3_2));
    }
    temp_r26 = (void *)(fn_800EC084(temp_r3_2));
    temp_r27 = (void *)(fn_800EC0A4(temp_r3_2));
    temp_r28 = (void *)(fn_800EC0C4(temp_r3_2));
    temp_r4_2 = M2C_FIELD(arg0, u32 *, 0x1A4);
    temp_r22 = M2C_FIELD(temp_r3_2, u8 *, 0x3B);
    if (temp_r4_2 != 0) {
        fn_8003CFD0((u32) &lbl_802B2900, temp_r4_2);
        M2C_FIELD(arg0, u32 *, 0x1A4) = 0U;
    }
    M2C_FIELD(arg0, u8 *, 0x1A8) = temp_r22;
    if ((u8) M2C_FIELD(arg0, u8 *, 0x1A8) != 0) {
        M2C_FIELD(arg0, void **, 0x18C) = temp_r28;
        M2C_FIELD(arg0, void **, 0x190) = temp_r27;
        M2C_FIELD(arg0, void **, 0x194) = temp_r26;
        M2C_FIELD(arg0, void **, 0x198) = var_r25;
        M2C_FIELD(arg0, void **, 0x19C) = temp_r24;
        M2C_FIELD(arg0, void **, 0x1A0) = temp_r23;
        M2C_FIELD(arg0, u16 *, 0x44) = (u16) (M2C_FIELD(arg0, u16 *, 0x44) | 0x800);
    } else {
        M2C_FIELD(arg0, u16 *, 0x44) = (u16) (M2C_FIELD(arg0, u16 *, 0x44) & 0xFFFFF7FF);
    }
    M2C_FIELD(arg0, u32 *, 0x1A4) = (u32) temp_r3_2;
    return temp_r3;
}
