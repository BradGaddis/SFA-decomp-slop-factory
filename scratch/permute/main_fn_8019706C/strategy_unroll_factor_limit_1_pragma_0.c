#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct {
    s32 idx;
    s32 unk4;
    u8 pad[0x0C];
} Blk;

typedef struct {
    u32 unk0;
    u8 pad[0x0C];
    s32 unk10;
} Slot;

typedef struct {
    u8 pad[0x54];
    u32 f54;
    u8 pad2[0x04];
} Ent;

typedef struct CARDStat {
    char fileName[32];
    u32 length;
    u32 time;
    u8 gameName[4];
    u8 company[2];
    u8 bannerFormat;
    u8 unk2F;
    u32 iconAddr;
    u16 iconFormat;
    u16 iconSpeed;
    u32 commentAddr;
    u32 offsetBanner;
    u32 offsetBannerTlut;
    u32 offsetIcon[8];
    u32 offsetIconTlut;
    u32 offsetData;
} CARDStat;

extern Blk lbl_80336BC0[];
extern Slot lbl_80336E20[];
extern Ent lbl_803358E8[];

extern u32 fn_8014FA7C(u32 x);
extern s32 CARDGetStatus(s32 chan, s32 fileNo, CARDStat *stat);
extern s32 fn_80196E04(s32 ret);
extern u32 fn_8015FFD4(s32 len);
extern s32 fn_8015479C(Blk *blk, u32 ptr, s32 len, s32 start);
extern void fn_80160030(u32 ptr);
extern void DCInvalidateRange(void *ptr, s32 len);
extern void fn_80160084(void *dst, u32 src, s32 len);

s32 fn_8019706C(u32 a, void * __restrict dst, s32 c, s32 d) {
    void *self = dst;
    CARDStat stat;
    Blk *blk;
    Slot *slot;
    s32 ret;
    s32 start;
    s32 len;
    u32 ptr;
    s32 r;

    if (c == 0) {
        return 0;
    }
    if (d < 0) {
        return 0xFEFFFFFE;
    }
    if ((s32) a < 0 || (s32) a >= 0x10) {
        return 0xFEFFFFFC;
    }
    blk = (Blk *) ((u8 *) lbl_80336BC0 + a * 0x14);
    slot = (Slot *) ((u8 *) lbl_80336E20 + blk->idx * 0xA040);
    slot->unk10 = fn_8014FA7C(slot->unk0);
    if (slot->unk10 != 0) {
        slot = (Slot *) ((u8 *) lbl_80336E20 + blk->idx * 0xA040);
        slot->unk10 = fn_8014FA7C(slot->unk0);
        return slot->unk10;
    }
    ret = CARDGetStatus(blk->idx, lbl_80336BC0[a].unk4, &stat);
    if (ret < 0) {
        lbl_803358E8[a].f54 = 0;
        return fn_80196E04(ret);
    }
    if (stat.commentAddr == (u32) -1 || stat.offsetIcon[0] == (u32) -1) {
        return 0xFDFFFFF7;
    }
    start = (d / 512) << 9;
    len = (((d + (c + 511)) / 512) << 9) - start;
    if (len & 0x1FF) {
        return 0xFDFFFFF6;
    }
    ptr = fn_8015FFD4(len);
    r = fn_8015479C(blk, ptr, len, start);
    if (r != 0) {
        fn_80160030(ptr);
        return fn_80196E04(r);
    }
    DCInvalidateRange((void *) ptr, c);
    fn_80160084(self, ptr + d, c);
    fn_80160030(ptr);
    return c;
}
