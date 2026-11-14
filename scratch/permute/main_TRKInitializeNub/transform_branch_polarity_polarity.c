#include "types.h"
extern u8 __154_8021C044_[];
extern u32 gTRKBigEndian;
extern u8 *gTRKInputPendingPtr;
extern void MWTRACE(u32, ...);
extern void usr_put_initialize(void);
extern s32 TRKInitializeEventQueue(void);
extern s32 TRKInitializeMessageBuffers(void);
extern s32 TRKInitializeDispatcher(void);
extern void InitializeProgramEndTrap(void);
extern s32 TRKInitializeSerialHandler(void);
extern s32 TRKInitializeTarget(void);
extern s32 TRKInitializeIntDrivenUART(u32, u32, u32, u8 **);
extern void TRKTargetSetInputPendingPtr(u8 *);

s32 TRKInitializeNub(void) {
    u8 __attribute__((aligned(16))) endian[4];
    u32 u;
    s32 rval;
    s32 tmp;

    endian[0] = 0x12;
    endian[1] = 0x34;
    endian[2] = 0x56;
    endian[3] = 0x78;
    u = *(u32 *) endian;
    rval = 0;
    gTRKBigEndian = rval + 1;
    if (!(u == 0x12345678)) {
        return rval;
    }
        gTRKBigEndian = rval + 1;
        } else if (u == 0x78563412) {
        gTRKBigEndian = rval;
        } else {
        rval = gTRKBigEndian;
        }
        MWTRACE(1, __154_8021C044_);
        if (rval == 0) {
        usr_put_initialize();
        }
        if (rval == 0) {
        rval = TRKInitializeEventQueue();
        }
        if (rval == 0) {
        rval = TRKInitializeMessageBuffers();
        }
        if (rval == 0) {
        rval = TRKInitializeDispatcher();
        }
        InitializeProgramEndTrap();
        if (rval == 0) {
        rval = TRKInitializeSerialHandler();
        }
        if (rval == 0) {
        rval = TRKInitializeTarget();
        }
        if (rval == 0) {
        tmp = TRKInitializeIntDrivenUART(0xE100, 1, 0, &gTRKInputPendingPtr);
        TRKTargetSetInputPendingPtr(gTRKInputPendingPtr);
        if (tmp != 0) {
        rval = tmp;
        }
}
