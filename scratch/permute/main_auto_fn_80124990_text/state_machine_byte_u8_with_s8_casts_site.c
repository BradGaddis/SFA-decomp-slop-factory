#include "types.h"

extern M2C_UNK fn_80114998();                              /* extern */
extern M2C_UNK fn_801149B4();                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_8038A87C;

u32 fn_80124990(u32 arg0, u32 arg1) {
#define arg_sp0 (*(void* *)(sp_frame + 0x10))
#define arg_sp10 (*(M2C_UNK *)(sp_frame + 0x00))
#define arg_sp7C (*(s32 *)(sp_frame + 0x6C))

    s16 temp_r3_2;
    u8 temp_r3;
    u32 temp_r0;
    s16 phi_r0;
    u32 phi_r3;
    u8 sp_frame[128] __attribute__((aligned(16)));

    fn_80114998();
    if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) == 1) {
        temp_r0 = M2C_FIELD(arg0, u32 *, 0x104);
        switch (temp_r0) {
        case 1:
            temp_r3 = fn_801147AC(0x25U);
            fn_801149B4((s16) (((s32) (-temp_r3 | temp_r3) >> 0x1F) + 2));
            break;
        case 2:
            fn_801149B4((s16) ((M2C_FIELD(&lbl_802A2D20, s32 *, 0xC) >= 0xDC) + 3), M2C_FIELD(&lbl_802A2D20, s32 *, 0xC));
            break;
        case 3:
            fn_801149B4((s16) ((M2C_FIELD(&lbl_802A2D20, s32 *, 0xC) >= 0x15E) + 5), M2C_FIELD(&lbl_802A2D20, s32 *, 0xC));
            break;
        case 4:
            temp_r0 = fn_80110754(1);
            phi_r0 = 1;
            if ((s32) temp_r0 != 0) {
                phi_r0 = 3;
            }
            fn_801149B4(phi_r0);
            break;
        case 7:
            if ((fn_80110780(1) == 0) && (fn_80110714(1) == 0)) {
                fn_801149B4(1);
            }
            break;
        case 8:
            if ((s16) (lbl_8038A87C * (f32) M2C_FIELD(&lbl_802A2B60, s16 *, 0x1C)) <= (s32) (M2C_FIELD(&lbl_802A2B60, s16 *, 0x1E) - M2C_FIELD(&lbl_802A2B60, s16 *, 0x1C))) {
                fn_801149B4(2);
            }
            break;
        case 9:
            fn_801149B4((s16) ((M2C_FIELD(&lbl_802A2D20, s32 *, 0xC) >= 0xC8) + 4), M2C_FIELD(&lbl_802A2D20, s32 *, 0xC));
            break;
        case 10:
            if ((fn_80110780(3) == 0) && (fn_80110714(3) == 0)) {
                fn_801149B4(6);
            }
            break;
        case 11:
            fn_801149B4((s16) ((M2C_FIELD(&lbl_802A2D20, s32 *, 0xC) >= 0x12C) + 7), M2C_FIELD(&lbl_802A2D20, s32 *, 0xC));
            break;
        case 15:
            fn_801149B4((s16) ((M2C_FIELD(&lbl_802A2D20, s32 *, 0xC) >= 0x50) + 1), M2C_FIELD(&lbl_802A2D20, s32 *, 0xC));
            break;
        case 16:
            if ((fn_80110780(2) == 0) && (fn_80110714(2) == 0)) {
                fn_801149B4(3);
            }
            break;
        case 17:
            if ((fn_80110780(3) == 0) && (fn_80110714(3) == 0)) {
                fn_801149B4(4);
            }
            break;
        case 19:
            if ((fn_80110780(1) == 0) && (fn_80110714(1) == 0)) {
                fn_801149B4(7);
            }
            break;
        case 20:
            fn_801149B4((s16) ((M2C_FIELD(&lbl_802A2D20, s32 *, 0xC) >= 0xC8) + 9), M2C_FIELD(&lbl_802A2D20, s32 *, 0xC));
            break;
        }
        return fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    fn_80106FBC(&arg_sp10);
    temp_r3_2 = M2C_FIELD(arg0, s16 *, 0x100);
    phi_r3 = (u32) temp_r3_2;
    if ((s32) (arg_sp7C - temp_r3_2) > 4) {
        phi_r3 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    return phi_r3;
}
