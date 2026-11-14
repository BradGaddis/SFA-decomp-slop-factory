#include "types.h"






#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

M2C_UNK DVDInit();                                  /* extern */
M2C_UNK EXIInit();                                  /* extern */
M2C_UNK OSExceptionInit_8012DBB8();                 /* extern */
u32 OSGetArenaHi();                                 /* extern */
f32 OSGetArenaLo();                                 /* extern */
s32 OSGetResetCode();                               /* extern */
M2C_UNK OSInitAlarm();                              /* extern */
M2C_UNK OSSetArenaHi(M2C_UNK *);                    /* extern */
M2C_UNK OSSetArenaLo(u32);                          /* extern */
M2C_UNK PPCSetFpNonIEEEMode();                      /* extern */
M2C_UNK SIInit();                                   /* extern */
M2C_UNK __OSCacheInit();                            /* extern */
M2C_UNK __OSContextInit();                          /* extern */
M2C_UNK __OSGetExecParams(void *);                  /* extern */
M2C_UNK __OSInitSram();                             /* extern */
M2C_UNK __OSInitSystemCall();                       /* extern */
M2C_UNK __OSInterruptInit();                        /* extern */
M2C_UNK __OSModuleInit();                           /* extern */
u32 __OSThreadInit();                               /* extern */
extern "C" M2C_UNK memset(...);
extern "C" M2C_UNK lbl_802624C0;
extern "C" s32 AreWeInitialized_803864A0;
extern "C" u32 BI2DebugFlagHolder_80386488;
extern "C" u32 *BI2DebugFlag_80386484;
extern "C" void *BootInfo_80386480;
extern "C" M2C_UNK DriveInfo_802DD500;
extern "C" M2C_UNK __ArenaHi;
extern "C" M2C_UNK __ArenaLo;
extern "C" s32 __DVDLongFileNameFlag;
extern "C" s32 __OSInIPL;
extern "C" s32 __OSIsGcam;
extern "C" void __OSResetSWInterruptHandler();
extern "C" M2C_UNK __OSStartTime;
extern "C" u32 __OSVersion;
extern "C" s32 __PADSpec;
extern "C" M2C_UNK _stack_addr;

extern "C" M2C_UNK PPCMtpmc4(...);
extern "C" M2C_UNK PPCMtpmc3(...);
extern "C" M2C_UNK PPCMtpmc2(...);
extern "C" M2C_UNK PPCMtpmc1(...);
extern "C" M2C_UNK PPCMtmmcr1(...);
extern "C" M2C_UNK PPCMtmmcr0(...);
extern "C" M2C_UNK OSDisableInterrupts(...);
extern "C" M2C_UNK __OSGetSystemTime(...);
extern "C" M2C_UNK __OSSetInterruptHandler(...);
extern "C" M2C_UNK OSReport(...);
extern "C" M2C_UNK __OSInitMemoryProtection(...);
extern "C" M2C_UNK __OSInitAudioSystem(...);
    extern M2C_UNK EnableMetroTRKInterrupts();
extern "C" M2C_UNK OSRegisterVersion(...);
extern "C" M2C_UNK PPCDisableSpeculation(...);
extern "C" M2C_UNK DVDInquiryAsync(...);
extern "C" M2C_UNK DCInvalidateRange(...);
extern "C" M2C_UNK OSEnableInterrupts(...);
extern "C" M2C_UNK PPCMfhid2(...);
extern "C" M2C_UNK PPCMthid2(...);
extern "C" u32 OSInit(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK *var_r3;
    M2C_UNK *var_r3_2;
    M2C_UNK *var_r3_3;
    f32 temp_f1;
    f32 temp_ret_5;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_r30_2;
    s32 temp_r30_4;
    s32 temp_r30_6;
    s32 temp_r30_7;
    s32 temp_r3_3;
    s32 temp_r5;
    s32 var_r0;
    u32 temp_r29;
    u32 temp_r29_2;
    u32 temp_r30;
    u32 temp_r30_3;
    u32 temp_r30_5;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_6;
    u32 temp_ret_7;
    u32 var_r3_4;
    u32 var_r4;
    u8 *temp_r3_2;
    u32 var_r4_2;

    var_r3 = &lbl_802624C0;
    if ((s32) AreWeInitialized_803864A0 == 0) {
        AreWeInitialized_803864A0 = 1;
        temp_ret = __OSGetSystemTime((u32) &lbl_802624C0, arg1);
        temp_r3 = temp_ret;
        M2C_FIELD(&__OSStartTime, u32 *, 4) = (u32) (u64) temp_ret;
        M2C_FIELD(&__OSStartTime, u32 *, 0) = temp_r3;
        OSDisableInterrupts(temp_r3);
        __OSGetExecParams((void *)((void *)((void *)((void *)((void *)(&DriveInfo_802DD500 + 0x50))))));
        PPCMtmmcr0(0U);
        PPCMtmmcr1(0U);
        PPCMtpmc1(0U);
        PPCMtpmc2(0U);
        PPCMtpmc3(0U);
        PPCDisableSpeculation(PPCMtpmc4(0U));
        PPCSetFpNonIEEEMode();
        BI2DebugFlag_80386484 = (unsigned int *) (NULL);
        BootInfo_80386480 = (void *)0x80000000U;
        __DVDLongFileNameFlag = 0;
        temp_r3_2 = (unsigned char *) (*(void **)0x800000F4);
        if (temp_r3_2 != NULL) {
            BI2DebugFlag_80386484 = (unsigned int *) (temp_r3_2 + 0xC);
            __PADSpec = M2C_FIELD(temp_r3_2, s32 *, 0x24);
            *(u32 *)0x800030E8 = (u8) *BI2DebugFlag_80386484;
            *(u32 *)0x800030E9 = (u8) __PADSpec;
        } else if ((void *) *(void **)0x80000034 != NULL) {
            BI2DebugFlagHolder_80386488 = (u32) *(void **)0x800030E8;
            BI2DebugFlag_80386484 = &BI2DebugFlagHolder_80386488;
            __PADSpec = (s32) *(void **)0x800030E9;
        }
        __DVDLongFileNameFlag = 1;
        var_r3_2 = M2C_FIELD(BootInfo_80386480, M2C_UNK **, 0x30);
        if (var_r3_2 == NULL) {
            var_r3_2 = &__ArenaLo;
        }
        OSSetArenaLo((u32) var_r3_2);
        if (((M2C_UNK *) M2C_FIELD(BootInfo_80386480, M2C_UNK **, 0x30) == NULL) && ((u32 *) BI2DebugFlag_80386484 != NULL) && ((u32) *BI2DebugFlag_80386484 < 2U)) {
            OSSetArenaLo((s32) (&_stack_addr + 0x1F) & 0xFFFFFFE0);
        }
        var_r3_3 = M2C_FIELD(BootInfo_80386480, M2C_UNK **, 0x34);
        if (var_r3_3 == NULL) {
            var_r3_3 = &__ArenaHi;
        }
        OSSetArenaHi((M2C_UNK *)(var_r3_3));
        OSExceptionInit_8012DBB8();
        __OSInitSystemCall();
        OSInitAlarm();
        __OSModuleInit();
        __OSInterruptInit();
        __OSSetInterruptHandler(0x16, &__OSResetSWInterruptHandler);
        __OSContextInit();
        __OSCacheInit();
        EXIInit();
        SIInit();
        __OSInitSram();
        temp_ret_2 = PPCMthid2(PPCMfhid2(__OSInitAudioSystem(__OSThreadInit())) & 0xBFFFFFFF);
        var_f1 = M2C_BITWISE(f32, temp_ret_2);
        if ((s32) __OSInIPL == 0) {
            var_f1 = M2C_BITWISE(f32, __OSInitMemoryProtection(temp_ret_2));
        }
        temp_f1 = M2C_BITWISE(f32, OSReport(M2C_BITWISE(f32, OSReport(M2C_BITWISE(f32, OSReport(var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        if (((void *) BootInfo_80386480 == NULL) || (var_r4 = M2C_FIELD(BootInfo_80386480, u32 *, 0x2C), ((var_r4 == 0) != 0))) {
            var_r4 = 0x10000002;
        }
        temp_r3_3 = var_r4 & 0xF0000000;
        switch (temp_r3_3) {                        /* switch 1; irregular */
        case 0x0:                                   /* switch 1 */
            var_f1_2 = M2C_BITWISE(f32, OSReport(temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            break;
        case 0x10000000:                            /* switch 1 */
        case 0x20000000:                            /* switch 1 */
            temp_r5 = var_r4 & 0x0FFFFFFF;
            switch (temp_r5) {                      /* switch 2; irregular */
            case 0x10000000:                        /* switch 2 */
                var_f1_2 = M2C_BITWISE(f32, OSReport(temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                break;
            case 0x10000001:                        /* switch 2 */
                var_f1_2 = M2C_BITWISE(f32, OSReport(temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                break;
            case 0x10000002:                        /* switch 2 */
                var_f1_2 = M2C_BITWISE(f32, OSReport(temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                break;
            case 0x10000003:                        /* switch 2 */
                var_f1_2 = M2C_BITWISE(f32, OSReport(temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                break;
            default:                                /* switch 2 */
                var_f1_2 = M2C_BITWISE(f32, OSReport(temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                break;
            }
            break;
        default:                                    /* switch 1 */
            var_f1_2 = M2C_BITWISE(f32, OSReport(temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            break;
        }
        OSReport(var_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_r29 = OSGetArenaHi();
        OSReport(OSGetArenaLo(), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        OSRegisterVersion(__OSVersion);
        if (((u32 *) BI2DebugFlag_80386484 != NULL) && ((u32) *BI2DebugFlag_80386484 >= 2U)) {
            EnableMetroTRKInterrupts();
        }
        if ((u32) (OSGetResetCode() & 0x80000000) != 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 == 0) {
            temp_r30 = OSGetArenaHi();
            temp_r30_2 = temp_r30 - M2C_BITWISE(s32, OSGetArenaLo());
            OSGetArenaLo();
            temp_ret_3 = memset(0U, temp_r30_2);
            *((s32 *) &var_r3_4) = temp_ret_3;
            var_r4_2 = (u32) (u64) temp_ret_3;
        } else if ((u32) M2C_FIELD(&DriveInfo_802DD500, u32 *, 0x5C) == 0U) {
            temp_r30_3 = OSGetArenaHi();
            temp_r30_4 = temp_r30_3 - M2C_BITWISE(s32, OSGetArenaLo());
            OSGetArenaLo();
            temp_ret_4 = memset(0U, temp_r30_4);
            var_r3_4 = temp_ret_4;
            var_r4_2 = (u32) (u64) temp_ret_4;
        } else {
  var_r3_4 = M2C_BITWISE(u32, temp_ret_5);
             temp_ret_5 = OSGetArenaLo();
            var_r4_2 = (u32) M2C_BITWISE(u64, temp_ret_5);
            if (var_r3_4 < (u32) M2C_FIELD(&DriveInfo_802DD500, u32 *, 0x5C)) {
                if (OSGetArenaHi() <= (u32) M2C_FIELD(&DriveInfo_802DD500, u32 *, 0x5C)) {
                    temp_r30_5 = OSGetArenaHi();
                    temp_r30_6 = temp_r30_5 - M2C_BITWISE(s32, OSGetArenaLo());
                    OSGetArenaLo();
  var_r3_4 = temp_ret_6;
                     temp_ret_6 = memset(0U, temp_r30_6);
                    var_r4_2 = (u32) (u64) temp_ret_6;
                } else {
                    temp_r30_7 = M2C_FIELD(&DriveInfo_802DD500, u32 *, 0x5C) - M2C_BITWISE(s32, OSGetArenaLo());
                    OSGetArenaLo();
                    memset(0U, temp_r30_7);
                    var_r3_4 = OSGetArenaHi();
                    var_r4_2 = (u32) (&DriveInfo_802DD500 + 0x60);
                    temp_r29_2 = M2C_FIELD(var_r4_2, M2C_UNK *, 0);
                    if ((var_r3_4 > temp_r29_2) != 0) {
                        temp_ret_7 = memset(temp_r29_2, 0, OSGetArenaHi() - temp_r29_2);
                        *((s32 *) &var_r3_4) = temp_ret_7;
                        var_r4_2 = (u32) (u64) temp_ret_7;
                    }
                }
            }
        }
        var_r3 = (int *) (OSEnableInterrupts(var_r3_4, var_r4_2));
        if ((s32) __OSInIPL == 0) {
            DVDInit();
            if ((s32) __OSIsGcam != 0) {
                *(s16 *)0x800030E6 = 0x9000;
                return 0x80000000U;
            }
            DCInvalidateRange((u32) &DriveInfo_802DD500, 0x20U, ((s32)0));
            var_r3 = (int *) (DVDInquiryAsync((u32) (&DriveInfo_802DD500 + 0x20)));
            /* Duplicate return node #57. Try simplifying control flow for better match */
            return (u32) var_r3;
        }
        /* Duplicate return node #57. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    return (u32) var_r3;
}
