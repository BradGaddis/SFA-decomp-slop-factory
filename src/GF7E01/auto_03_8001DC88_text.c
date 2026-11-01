typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct {
    u8 pad00[0x0C];
    s32 unk0C;
    f32 unk10;
    u16 unk14;
    u8 pad16[0x1C - 0x16];
    f32 unk1C;
} Glob;

typedef struct {
    u8 pad000[0x148];
    u16 unk148;
    u16 unk14A;
} Glob2;

extern Glob lbl_802A2D20;
extern Glob2 lbl_802A2B60;
extern u8 lbl_80385C90;
extern const f32 lbl_80385B08;
s32 fn_8001DC88(s32 v) {
    if (v > 0) {
        lbl_802A2D20.unk0C = lbl_802A2D20.unk0C + v;
    }
    if (lbl_802A2D20.unk0C > 0x270F) {
        lbl_802A2D20.unk0C = 0x270F;
    }
    return lbl_802A2D20.unk0C;
}

void fn_8001DCC8(void) {
    lbl_80385C90 = 1;
}

void fn_8001DCD4(void) {
    f32 f;

    if (!(lbl_802A2B60.unk14A & 0x0080)) {
        if (lbl_802A2B60.unk148 == 0) {
            f = lbl_802A2D20.unk10 - lbl_80385B08;
            lbl_802A2D20.unk10 = f;
            if (f < 0.0f) {
                lbl_802A2D20.unk10 = 0.0f;
                lbl_802A2D20.unk14 = 0;
            }
        }
    }
    if (lbl_802A2B60.unk148 == 0) {
        f = lbl_802A2D20.unk1C + lbl_80385B08;
        lbl_802A2D20.unk1C = f;
        if (f > 360000.0f) {
            lbl_802A2D20.unk1C = 360000.0f;
        }
    }
}
