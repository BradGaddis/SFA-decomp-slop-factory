#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

typedef struct __GXTlutObjInt_struct {
    u32 tlut;
    u32 loadTlut0;
    u16 numEntries;
} __GXTlutObjInt;

void GXInitTlutRegion(GXTlutRegion* region, u32 tmem_addr, GXTlutSize tlut_size);
typedef struct __GXTlutRegionInt_struct {
    u32 loadTlut1;
    __GXTlutObjInt tlutObj;
} __GXTlutRegionInt;

void GXInitTlutRegion(GXTlutRegion* region, u32 tmem_addr, GXTlutSize tlut_size) {
    __GXTlutRegionInt* t = (__GXTlutRegionInt *)region;

    ASSERTMSGLINE(1652, region, "TLutRegion Object Pointer is null");
    CHECK_GXBEGIN(1654, "GXInitTlutRegion");
    ASSERTMSGLINEV(1655, (tmem_addr & 0x1FF) == 0, "%s: tmem pointer is not aligned to 512B", "GXInitTlutRegion");
    ASSERTMSGLINEV(1656, tlut_size <= 0x400, "%s: tlut size exceeds 16K", "GXInitTlutRegion");
    t->loadTlut1 = 0;
    tmem_addr -= 0x80000;
    SET_REG_FIELD(1660, t->loadTlut1, 10, 0, tmem_addr >> 9);
    SET_REG_FIELD(1661, t->loadTlut1, 11, 10, tlut_size);
    SET_REG_FIELD(1662, t->loadTlut1, 8, 24, 0x65);
}
