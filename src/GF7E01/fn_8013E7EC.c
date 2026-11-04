#include "types.h"

typedef struct DVDCommandBlock_8013E7EC {
    u8 pad0[0x8];
    u32 state;      /* 0x08 */
    u32 xC;         /* 0x0C */
    u32 x10;        /* 0x10 */
    u32 x14;        /* 0x14 */
    u32 addr;       /* 0x18 */
    u8 pad1[0xC];
    u32 x28;        /* 0x28 */
} DVDCommandBlock_8013E7EC;

extern s32 autoInvalidation_803857F4;
extern u32 executing_803865F8;
extern s32 PauseFlag_80386604;

void DCInvalidateRange(void *addr, u32 len);
u32 OSDisableInterrupts(void);
void OSRestoreInterrupts(u32 level);
u32 __DVDPushWaitingQueue(u32 arg0, void *blk);
void stateReady_8013DA90(void);

u32 fn_8013E7EC(DVDCommandBlock_8013E7EC *blk, u32 arg1, u32 arg2, u32 arg3) {
    u32 ret;
    u32 level;
    u32 state;
    u32 pad0;
    u32 pad1;

    pad0 = 0;
    pad1 = 0;
    blk->state = 2;
    blk->x10 = arg1;
    blk->x28 = arg2;
    if (autoInvalidation_803857F4 != 0) {
        state = blk->state;
        if (state == 1 || (u32) (state - 4) <= 1U || state == 0xE) {
            DCInvalidateRange((void *) blk->addr, blk->x14);
        }
    }
    level = OSDisableInterrupts();
    blk->xC = 2;
    ret = __DVDPushWaitingQueue(arg3, blk);
    if (executing_803865F8 == 0U && PauseFlag_80386604 == 0) {
        stateReady_8013DA90();
    }
    OSRestoreInterrupts(level);
    return ret;
}
