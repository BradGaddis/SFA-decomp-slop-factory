#include "types.h"

M2C_UNK DVDInit();                                  /* extern */
M2C_UNK OSSetArenaLo(u32);                          /* extern */
u32 fn_801306F0();                  /* extern */
s32 fn_8013F0D8();                                  /* extern */
M2C_UNK memcpy(u32, void *, M2C_UNK);               /* extern */
extern s32 __OSIsGcam;
extern void fn_801306A4();
__declspec(section ".data") extern M2C_UNK lbl_80263208;
extern s32 lbl_803864D8;
extern s32 lbl_803864DC;

extern M2C_UNK OSReport;
u32 fn_801307B4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    M2C_UNK spDC;
    u32 spD4;
    u32 spD0;
    u32 spCC;
    u32 (*spC8)();
    s32 (*spC4)(u32 *, u32 *, u32 *);
    M2C_UNK (*spC0)(u32 (*)(f32, f32, f32, f32, f32, f32, f32, f32), M2C_UNK);
    M2C_UNK sp8C;
    M2C_UNK sp5C;
    M2C_UNK sp2C;
    s32 temp_r3_2;
    s32 var_r0;
    s32 var_r0_2;
    u32 temp_r28;
    u32 temp_r30;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_ret;
    u32 var_r27;
    void *temp_r3;

    var_r27 = arg0;
    OSDisableInterrupts(arg0);
    temp_r3 = (void *)(fn_8012EE04(0x1CU, 1U, M2C_ERROR(/* Read from unset register $r5 */)));
    M2C_FIELD(temp_r3, s32 *, 0) = 1;
    M2C_FIELD(temp_r3, u32 *, 4) = arg1;
    M2C_FIELD(temp_r3, u32 *, 0xC) = arg2;
    M2C_FIELD(temp_r3, u32 *, 0x10) = arg3;
    M2C_FIELD(temp_r3, u32 *, 0x14) = arg4;
    if ((s32) arg4 == 0) {
        M2C_FIELD(temp_r3, u32 *, 0x18) = fn_8012EE04(0x2000U, 1U, M2C_ERROR(/* Read from unset register $r5 */));
        fn_80130474(M2C_FIELD(temp_r3, u32 *, 0x18), arg5, arg6);
    }
    DVDInit();
    fn_8013ED34(fn_8013ED24(1));
    lbl_803864D8 = 0;
    fn_8013F1D0((u32) &fn_801306A4);
    __OSMaskInterrupts(-0x20U);
    temp_ret = __OSUnmaskInterrupts(0x400U);
    OSEnableInterrupts(temp_ret, (u32) (u64) temp_ret);
loop_7:
    if ((s32) lbl_803864D8 != 1) {
        if (fn_8013F0D8() == 0) {
            fn_80134818(0U);
        }
        goto loop_7;
    }
    if ((s32) __OSIsGcam == 0) {
        if ((u8) M2C_FIELD(fn_8013F0D0(), u8 *, 8) != 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 != 0) {
            fn_80143ABC(0U);
            fn_80143AE8(0U);
            fn_8013EA5C((u32) &spDC);
loop_18:
            if (fn_8013EC2C((u32) &spDC) != 0) {
                if (fn_8013F0D8() == 0) {
                    fn_80134818(0U);
                }
                goto loop_18;
            }
            fn_801437FC(0U);
        }
    }
    temp_r30 = fn_8012EE04(0x20U, 0x20U, M2C_ERROR(/* Read from unset register $r5 */));
    fn_80130638(temp_r30, 0x20U, fn_801306F0());
    fn_80130638(0x81200000U, (M2C_FIELD(temp_r30, s32 *, 0x14) + 0x1F) & 0xFFFFFFE0, fn_801306F0() + 0x20);
    ICInvalidateRange(0x81200000U, (M2C_FIELD(temp_r30, s32 *, 0x14) + 0x1F) & 0xFFFFFFE0, M2C_ERROR(/* Read from unset register $r5 */));
    if (fn_801FA6C0(temp_r30, (u32) &lbl_80263208, 0xAU) > 0) {
        var_r0_2 = 1;
    } else {
        var_r0_2 = 0;
    }
    if (var_r0_2 != 0) {
        if ((u32) (var_r27 + 0x10000) == -1U) {
            temp_r3_2 = lbl_803864DC;
            if (temp_r3_2 != 0) {

            } else if ((s32) *(s32 *)0x800030F4 != 0) {
                temp_r3_3 = fn_8012EE04(0x40U, 0x20U, M2C_ERROR(/* Read from unset register $r5 */));
                fn_8013E710((u32) &sp5C, temp_r3_3, 0x40U, (u32) *(s32 *)0x800030F4, 0U, 0U);
loop_33:
                if (fn_8013EC2C((u32) &sp5C) != 0) {
                    if (fn_8013F0D8() == 0) {
                        fn_80134818(0U);
                    }
                    goto loop_33;
                }
                lbl_803864DC = (int) (*(u8 **)0x800030F4 + M2C_FIELD(temp_r3_3, s32 *, 0x38));
            } else {
                lbl_803864DC = 0x2440;
            }
            var_r27 = temp_r3_2 + M2C_FIELD(temp_r30, s32 *, 0x14) + 0x20;
        }
        M2C_FIELD(temp_r3, u32 *, 8) = var_r27;
        M2C_FIELD(temp_r30, M2C_UNK (**)(M2C_UNK (**)(u32 (*)(f32, f32, f32, f32, f32, f32, f32, f32), M2C_UNK), s32 (**)(u32 *, u32 *, u32 *), u32 (**)()), 0x10)(&spC0, &spC4, &spC8);
        temp_r3_4 = fn_8012EE04(0x1CU, 1U, M2C_ERROR(/* Read from unset register $r5 */));
        memcpy(temp_r3_4, temp_r3, 0x1C);
        *(u32 *)0x800030F0 = temp_r3_4;
        spC0((unsigned int (*)(float, float, float, float, float, float, float, float)) OSReport, (unsigned int (*)(float, float, float, float, float, float, float, float)) 0x80000000);
        OSSetArenaLo(temp_r3_4);
loop_47:
        if (spC4(&spCC, &spD0, &spD4) != 0) {
            fn_8013E710((u32) &sp2C, spCC, spD0, spD4, 0U, 0U);
loop_46:
            if (fn_8013EC2C((u32) &sp2C) != 0) {
                if (fn_8013F0D8() == 0) {
                    fn_80134818(0U);
                }
                goto loop_46;
            }
            goto loop_47;
        }
        temp_r28 = spC8();
        temp_r3_5 = fn_8012EE04(0x1CU, 1U, M2C_ERROR(/* Read from unset register $r5 */));
        memcpy(temp_r3_5, (void *) temp_r3, 0x1C);
        *(void **)0x800030F0 = (void *) (temp_r3_5);
        M2C_FIELD((void *)0xCC003000, s32 *, 0x24) = 7;
        OSDisableInterrupts(0xCC003000U);
        return fn_801305FC(temp_r28);
    }
    *(u32 *)0x812FDFF0 = arg2;
    *(u32 *)0x812FDFEC = arg3;
    *(s8 *)0x800030E2 = 1;
    fn_8013E710((u32) &sp8C, 0x81300000U, (M2C_FIELD(temp_r30, s32 *, 0x18) + 0x1F) & 0xFFFFFFE0, fn_801306F0(0x80000000, 0x81300000) + M2C_FIELD(temp_r30, s32 *, 0x14) + 0x20, 0U, 0U);
loop_54:
    if (fn_8013EC2C((u32) &sp8C) != 0) {
        if (fn_8013F0D8() == 0) {
            fn_80134818(0U);
        }
        goto loop_54;
    }
    ICFlashInvalidate(OSDisableInterrupts(ICInvalidateRange(0x81300000U, (M2C_FIELD(temp_r30, s32 *, 0x18) + 0x1F) & 0xFFFFFFE0, M2C_ERROR(/* Read from unset register $r5 */))));
    return fn_801305FC(0x81300000U);
}
