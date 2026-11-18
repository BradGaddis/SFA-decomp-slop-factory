#include "types.h"

extern u8 lbl_8029B8D0[];
extern char lbl_80209960[];
extern char lbl_80209974[];
extern void *lbl_80385C08;
extern s32 lbl_80385C10;
extern s32 lbl_80385C14;
extern s32 lbl_80385C18;
extern s32 lbl_80385C20;
extern s32 lbl_80385C24;
extern s32 lbl_80385C28;
extern s32 lbl_80385A54;

void fn_8001A598(u32, void *);
void fn_8001747C(char *, u32, s32, ...);
s32 fn_8018D050(void *, s32 *, u16 *);

typedef struct {
    u8 pad_00[0x14];
    s32 len;
    u8 pad_18[0x20];
    s16 kind;
} Blk;

u32 fn_800189E8(u32 arg0) {
    u8 *g = lbl_8029B8D0;
    Blk blk;
    u16 idx;
    s32 ret;
    s32 *slot;
    u8 *rec;
    s16 *tab;
    s16 *tab2;
    u8 **tab3;

    keep the source, add -opt nocse so lbl_80385C18 is reloaded per chain {
        return -1;
    }
    ret = 0;
    slot = (s32 *) (g + 0x4CC);
    fn_8001A598(arg0, &blk);
    fn_8001747C(lbl_80209960, arg0, blk.len);
    if (blk.kind == 3) {
        rec = (u8 *) lbl_80385C08 + lbl_80385C10;
        if (fn_8018D050(rec, &lbl_80385C20, &idx) != 0) {
            ret = -1;
            lbl_80385C28 = 0x80;
        } else {
            lbl_80385C24 = M2C_FIELD(rec, s32 *, 0xC);
            fn_8001747C(lbl_80209974, (s32) idx, *slot, M2C_FIELD(rec, s32 *, 0xC),
                        lbl_80385C20, lbl_80385A54);
            tab = (s16 *) (g + 0x260);
            tab2 = (s16 *) (g + 0x2FC);
            tab3 = (u8 **) (g + 0x398);
            tab[lbl_80385C14*3] = (s16) *slot;
            tab2[idx] = (s16) *slot;
            tab3[slot[0]] = rec;
            lbl_80385C10 = lbl_80385C10 + blk.len;
            lbl_80385C14 = lbl_80385C14 + 1;
        }
    } else {
        ret = -1;
        lbl_80385C28 = 0x80;
    }
    return ret;
}
