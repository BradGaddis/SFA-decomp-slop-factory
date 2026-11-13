#include "types.h"

#define MAX2(a, b) ((a) > (b) ? (a) : (b))
#define MIN2(a, b) ((a) > (b) ? (b) : (a))

typedef struct {
    f32 unk00[12];
    f32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
} Tbl;

typedef struct {
    u8 pad[0x2D8];
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Obj;

extern Tbl lbl_80227AC8[];
extern s32 lbl_80385D60;
extern f32 lbl_80385B00;

f32 fn_80054C98(Obj * __restrict self, f32 ay, f32 ax) {
    Obj *self_ = self;
    f32 v;
    f32 d;
    f32 lo;

    v = ax * lbl_80227AC8[lbl_80385D60].unk30 / 360.0f;
    if (ax < 0.0f) {
        ax = -ax;
    }
    if (ax >= 0.05f) {
        d = (v - self_->x) * lbl_80227AC8[lbl_80385D60].unk3C / 100.0f;
        lo = lbl_80227AC8[lbl_80385D60].unk34 / 360.0f;
        lo = (MAX2(-lo, d) > lo) ? lo : MAX2(-lo, d);
    } else {
        lo = (v - self_->x) * lbl_80227AC8[lbl_80385D60].unk40 / 100.0f;
    }
    self_->x = lbl_80385B00 * lo + self_->x;

    v = ay * lbl_80227AC8[lbl_80385D60].unk44 / 360.0f;
    if (ay < 0.0f) {
        ay = -ay;
    }
    if (ay >= 0.05f) {
        d = (v - self_->y) * lbl_80227AC8[lbl_80385D60].unk50 / 100.0f;
        if (self_->w > 0.0f &&
            ((d > 0.0f && self_->z > 0.0f) ||
             (d < 0.0f && self_->z < 0.0f))) {
            lo = (self_->w * (lbl_80227AC8[lbl_80385D60].unk4C - lbl_80227AC8[lbl_80385D60].unk48) +
                  lbl_80227AC8[lbl_80385D60].unk48) /
                 360.0f;
        } else {
            lo = lbl_80227AC8[lbl_80385D60].unk48 / 360.0f;
        }
        lo = (MAX2(-lo, d) > lo) ? lo : MAX2(-lo, d);
    } else {
        lo = (v - self_->y) * lbl_80227AC8[lbl_80385D60].unk54 / 100.0f;
    }
    self_->y = lbl_80385B00 * lo + self_->y;
    return 0.2f * self_->y;
}
