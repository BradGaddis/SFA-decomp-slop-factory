typedef unsigned int u32;
typedef signed int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef float f32;

typedef struct {
    u8 pad0[0x15];
    u8 b15;
    u8 pad1[0x17 - 0x16];
    u8 b17;
    u8 pad2[0x24 - 0x18];
    s16 h24;
    u8 pad3[0x48 - 0x26];
} Rec;

typedef struct {
    Rec rec[4];
    u8 pad4[0x152 - 0x120];
    u8 mask;
    u8 pad5[0x164 - 0x153];
    f32 f164;
} Tbl;

typedef struct {
    u8 pad0[0x1];
    u8 flags;
    u8 pad1[0x05 - 0x02];
    u8 mode;
    u8 cnt;
} S;

extern Tbl lbl_802A2B60;
/* unknown-size array: a plain extern of a 2-byte struct makes MWCC emit SDA21, and retail
   uses HA/LO (dtk cannot even write the embedded SDA21 form into a REL) */
extern S lbl_802A2E54[];
extern const f32 lbl_4_rodata_134[];

s32 fn_4_316C(u32 idx) {
    S *s = &lbl_802A2E54[0];
    Rec *p;
    s32 i, sel, best;
    u8 f;

    if (s->cnt == 0) {
        return 0;
    }
    if (s->mode == 7) {
        return 0;
    }
    f = s->flags;
    if (f & 1) {
        best = 99999;
        sel = 4;
        p = lbl_802A2B60.rec;
        for (i = 0; i < 4; i++, p++) {
            if (lbl_802A2B60.mask & (1 << i)) {
                if ((s8)p->b17 != 0) {
                    sel = i;
                }
                if (best > (s16)p->h24) {
                    best = (s16)p->h24;
                }
            }
        }
        if (sel >= 4) {
            return 0;
        }
        if (best != (s16)lbl_802A2B60.rec[(u8)idx].h24) {
            return 0;
        }
        if ((s16)lbl_802A2B60.rec[sel].h24 - best < 2) {
            return 0;
        }
        s->cnt--;
        return 1;
    } else if (f & 4) {
        if ((s8)lbl_802A2B60.rec[(u8)idx].b15 <= 0) {
            s->cnt--;
            return 1;
        }
    } else if (f & 2) {
        if (lbl_802A2B60.f164 >= lbl_4_rodata_134[0]) {
            return 0;
        }
        best = 99999;
        p = lbl_802A2B60.rec;
        for (i = 0; i < 4; i++, p++) {
            if (lbl_802A2B60.mask & (1 << i)) {
                if (best > (s16)p->h24) {
                    best = (s16)p->h24;
                }
            }
        }
        if (best == (s16)lbl_802A2B60.rec[(u8)idx].h24) {
            s->cnt--;
            return 1;
        }
    }
    return 0;
}
