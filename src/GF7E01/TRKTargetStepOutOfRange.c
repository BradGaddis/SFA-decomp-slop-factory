#include "types.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u32 unkC;
    u32 unk10;
} S8029841C;

__declspec(section ".data") extern S8029841C lbl_8029841C;
__declspec(section ".data") extern u8 gTRKCPUState[];
__declspec(section ".data") extern u8 gTRKState[];
__declspec(section ".data") extern char lbl_8021C588[];

extern void MWTRACE(u32, char *, ...);

u32 TRKTargetStepOutOfRange(u32 arg0, u32 arg1, s32 arg2) {
    if (arg2 != 0) {
        return 0x703;
    }
    lbl_8029841C.unkC = arg0;
    lbl_8029841C.unk10 = arg1;
    lbl_8029841C.unk4 = 1;
    lbl_8029841C.unk0 = 1;
    MWTRACE(1, lbl_8021C588);
    M2C_FIELD(gTRKCPUState, u32 *, 0x1F8) |= 0x400;
    if ((lbl_8029841C.unk4 == 0) || (lbl_8029841C.unk4 == 0x10)) {
        lbl_8029841C.unk8 = lbl_8029841C.unk8 - 1;
    }
    M2C_FIELD(gTRKState, u32 *, 0x98) = 0;
    return 0;
}
