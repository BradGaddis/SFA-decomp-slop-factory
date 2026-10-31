#include "types.h"

extern void MWTRACE(u32, ...);
typedef struct { u32 f0; s32 f4; u32 f8; u8 pad[0xC9C]; u32 fCA0; u32 fCA4; u32 fCA8; u32 fCAC; } B;
typedef struct { u8 pad[0x1F8]; u32 f1F8; } CPU;
typedef struct { u8 pad[0x98]; u32 f98; } ST;
__declspec(section ".data") extern B lbl_8029841C;
__declspec(section ".data") extern u32 lbl_8021C588;
__declspec(section ".data") extern CPU gTRKCPUState;
__declspec(section ".data") extern ST gTRKState;
s32 TRKTargetSingleStep(u32 a, s32 b) {
    if (b != 0) return 0x703;
    lbl_8029841C.f8 = a;
    lbl_8029841C.f4 = 0;
    lbl_8029841C.f0 = 1;
    MWTRACE(1, &lbl_8021C588);
    gTRKCPUState.f1F8 |= 0x400;
    if (lbl_8029841C.f4 == 0 || lbl_8029841C.f4 == 0x10) {
        lbl_8029841C.f8 = lbl_8029841C.f8 - 1;
    }
    gTRKState.f98 = 0;
    return 0;
}
