#include "types.h"

extern M2C_UNK OSDisableScheduler();                       /* extern */
extern M2C_UNK OSEnableScheduler();                     /* extern */
extern M2C_UNK OSLoadContext();                         /* extern */
extern M2C_UNK __OSReschedule();                           /* extern */
__declspec(section ".data") extern M2C_UNK __OSErrorTable;

u32 __OSUnhandledException(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK (**temp_r22)(u8, u32, u32, u32);
    s32 temp_r29;
    s32 temp_r3;
    s32 temp_r3_3;
    s32 temp_r5;
    s32 temp_ret;
    u32 temp_r28;
    u32 temp_r3_2;
    u32 var_r24;

    var_r24 = arg0;
    temp_ret = OSGetTime();
    temp_r5 = M2C_FIELD(arg1, s32 *, 0x19C);
    temp_r28 = (u32) (u64) temp_ret;
    temp_r29 = temp_ret;
    if (!(temp_r5 & 2)) {
        OSReport();
    } else {
        if (((u8) var_r24 == 6) && (temp_r5 & 0x100000) && (((M2C_UNK (*)(M2C_UNK, u32, u32, u32)) M2C_FIELD(&__OSErrorTable, M2C_UNK (**)(M2C_UNK, u32, u32, u32), 0x40)) != NULL)) {
            var_r24 = 0x10;
            temp_r3 = PPCMfmsr();
            PPCMtmsr(temp_r3 | 0x2000);
            temp_r3_2 = *(u32 *)0x800000D8;
            if (temp_r3_2 != 0) {
                OSSaveFPUContext(temp_r3_2);
            }
            PPCMtfpscr(PPCMffpscr() & 0x6005F8FF);
            PPCMtmsr(temp_r3);
            if ((u32) *(void **)0x800000D8 == arg1) {
                OSDisableScheduler();
                M2C_FIELD(&__OSErrorTable, M2C_UNK (**)(M2C_UNK, u32, u32, u32), 0x40)(0x10, arg1, arg2, arg3);
                temp_r3_3 = M2C_FIELD(arg1, s32 *, 0x19C) & 0xFFFFDFFF;
                M2C_FIELD(arg1, s32 *, 0x19C) = temp_r3_3;
                *(void **)0x800000D8 = 0U;
                M2C_FIELD(arg1, s32 *, 0x194) = (s32) (M2C_FIELD(arg1, s32 *, 0x194) & 0x6005F8FF);
                OSEnableScheduler(temp_r3_3);
                __OSReschedule();
            } else {
                M2C_FIELD(arg1, s32 *, 0x19C) = (s32) (M2C_FIELD(arg1, s32 *, 0x19C) & 0xFFFFDFFF);
                *(void **)0x800000D8 = 0U;
            }
            OSLoadContext(arg1);
        }
        temp_r22 = (int (**)(unsigned char, unsigned int, unsigned int, unsigned int)) ((u8 *)&__OSErrorTable + ((var_r24 * 4) & 0x3FC));
        if (((M2C_UNK (*)(u8, u32, u32, u32)) *temp_r22) != NULL) {
            OSDisableScheduler();
            (*temp_r22)((u8) var_r24, arg1, arg2, arg3);
            OSEnableScheduler();
            __OSReschedule();
            OSLoadContext(arg1);
        }
        if ((u8) var_r24 == 8) {
            OSLoadContext(arg1);
        }
        OSReport();
    }
    OSReport();
    OSDumpContext(arg1);
    OSReport();
    OSReport();
    switch ((u8) var_r24) {
    case 2:
        OSReport();
        break;
    case 3:
        OSReport();
        break;
    case 5:
        OSReport();
        break;
    case 6:
        OSReport();
        break;
    case 15:
        OSReport();
        OSReport();
        OSReport();
        OSReport();
        break;
    }
    OSReport();
    return PPCHalt();
}
