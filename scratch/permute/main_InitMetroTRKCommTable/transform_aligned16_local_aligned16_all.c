#include "types.h"
extern u8 ddh_cc_close[];
extern u8 ddh_cc_initialize[];
extern u8 ddh_cc_initinterrupts[];
extern u8 ddh_cc_open[];
extern u8 ddh_cc_peek[];
extern u8 ddh_cc_post_stop[];
extern u8 ddh_cc_pre_continue[];
extern u8 ddh_cc_read[];
extern u8 ddh_cc_shutdown[];
extern u8 ddh_cc_write[];
extern u8 gdev_cc_close[];
extern u8 gdev_cc_initialize[];
extern u8 gdev_cc_initinterrupts[];
extern u8 gdev_cc_open[];
extern u8 gdev_cc_peek[];
extern u8 gdev_cc_post_stop[];
extern u8 gdev_cc_pre_continue[];
extern u8 gdev_cc_read[];
extern u8 gdev_cc_shutdown[];
extern u8 gdev_cc_write[];
extern u8 udp_cc_close[];
extern u8 udp_cc_initialize[];
extern u8 udp_cc_open[];
extern u8 udp_cc_peek[];
extern u8 udp_cc_post_stop[];
extern u8 udp_cc_pre_continue[];
extern u8 udp_cc_read[];
extern u8 udp_cc_shutdown[];
extern u8 udp_cc_write[];

__declspec(section ".data") extern s8 TRK_Use_BBA;
__declspec(section ".data") extern M2C_UNK gDBCommTable;

u32 InitMetroTRKCommTable(u32 arg0) {
    s32 __attribute__((aligned(16))) temp_r3;
    s32 __attribute__((aligned(16))) temp_r3_2;
    s32 __attribute__((aligned(16))) var_r31;

    var_r31 = 1;
    OSReport();
    TRK_Use_BBA = 0;
    if ((s32) arg0 == 2) {
        OSReport();
        TRK_Use_BBA = 1;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0) = (s32 (*)())(udp_cc_initialize);
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x18) = (s32 (*)())(udp_cc_open);
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x1C) = (s32 (*)())(udp_cc_close);
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x10) = (s32 (*)())(udp_cc_read);
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x14) = (s32 (*)())(udp_cc_write);
        M2C_FIELD(&gDBCommTable, s32 (**)(), 8) = (s32 (*)())(udp_cc_shutdown);
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0xC) = (s32 (*)())(udp_cc_peek);
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x20) = (s32 (*)())(udp_cc_pre_continue);
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x24) = (s32 (*)())(udp_cc_post_stop);
        M2C_FIELD(&gDBCommTable, s32 (**)(), 4) = 0;
        return 0U;
    }
    if ((s32) arg0 == 1) {
        OSReport();
        temp_r3 = Hu_IsStub();
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0) = (s32 (*)()) gdev_cc_initialize;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x18) = (s32 (*)())(gdev_cc_open);
        var_r31 = temp_r3;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x1C) = (s32 (*)())(gdev_cc_close);
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x10) = (s32 (*)()) gdev_cc_read;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x14) = (s32 (*)()) gdev_cc_write;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 8) = (s32 (*)())(gdev_cc_shutdown);
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0xC) = (s32 (*)()) gdev_cc_peek;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x20) = (s32 (*)())(gdev_cc_pre_continue);
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x24) = (s32 (*)())(gdev_cc_post_stop);
        M2C_FIELD(&gDBCommTable, s32 (**)(), 4) = (s32 (*)())(gdev_cc_initinterrupts);
    } else if ((s32) arg0 == 0) {
        OSReport();
        temp_r3_2 = AMC_IsStub();
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0) = (s32 (*)()) ddh_cc_initialize;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x18) = (s32 (*)())(ddh_cc_open);
        var_r31 = temp_r3_2;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x1C) = (s32 (*)())(ddh_cc_close);
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x10) = (s32 (*)()) ddh_cc_read;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x14) = (s32 (*)()) ddh_cc_write;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 8) = (s32 (*)())(ddh_cc_shutdown);
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0xC) = (s32 (*)()) ddh_cc_peek;
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x20) = (s32 (*)())(ddh_cc_pre_continue);
        M2C_FIELD(&gDBCommTable, s32 (**)(), 0x24) = (s32 (*)())(ddh_cc_post_stop);
        M2C_FIELD(&gDBCommTable, s32 (**)(), 4) = (s32 (*)())(ddh_cc_initinterrupts);
    } else {
        OSReport();
        OSReport();
        OSReport();
    }
    return (u32) var_r31;
}
