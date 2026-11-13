#include "types.h"

__declspec(section ".data") extern s8 TRK_Use_BBA;
__declspec(section ".data") extern M2C_UNK gDBCommTable;

u32 InitMetroTRKCommTable(u32 arg0) {
    f32 temp_f1;
    s32 temp_r3;
    s32 temp_r3_2;
    u32 phi_r31;

    __m2c_bw1 = (OSReport(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    TRK_Use_BBA = 0;
    phi_r31 = 1U;
    __typeof__(OSReport(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    f32 __m2c_bw2;
    __typeof__(OSReport(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    if ((s32) arg0 == 2) {
        OSReport(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        TRK_Use_BBA = 1;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0) = udp_cc_initialize;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x18) = udp_cc_open;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x1C) = udp_cc_close;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x10) = udp_cc_read;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x14) = udp_cc_write;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 8) = udp_cc_shutdown;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0xC) = udp_cc_peek;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x20) = udp_cc_pre_continue;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x24) = udp_cc_post_stop;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 4) = NULL;
        return 0U;
    }
    if ((s32) arg0 == 1) {
        OSReport(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        temp_r3 = Hu_IsStub();
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0) = (s32 (*)()) gdev_cc_initialize;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x18) = gdev_cc_open;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x1C) = gdev_cc_close;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x10) = (s32 (*)()) gdev_cc_read;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x14) = (s32 (*)()) gdev_cc_write;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 8) = gdev_cc_shutdown;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0xC) = (s32 (*)()) gdev_cc_peek;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x20) = gdev_cc_pre_continue;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x24) = gdev_cc_post_stop;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 4) = gdev_cc_initinterrupts;
        phi_r31 = (u32) temp_r3;
    } else if ((s32) arg0 == 0) {
        OSReport(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        temp_r3_2 = AMC_IsStub();
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0) = (s32 (*)()) ddh_cc_initialize;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x18) = ddh_cc_open;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x1C) = ddh_cc_close;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x10) = (s32 (*)()) ddh_cc_read;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x14) = (s32 (*)()) ddh_cc_write;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 8) = ddh_cc_shutdown;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0xC) = (s32 (*)()) ddh_cc_peek;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x20) = ddh_cc_pre_continue;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x24) = ddh_cc_post_stop;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 4) = ddh_cc_initinterrupts;
        phi_r31 = (u32) temp_r3_2;
    } else {
        __m2c_bw3 = (OSReport(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
        __m2c_bw2 = (OSReport((*( f32 *)(void *)&__m2c_bw3), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
        OSReport((*( f32 *)(void *)&__m2c_bw2), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    }
    return phi_r31;
}