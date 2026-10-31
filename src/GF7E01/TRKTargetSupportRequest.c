#include "types.h"

typedef struct {
    s32 GPR[32];
    s32 PC;
} ProcessorState;

extern ProcessorState gTRKCPUState;

extern void TRKConstructEvent(void *, u32);
extern void fn_801E8E7C(void *);
extern s32 fn_801EB1A4(s32, u8, s32, s32 *);
extern s32 fn_801EB0BC(s32, s32 *);
extern s32 fn_801EAFAC(s32, s32 *, u8, s32 *);
extern s32 fn_801EB4A0(s32, s32, s32, s32 *, s32, s32);
extern void TRK_flush_cache(s32, s32);

s32 TRKTargetSupportRequest(void) {
    u8 instr[16];
    s32 error;
    s32 value;
    s32 result;
    s32 *ptr;
    s32 cmd = gTRKCPUState.GPR[3];

    if ((cmd != 0xd1) && (cmd != 0xd0) && (cmd != 0xd2) && (cmd != 0xd3) && (cmd != 0xd4)) {
        TRKConstructEvent(&instr, 4);
        fn_801E8E7C(&instr);
        return 0;
    }
    if (cmd == 0xd2) {
        result = fn_801EB1A4(gTRKCPUState.GPR[4], (u8)gTRKCPUState.GPR[5],
                            gTRKCPUState.GPR[6], &error);
        if ((error == 0) && (result != 0)) {
            error = 1;
        }
        gTRKCPUState.GPR[3] = error;
    } else if (cmd == 0xd3) {
        result = fn_801EB0BC(gTRKCPUState.GPR[4], &error);
        if ((error == 0) && (result != 0)) {
            error = 1;
        }
        gTRKCPUState.GPR[3] = error;
    } else if (cmd == 0xd4) {
        value = *(s32 *)gTRKCPUState.GPR[5];
        result = fn_801EAFAC(gTRKCPUState.GPR[4], &value, (u8)gTRKCPUState.GPR[6], &error);
        if ((error == 0) && (result != 0)) {
            error = 1;
        }
        gTRKCPUState.GPR[3] = error;
        *(s32 *)gTRKCPUState.GPR[5] = value;
    } else {
        ptr = (s32 *)gTRKCPUState.GPR[5];

        result = fn_801EB4A0(gTRKCPUState.GPR[4], gTRKCPUState.GPR[6], (s32)ptr,
                            &error, 1, cmd == 0xd1);
        if ((error == 0) && (result != 0)) {
            error = 1;
        }
        gTRKCPUState.GPR[3] = error;
        if (cmd == 0xd1) {
            TRK_flush_cache(gTRKCPUState.GPR[6], *ptr);
        }
    }
    gTRKCPUState.PC += 4;
    return result;
}
