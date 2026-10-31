#include "types.h"

u32 __DSP_exec_task(u32 arg0, u32 arg1) {
    u32 temp_r3;
    u32 temp_r3_2;

    if (arg0 != 0) {
        DSPSendMailToDSP(M2C_FIELD(arg0, u32 *, 0x18));
        do {

        } while (fn_8014DCB8() != 0U);
        DSPSendMailToDSP(M2C_FIELD(arg0, u32 *, 0x1C));
        do {

        } while (fn_8014DCB8() != 0U);
        DSPSendMailToDSP(M2C_FIELD(arg0, u32 *, 0x20));
        do {

        } while (fn_8014DCB8() != 0U);
    } else {
        DSPSendMailToDSP(0U);
        do {

        } while (fn_8014DCB8() != 0U);
        DSPSendMailToDSP(0U);
        do {

        } while (fn_8014DCB8() != 0U);
        DSPSendMailToDSP(0U);
        do {

        } while (fn_8014DCB8() != 0U);
    }
    DSPSendMailToDSP(M2C_FIELD(arg1, u32 *, 0xC));
    do {

    } while (fn_8014DCB8() != 0U);
    DSPSendMailToDSP(M2C_FIELD(arg1, u32 *, 0x10));
    do {

    } while (fn_8014DCB8() != 0U);
    DSPSendMailToDSP(M2C_FIELD(arg1, u32 *, 0x14));
    do {

    } while (fn_8014DCB8() != 0U);
    if ((u32) M2C_FIELD(arg1, u32 *, 0) == 0U) {
        DSPSendMailToDSP((u32) M2C_FIELD(arg1, u16 *, 0x24));
        do {

        } while (fn_8014DCB8() != 0U);
        DSPSendMailToDSP(0U);
        do {

        } while (fn_8014DCB8() != 0U);
        DSPSendMailToDSP(0U);
        do {

        } while (fn_8014DCB8() != 0U);
        DSPSendMailToDSP(0U);
        do {
            temp_r3_2 = fn_8014DCB8();
        } while (temp_r3_2 != 0);
        return temp_r3_2;
    }
    DSPSendMailToDSP((u32) M2C_FIELD(arg1, u16 *, 0x26));
    do {

    } while (fn_8014DCB8() != 0U);
    DSPSendMailToDSP(M2C_FIELD(arg1, u32 *, 0x18));
    do {

    } while (fn_8014DCB8() != 0U);
    DSPSendMailToDSP(M2C_FIELD(arg1, u32 *, 0x1C));
    do {

    } while (fn_8014DCB8() != 0U);
    DSPSendMailToDSP(M2C_FIELD(arg1, u32 *, 0x20));
    do {
        temp_r3 = fn_8014DCB8();
    } while (temp_r3 != 0);
    return temp_r3;
}
