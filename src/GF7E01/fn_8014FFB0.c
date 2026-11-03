#include <stdlib.h>
#include <dolphin.h>
#include <dolphin/card.h>
#include "__card.h"

int CARDRand(void);
void CARDSrand(unsigned int seed);
extern u32 next;

static inline void CARDSrand(unsigned int seed);
static inline int CARDRand(void);

static inline void CARDSrand(unsigned int seed) {
    next = seed;
}

static inline int CARDRand(void) {
    next = (next * 0x41C64E6D) + 0x3039;
    return (next / 0x10000) & 0x7FFF;
}

s32 fn_8014FFB0(void) {
    u32 tick;
    u32 wk;
    s32 tmp;
    u32 max;

    wk = 1;
    max = 0;
    tick = OSGetTick();
    CARDSrand(tick);

    tmp = CARDRand();
    tmp &= 0x0000001f;
    tmp += 1;
    while ((tmp < 4) && (max < 10)) {
        tick = OSGetTick();
        tmp = (s32)(tick << wk);
        wk++;
        if (wk > 16)
            wk = 1;
        CARDSrand((u32)tmp);
        tmp = CARDRand();
        tmp &= 0x0000001f;
        tmp += 1;
        max++;
    }

    if (tmp < 4)
        tmp = 4;

    return tmp;
}
