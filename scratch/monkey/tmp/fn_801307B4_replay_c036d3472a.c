#include "types.h"

extern M2C_UNK memcpy();               /* extern */
extern s32 __OSIsGcam;
extern void fn_801306A4();
__declspec(section ".data") extern M2C_UNK lbl_80263208;
extern s32 lbl_803864D8;
extern s32 lbl_803864DC;

u32 fn_801307B4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    M2C_UNK spDC;
    s32 spD4;
    s32 spD0;
    void *spCC;
    u32 (*spC8)();
    s32 (*spC4)(void **, s32 *, s32 *);
    M2C_UNK (*spC0)(u32 (*)(f32, f32, f32, f32, f32, f32, f32, f32), M2C_UNK);
    M2C_UNK sp8C;
    M2C_UNK sp5C;
    M2C_UNK sp2C;
    u32 temp_r28;
    u32 temp_r30;
    u32 temp_r3_3;
    u32 temp_r3_4;
    void *temp_r3;
    void *temp_r3_2;
    s32 phi_r0;
    s32 phi_r0_2;
    u32 phi_r27;

    OSDisableInterrupts();
    temp_r3 = fn_8012EE04(0x1CU, 1U, M2C_ERROR(/* Read from unset register $r5 */));
    M2C_FIELD(temp_r3, s32 *, 0) = 1;
    M2C_FIELD(temp_r3, u32 *, 4) = arg1;
    M2C_FIELD(temp_r3, u32 *, 0xC) = arg2;
    M2C_FIELD(temp_r3, u32 *, 0x10) = arg3;
    M2C_FIELD(temp_r3, u32 *, 0x14) = arg4;
    phi_r27 = arg0;
    if ((s32) arg4 == 0) {
        M2C_FIELD(temp_r3, u32 *, 0x18) = fn_8012EE04(0x2000U, 1U, M2C_ERROR(/* Read from unset register $r5 */));
        fn_80130474(M2C_FIELD(temp_r3, u32 *, 0x18), arg5, arg6);
    }
    DVDInit();
    fn_8013ED24(1);
    DVDResume();
    lbl_803864D8 = 0;
    fn_8013F1D0((u32) &fn_801306A4);
    __OSMaskInterrupts(-0x20);
    __OSUnmaskInterrupts(0x400);
    OSEnableInterrupts();
loop_7:
    if ((s32) lbl_803864D8 != 1) {
        if (DVDCheckDisk() == 0) {
            fn_80134818(0);
        }
        goto loop_7;
    }
    if ((s32) __OSIsGcam == 0) {
        if ((u8) M2C_FIELD(DVDGetCurrentDiskID(), u8 *, 8) != 0) {
            phi_r0 = 1;
        } else {
            phi_r0 = 0;
        }
        if (phi_r0 != 0) {
            fn_80143ABC(0);
            fn_80143AE8(0);
            fn_8013EA5C(&spDC, 0);
loop_18:
            if (DVDGetCommandBlockStatus(&spDC) != 0) {
                if (DVDCheckDisk() == 0) {
                    fn_80134818(0);
                }
                goto loop_18;
            }
            fn_801437FC(0);
        }
    }
    temp_r30 = fn_8012EE04(0x20U, 0x20U, M2C_ERROR(/* Read from unset register $r5 */));
    fn_80130638(temp_r30, 0x20U, fn_801306F0());
    fn_80130638(0x81200000U, (M2C_FIELD(temp_r30, s32 *, 0x14) + 0x1F) & 0xFFFFFFE0, fn_801306F0() + 0x20);
    ICInvalidateRange((void *)0x81200000, (M2C_FIELD(temp_r30, s32 *, 0x14) + 0x1F) & 0xFFFFFFE0);
    if (strncmp((void *) temp_r30, &lbl_80263208, 0xA) > 0) {
        phi_r0_2 = 1;
    } else {
        phi_r0_2 = 0;
    }
    if (phi_r0_2 != 0) {
        if ((u32) (arg0 + 0x10000) == 0xFFFF) {
            if ((s32) lbl_803864DC != 0) {

            } else if ((s32) *(s32 *)0x800030F4 != 0) {
                temp_r3_2 = fn_8012EE04(0x40U, 0x20U, M2C_ERROR(/* Read from unset register $r5 */));
                fn_8013E710(&sp5C, temp_r3_2, 0x40, *(s32 *)0x800030F4, 0, 0);
loop_33:
                if (DVDGetCommandBlockStatus(&sp5C) != 0) {
                    if (DVDCheckDisk() == 0) {
                        fn_80134818(0);
                    }
                    goto loop_33;
                }
                lbl_803864DC = *(void *)0x800030F4 + M2C_FIELD(temp_r3_2, s32 *, 0x38);
            } else {
                lbl_803864DC = 0x2440;
            }
            phi_r27 = lbl_803864DC + M2C_FIELD(temp_r30, s32 *, 0x14) + 0x20;
        }
        M2C_FIELD(temp_r3, u32 *, 8) = phi_r27;
        M2C_FIELD(temp_r30, M2C_UNK (**)(M2C_UNK (**)(u32 (*)(f32, f32, f32, f32, f32, f32, f32, f32), M2C_UNK), s32 (**)(void **, s32 *, s32 *), u32 (**)()), 0x10)(&spC0, &spC4, &spC8);
        temp_r3_3 = fn_8012EE04(0x1CU, 1U, M2C_ERROR(/* Read from unset register $r5 */));
        memcpy(temp_r3_3, temp_r3, 0x1C);
        *(u32 *)0x800030F0 = temp_r3_3;
        spC0(OSReport, 0x80000000);
        OSSetArenaLo((void *) temp_r3_3);
loop_47:
        if (spC4(&spCC, &spD0, &spD4) != 0) {
            fn_8013E710(&sp2C, spCC, spD0, spD4, 0, 0);
loop_46:
            if (DVDGetCommandBlockStatus(&sp2C) != 0) {
                if (DVDCheckDisk() == 0) {
                    fn_80134818(0);
                }
                goto loop_46;
            }
            goto loop_47;
        }
        temp_r28 = spC8();
        temp_r3_4 = fn_8012EE04(0x1CU, 1U, M2C_ERROR(/* Read from unset register $r5 */));
        memcpy(temp_r3_4, temp_r3, 0x1C);
        *(void *)0x800030F0 = temp_r3_4;
        M2C_FIELD((void *)0xCC003000, s32 *, 0x24) = 7;
        OSDisableInterrupts();
        return fn_801305FC(temp_r28);
    }
    *(u32 *)0x812FDFF0 = arg2;
    *(u32 *)0x812FDFEC = arg3;
    *(s8 *)0x800030E2 = 1;
    fn_8013E710(&sp8C, (void *)0x81300000, (M2C_FIELD(temp_r30, s32 *, 0x18) + 0x1F) & 0xFFFFFFE0, fn_801306F0() + M2C_FIELD(temp_r30, s32 *, 0x14) + 0x20, 0, 0);
loop_54:
    if (DVDGetCommandBlockStatus(&sp8C) != 0) {
        if (DVDCheckDisk() == 0) {
            fn_80134818(0);
        }
        goto loop_54;
    }
    ICInvalidateRange((void *)0x81300000, (M2C_FIELD(temp_r30, s32 *, 0x18) + 0x1F) & 0xFFFFFFE0);
    OSDisableInterrupts();
    ICFlashInvalidate();
    return fn_801305FC(0x81300000U);
}