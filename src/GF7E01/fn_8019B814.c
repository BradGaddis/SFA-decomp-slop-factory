#include "types.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u8 unk4[8];
    s8 unkC;
    s8 unkD;
    s8 unkE;
    s8 unkF;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    u16 unk1C;
    u16 unk1E;
    s32 unk20;
    u16 unk24;
    u16 unk26;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    u8 unk48[8];
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    u8 unk68[0x20];
    s32 unk88;
    s32 unk8C;
    u8 unk90[8];
    u16 unk98;
    u16 unk9A;
    u16 unk9C;
} Obj;

extern u32 fn_8019B9F4(void *p, s32 n, s32 *a, s32 *b, s32 *c, s32 *d, s32 *e);

s32 fn_8019B814(Obj *o, void *p, s32 n) {
    s32 a18;
    s32 a14;
    s32 a10;
    s32 aC;
    s32 a8;
    s16 adj;
    s32 ret;
    u32 r;

    o->unk2 = 1;
    if (n < 8) {
        adj = 0;
        ret = -1;
    } else {
        r = fn_8019B9F4(p, n, &a8, &aC, &a10, &a14, &a18);
        if (r == 0) {
            ret = -1;
        } else {
            adj = (s16) (r - (u32) p);
            if (adj <= 0) {
                ret = -1;
            } else {
                ret = 0;
                o->unk14 = a8;
                o->unkE = (u8) aC;
                o->unkD = (u8) a10;
                o->unk18 = a14;
                o->unkC = -1;
                o->unkF = (u8) (o->unkE * o->unkD / 8);
                o->unk10 = 1;
            }
        }
    }
    if (ret < 0) {
        return 0;
    }
    o->unk1C = 0;
    o->unk26 = 0;
    o->unk24 = 0;
    o->unk34 = 0;
    o->unk30 = 0;
    o->unk2C = 0;
    o->unk28 = 0;
    o->unk20 = 0;
    o->unk50 = o->unkE;
    o->unk54 = o->unkF;
    o->unk58 = o->unk10;
    o->unk5C = o->unk3C;
    o->unk60 = o->unk40;
    o->unk64 = o->unk44;
    o->unk8C = 0;
    o->unk88 = 0;
    o->unk98 = 4;
    o->unk9C = (u16) a18;
    return adj;
}
