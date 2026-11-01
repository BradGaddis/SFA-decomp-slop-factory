#include "types.h"

typedef struct {
    s8 type;
    u8 pad[0xb];
} Ent;

typedef struct {
    s32 unk0;
    void *unk4;
    u32 unk8;
    u32 unkC;
    s32 unk10;
} Req;

extern u8 lbl_8024923C[];
extern u8 lbl_802D1D60[];
extern u8 lbl_802D1E88[];

extern s32 lbl_80386054;
extern s32 lbl_8038605C;
extern s32 lbl_80386064;
extern s8 lbl_80386148;

extern s32 fn_80017B74(void);
extern void *fn_80017B64(void);
extern s32 fn_800C54D8(void);
extern s32 fn_800C53EC(void *buf, void *fn);
extern void fn_800A96F4(void);

s32 fn_800A94D4(s32 type) {
    Ent *tbl;
    Req *req;
    s32 max;
    u32 i;
    s32 size;

    if (lbl_8038605C >= 0x10) {
        return -1;
    }

    tbl = (Ent *)lbl_8024923C;
    for (i = 0; i < 0x24; i++) {
        if (type == tbl[i].type) {
            break;
        }
    }

    if (i >= 0x24) {
        lbl_80386064 = 1;
        return -1;
    }

    if (lbl_8038605C >= 0x25) {
        lbl_80386064 |= 4;
        return -1;
    }

    if (*(void **)(lbl_802D1D60 + i * 8) != NULL) {
        lbl_80386064 |= 8;
        return -1;
    }

    req = (Req *)(lbl_802D1E88 + lbl_8038605C * 0x14);
    max = fn_80017B74();
    if (lbl_80386148 != 0) {
        size = (fn_800C54D8() + 0x1f) & ~0x1f;
    }

    if (size <= 0 || size >= max) {
        lbl_80386064 = 0x40;
        return -1;
    }

    req->unk4 = fn_80017B64();
    req->unk0 = i;
    req->unkC = size;
    req->unk8 = lbl_80386054;
    lbl_80386054 = lbl_80386054 + size;
    lbl_8038605C = lbl_8038605C + 1;

    if (lbl_80386148 != 0) {
        req->unk10 = fn_800C53EC(req->unk4, fn_800A96F4);
    }

    return 0;
}
