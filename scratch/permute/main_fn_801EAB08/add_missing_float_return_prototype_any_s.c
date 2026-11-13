#include "types.h"

extern M2C_UNK memset();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021C270;

u32 fn_801EAB08(u32 arg0) {
    u8 sp_frame[2320] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp20 (*(s32 *)(sp_frame + 0x10))
#define arg_sp24 (*(s32 *)(sp_frame + 0x14))
#define arg_sp28 (*(u8 *)(sp_frame + 0x18))
#define arg_sp2C (*(u8 *)(sp_frame + 0x1C))
#define arg_sp64 (*(s32 *)(sp_frame + 0x54))
#define arg_sp68 (*(u8 *)(sp_frame + 0x58))
#define arg_sp6C (*(u8 *)(sp_frame + 0x5C))
#define arg_spA4 (*(s32 *)(sp_frame + 0x94))
#define arg_spA8 (*(u8 *)(sp_frame + 0x98))
#define arg_spAC (*(u8 *)(sp_frame + 0x9C))
#define arg_sp100 (*(M2C_UNK *)(sp_frame + 0xF0))

    s32 temp_r26;
    s8 var_r28;
    s32 temp_r29;
    s32 temp_r28;
    u16 temp_r27;
    u32 var_r30;
    u8 temp_r30;

    temp_r26 = M2C_FIELD(arg0, s32 *, 0x20);
    temp_r27 = M2C_FIELD(arg0, u16 *, 0x1C);
    temp_r30 = M2C_FIELD(arg0, u8 *, 0x18);
    MWTRACE(1, (s32) ((u8 *)&lbl_8021C270 + 0x1B0));
    if (temp_r30 & 2) {
        memset(&arg_sp64, 0, 0x40);
        arg_sp68 = 0x80;
        arg_sp64 = 0x40;
        arg_sp6C = 0x12;
        fn_801EDF88((s32) &arg_sp64, 0x40);
        return 0U;
    }
    temp_r28 = temp_r30 & 0x40;
    arg_sp20 = (s32) temp_r27;
    if (temp_r28 != 0) {
        var_r30 = TRKTargetAccessARAM((s32) &arg_sp100, temp_r26, &arg_sp20, 1);
    } else {
        /* add `extern f32 fn_801ECFFC(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r30 = fn_801ECFFC((u32) &arg_sp100, (u32) temp_r26, (u32) &arg_sp20, ((temp_r30 >> 3U) & 1) ^ 1, 1U);
    }
    TRKResetBuffer((s32) arg0, 0);
    if ((s32) var_r30 == 0) {
        memset(&arg_spA4, 0, 0x40);
        arg_spAC = (s8) var_r30;
        arg_spA4 = arg_sp20 + 0x40;
        arg_spA8 = 0x80;
        TRKAppendBuffer((void *) arg0, &arg_spA4, 0x40);
        if (temp_r28 != 0) {
            var_r30 = TRKAppendBuffer((void *) arg0, &arg_sp100 + (temp_r26 & 0x1F), arg_sp20);
        } else {
            var_r30 = TRKAppendBuffer((void *) arg0, &arg_sp100, arg_sp20);
        }
    }
    if ((s32) var_r30 != 0) {
        switch (var_r30) {
        case 0x702:
            var_r28 = 0x15;
            break;
        case 0x700:
            var_r28 = 0x13;
            break;
        case 0x704:
            var_r28 = 0x21;
            break;
        case 0x705:
            var_r28 = 0x22;
            break;
        case 0x706:
            var_r28 = 0x20;
            break;
        default:
            var_r28 = 3;
            break;
        }
        memset(&arg_sp24, 0, 0x40);
        arg_sp28 = 0x80;
        arg_sp24 = 0x40;
        arg_sp2C = var_r28;
        fn_801EDF88((s32) &arg_sp24, 0x40);
        return 0U;
    }
    MWTRACE(1, (s32) ((u8 *)&lbl_8021C270 + 0x60));
    temp_r29 = TRKMessageSend((void *) arg0);
    MWTRACE(1, (s32) ((u8 *)&lbl_8021C270 + 0x80));
    return (u32) temp_r29;
}
