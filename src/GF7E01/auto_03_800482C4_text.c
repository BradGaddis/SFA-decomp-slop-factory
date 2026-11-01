#pragma opt_common_subs off
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct {
    u8 pad000[0x142];
    u8 unk142;
} Glob;

typedef struct {
    u8 pad000[0x100];
    u8 unk100;
    u8 pad101[0x12C - 0x101];
    u8 unk12C;
    u8 pad12D[0x140 - 0x12D];
    f32 unk140;
    u8 pad144[0x1A0 - 0x144];
    f32 unk1A0;
} Self;

extern Glob lbl_802A2B60;
extern const f32 lbl_80387770;
extern const f32 lbl_80387780;
extern const f32 lbl_80387784;
extern const f32 lbl_80387788;
extern const f32 lbl_80385B08;

#define MAX(a, b) (((a) < (b)) ? (b) : (a))
#define MIN(a, b) (((a) > (b)) ? (b) : (a))

void fn_800482C4(Self *self, u32 on) {
    f32 x;
    f32 m;
    if (lbl_802A2B60.unk142 <= 4) {
        self->unk1A0 = lbl_80387770;
        return;
    }
    if (self->unk100 == 2) {
        if (on != 0) {
            self->unk1A0 = lbl_80387780 * lbl_80385B08 + self->unk1A0;
        } else {
            self->unk1A0 = self->unk1A0 - lbl_80387784 * lbl_80385B08;
        }
    } else {
        if (on != 0) {
            if (self->unk12C == 1) {
                self->unk1A0 = self->unk140;
            } else {
                self->unk1A0 = lbl_80387780 * lbl_80385B08 + self->unk1A0;
            }
        } else {
            self->unk1A0 = self->unk1A0 - lbl_80387784 * lbl_80385B08;
        }
    }
    self->unk1A0 = (((lbl_80387788) > (x = self->unk1A0)
                         ? lbl_80387788 : x) > lbl_80387770)
                       ? lbl_80387770
                       : ((lbl_80387788) > x ? lbl_80387788 : x);
}
