#include "types.h"

u32 AMC_IsStub();                                   /* extern */
u32 Hu_IsStub();                                    /* extern */
__declspec(section ".data") extern s8 TRK_Use_BBA;
__declspec(section ".data") extern M2C_UNK gDBCommTable;

extern M2C_UNK udp_cc_open;
extern M2C_UNK udp_cc_close;
extern M2C_UNK udp_cc_read;
extern M2C_UNK udp_cc_write;
extern M2C_UNK udp_cc_shutdown;
extern M2C_UNK udp_cc_peek;
extern M2C_UNK udp_cc_pre_continue;
extern M2C_UNK udp_cc_post_stop;
extern M2C_UNK gdev_cc_initialize;
extern M2C_UNK gdev_cc_open;
u32 InitMetroTRKCommTable(u32 arg0) {
    u32 temp_r3_2;
        return var_r31;
    f32 temp_f1;
    u32 var_r31;

    var_r31 = 1;
    temp_f1 = M2C_BITWISE(f32, OSReport(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    TRK_Use_BBA = 0;
    switch ((s32) arg0) {                           /* irregular */
    case 2:
        OSReport(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        TRK_Use_BBA = 1;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0) = udp_cc_initialize;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x18) = (int (*)(...)) (udp_cc_open);
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x1C) = (int (*)(...)) (udp_cc_close);
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x10) = (int (*)(...)) ((int (*)(...)) (udp_cc_read));
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x14) = (int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) (udp_cc_write)))))))))))))));
        M2C_FIELD(&gDBCommTable, s32 (**)(), 8) = (int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) (udp_cc_shutdown)))))))))))))));
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0xC) = (int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) (udp_cc_peek)))))))))))))));
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x20) = (int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) (udp_cc_pre_continue)))))))))))))));
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x24) = (int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) (udp_cc_post_stop))))))))))))));
        M2C_FIELD(&gDBCommTable, s32 (**)(), 4) = NULL;
        return 0U;
    case 1:
        OSReport(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        temp_r3 = Hu_IsStub();
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0) = (s32 (*)()) gdev_cc_initialize;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x18) = (int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) (gdev_cc_open))))))))))))));
        var_r31 = temp_r3;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x1C) = gdev_cc_close;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x10) = (s32 (*)()) gdev_cc_read;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x14) = (s32 (*)()) gdev_cc_write;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 8) = gdev_cc_shutdown;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0xC) = (s32 (*)()) gdev_cc_peek;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x20) = gdev_cc_pre_continue;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x24) = gdev_cc_post_stop;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 4) = gdev_cc_initinterrupts;
block_7:
    u32 temp_r3;
    case 0:
        OSReport(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        temp_r3_2 = AMC_IsStub();
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0) = (s32 (*)()) ddh_cc_initialize;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x18) = ddh_cc_open;
        var_r31 = temp_r3_2;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x1C) = ddh_cc_close;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x10) = (s32 (*)()) ddh_cc_read;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x14) = (s32 (*)()) ddh_cc_write;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 8) = ddh_cc_shutdown;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0xC) = (s32 (*)()) ddh_cc_peek;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x20) = ddh_cc_pre_continue;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x24) = ddh_cc_post_stop;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 4) = ddh_cc_initinterrupts;
        goto block_7;
    default:
        OSReport(M2C_BITWISE(f32, OSReport(M2C_BITWISE(f32, OSReport(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        goto block_7;
    }
}
