#include "types.h"

extern void fn_801DA1CC(void *p, s32 *a, s32 *b);

typedef struct {
    s16 f0;
    s16 f1;
} Slot;

typedef struct {
    u8 pad0[0x54];
    u8 f54;
} Src;

typedef struct {
    u8 pad0[0xC];
    s32 f0c;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4c;
    s32 f50;
} Obj;

void fn_801D30B0(u8 *arg0, Src *arg1, s32 arg2) {
    u8 *st;
    Slot *tbl;
    Obj *obj;
    s32 spC;
    s32 sp8;
    s32 i;
    s32 n;
    s32 start;
    s32 end;
    s32 idx;
    s32 v;
    s32 ti;

    st = *(u8 **) (arg0 + 0x1FB8);
    tbl = (Slot *) (arg0 + 0x11D8);
    *(s32 *) (arg0 + 0xD44) = *(s32 *) ((u8 *) arg1 + 0x10);
    *(s32 *) (arg0 + 0xD48) = *(s32 *) ((u8 *) arg1 + 0x1C);
    *(s32 *) (arg0 + 0xD4C) = *(s32 *) ((u8 *) arg1 + 0x20);
    *(s32 *) (arg0 + 0xD50) = *(s32 *) ((u8 *) arg1 + 0x24);
    *(s32 *) (arg0 + 0xD54) = *(s32 *) ((u8 *) arg1 + 0x28);
    *(s32 *) (arg0 + 0xD58) = *(s32 *) ((u8 *) arg1 + 0x2C);
    *(s32 *) (arg0 + 0xD5C) = *(s32 *) ((u8 *) arg1 + 0x14);
    *(s16 *) (arg0 + 0xD60) = (s8) arg1->f54;
    *(s16 *) (arg0 + 0xD62) = 0;
    if (arg2 != 0) {
        for (i = 0; i < 0x40; i++) {
            tbl[i].f0 = -1;
        }
        tbl[0].f1 = -1;
    } else {
        if (*(s32 *) ((u8 *) arg1 + 0x18) == 1 || *(s32 *) ((u8 *) arg1 + 0x18) == 2) {
            obj = *(Obj **) (st + 0x164);
            start = *(s32 *) ((u8 *) arg1 + 0x14);
            end = *(s32 *) ((u8 *) (*(u8 **) (st + 0x164)) + 0x6C);
            if (start < end) {
                start += 0x400;
            }
            for (i = end + 1; i < start; i++) {
                tbl[i % 0x40].f0 = -1;
            }
        }
        idx = *(s32 *) ((u8 *) arg1 + 0x14) % 0x40;
        tbl[idx].f0 = *(s16 *) (arg0 + 0xD60);
        if (arg2 != 0) {
            tbl[idx].f1 = 0;
        } else if (*(s32 *) ((u8 *) arg1 + 0x14) == 0 && tbl[0].f1 == -1) {
            tbl[0].f1 = 0;
        } else {
            for (i = 0; i < 0x40; i++) {
                v = (idx - i + 0x3F) % 0x40;
                if (tbl[v].f0 != -1) {
                    tbl[idx].f1 = tbl[v].f0 + tbl[v].f1;
                    break;
                }
            }
        }
        *(s16 *) (arg0 + 0xD62) = tbl[idx].f1;
        if (*(s32 *) ((u8 *) arg1 + 0x18) == 3 && tbl[idx].f0 != 0) {
            obj = *(Obj **) (st + 0x164);
            v = tbl[idx].f0 + tbl[idx].f1;
            ti = (*(s32 *) ((u8 *) (*(u8 **) (st + 0x164)) + 0x6C)) % 0x40;
            tbl[ti].f1 = v;
            *(s16 *) ((u8 *) obj + 0x2E) = tbl[ti].f1;
            obj = *(Obj **) (st + 0x164);
            fn_801DA1CC(&obj->f10, &sp8, &spC);
            obj->f30 = sp8 - *(s32 *) (arg0 + 0xD88);
            obj->f34 = spC;
            obj->f0c = 1;
            if (*(s32 *) (arg0 + 0xDB4) <= obj->f30) {
                *(s32 *) (arg0 + 0xD90) = obj->f0c;
                *(s32 *) (arg0 + 0xD94) = obj->f10;
                *(s32 *) (arg0 + 0xD98) = obj->f14;
                *(s32 *) (arg0 + 0xD9C) = obj->f18;
                *(s32 *) (arg0 + 0xDA0) = obj->f1c;
                *(s32 *) (arg0 + 0xDA4) = obj->f20;
                *(s32 *) (arg0 + 0xDA8) = obj->f24;
                *(s32 *) (arg0 + 0xDAC) = obj->f28;
                *(s32 *) (arg0 + 0xDB0) = obj->f2c;
                *(s32 *) (arg0 + 0xDB4) = obj->f30;
                *(s32 *) (arg0 + 0xDB8) = obj->f34;
            }
            obj = *(Obj **) (st + 0x164);
            obj->f3c = obj->f34;
            obj->f38 = *(s32 *) (arg0 + 0xE8C) + (obj->f30 - *(s32 *) (arg0 + 0xE64));
            obj->f4c = obj->f30;
            obj->f50 = obj->f30 + *(s32 *) (arg0 + 0xE8C);
            if (*(s32 *) (arg0 + 0xFAC) < obj->f38) {
                *(s32 *) (arg0 + 0xFAC) = obj->f38;
                *(s32 *) (arg0 + 0xFB0) = obj->f3c;
            }
        }
    }
}
