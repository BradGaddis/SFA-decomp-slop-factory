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

typedef struct {
    u32 f0;
    u32 pad;
    u16 f8;
} Trk;

extern Trk gTRKExceptionStatus_8029840C;
u32 memset(void *, u32, u32);
void TRKTargetReadInstruction(u32 *);
void fn_801E95B0(u32, void *, u32);

void fn_801EC0BC(u32 arg0) {
    u32 result;
    Pkt pkt;

    memset(&pkt, 0, 0x40);
    pkt.f0 = 0x40;
    pkt.f8 = gTRKExceptionStatus_8029840C.f0;
    pkt.f4 = 0x91;
    TRKTargetReadInstruction(&result);
    pkt.fC = result;
    pkt.f10 = gTRKExceptionStatus_8029840C.f8;
    fn_801E95B0(arg0, &pkt, 0x40);
}
