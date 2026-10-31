typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct {
    u8 pad000[0x34];
    s32 unk34;
    u8 pad038[0x70 - 0x38];
    f32 unk70;
    f32 unk74;
    f32 unk78;
    f32 unk7C;
    u8 pad080[0x90 - 0x80];
    u32 unk90;
    f32 unk94;
    f32 unk98;
    f32 unk9C;
    f32 unkA0;
    f32 unkA4;
    f32 unkA8;
    f32 unkAC;
    f32 unkB0;
    f32 unkB4;
    f32 unkB8;
    f32 unkBC;
    s32 unkC0;
} Self;

typedef struct {
    u8 pad000[0x148];
    u16 unk148;
} Ctrl;

extern Ctrl lbl_802A2B60;
extern f32 lbl_80385B08;
extern const f32 lbl_80387528;

void fn_8003DDEC(Self *self) {
    f32 t;

    if (lbl_802A2B60.unk148 & self->unk90) {
        return;
    }
    if (self->unk34 != 0) {
        return;
    }

    t = self->unk98 / self->unk94;
    if (t >= lbl_80387528) {
        self->unkC0 = 1;
        t = lbl_80387528;
        self->unk34++;
    }

    self->unk70 = self->unkA0 + t * (self->unkB0 - self->unkA0);
    self->unk74 = self->unkA4 + t * (self->unkB4 - self->unkA4);
    self->unk78 = self->unkA8 + t * (self->unkB8 - self->unkA8);
    self->unk7C = self->unkAC + t * (self->unkBC - self->unkAC);
    self->unk98 = self->unk98 + lbl_80385B08;
}
