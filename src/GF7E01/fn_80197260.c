#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_803358E8;
__declspec(section ".data") extern M2C_UNK lbl_80336BC0;
__declspec(section ".data") extern M2C_UNK lbl_80336E20;
extern u32 lbl_80386B94;
extern u32 lbl_80386B98;
extern u32 lbl_80386B9C;
extern u32 lbl_80386BA0;
extern u32 lbl_80386BA4;

extern s32 fn_8014FA7C(s32, s32);
extern s32 CARDGetStatus(u32, u32, void *);
extern u32 fn_8015FFD4(s32);
extern u32 fn_80154658(u32, u32, u32, s32, u32);
extern u32 fn_80196E04(s32);
extern void fn_80160030(s32);
extern u32 fn_80196D8C();

u32 fn_80197260(s32 arg0, u32 arg1, u32 arg2, s32 arg3) {
    u8 stat[0x78];
    u8 *ent;
    u8 *p;
    s32 off;
    s32 len;
    u32 mem;
    u32 rc;
    s32 idx;

    if (arg2 == 0) {
        return 0;
    }
    if (arg3 < 0) {
        return 0xFEFFFFFE;
    }
    if (arg0 < 0 || arg0 >= 0x10) {
        return 0xFEFFFFFC;
    }
    idx = arg0 * 0x14;
    ent = (u8 *)&lbl_80336BC0 + idx;
    p = (u8 *)&lbl_80336E20 + *(u32 *)ent * 0xA040;
    *(u32 *)(p + 0x10) = fn_8014FA7C(*(s32 *)p, 0xA040);
    if (*(volatile s32 *)(p + 0x10) != 0) {
        p = (u8 *)&lbl_80336E20 + *(u32 *)ent * 0xA040;
        *(u32 *)(p + 0x10) = fn_8014FA7C(*(volatile s32 *)p, *(u32 *)ent * 0xA040);
        return *(volatile u32 *)(p + 0x10);
    }
    rc = CARDGetStatus(*(u32 *)ent, *(u32 *)((u8 *)&lbl_80336BC0 + idx + 4), stat);
    if ((s32)rc < 0) {
        *(s32 *)((u8 *)&lbl_803358E8 + arg0 * 0x5C + 0x54) = 0;
        return fn_80196E04((s32)rc);
    }
    if ((u32)(*(u32 *)(stat + 0x38) + 0x10000) == 0xFFFF || (u32)(*(u32 *)(stat + 0x44) + 0x10000) == 0xFFFF) {
        return 0xFDFFFFF7;
    }
    off = (arg3 / 512) << 9;
    len = ((s32)(arg3 + (arg2 + 0x1FF)) / 512 << 9) - off;
    if (len & 0x1FF) {
        return 0xFDFFFFF6;
    }
    mem = fn_8015FFD4(len);
    lbl_80386B94 = arg0;
    lbl_80386B98 = mem;
    lbl_80386B9C = arg2;
    lbl_80386BA0 = arg1;
    lbl_80386BA4 = arg3;
    rc = fn_80154658((u32)ent, mem, (u32)len, off, (u32)&fn_80196D8C);
    if (rc != 0) {
        if (mem != 0) {
            fn_80160030((s32)mem);
            lbl_80386B98 = 0;
        }
        return fn_80196E04((s32)rc);
    }
    return arg0;
}
