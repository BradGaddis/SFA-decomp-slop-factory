#include "types.h"

typedef struct {
    u32 f0;
    u8 f4;
    u8 pad[3];
    u32 f8;
    u32 fC;
    u32 f10;
    u8 rest[0x2C];
} Pkt;

__declspec(section ".data") extern M2C_UNK gTRKCPUState;

u32 memset(void *, u32, u32);
void TRKTargetReadInstruction(u32 *, u32);
void fn_801E95B0(u32, void *, u32);

void fn_801EC140(u32 arg0) {
    u32 result;
    Pkt pkt;

    memset(&pkt, 0, 0x40);
    pkt.f0 = 0x40;
    pkt.f4 = 0x90;
    pkt.f8 = M2C_FIELD(&gTRKCPUState, u32 *, 0x80);
    TRKTargetReadInstruction(&result, M2C_FIELD(&gTRKCPUState, u32 *, 0x80));
    pkt.fC = result;
    pkt.f10 = (u16) M2C_FIELD(&gTRKCPUState, u32 *, 0x2F8);
    fn_801E95B0(arg0, &pkt, 0x40);
}
