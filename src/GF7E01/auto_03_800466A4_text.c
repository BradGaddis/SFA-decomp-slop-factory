typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct {
    s16 unk00[3];
    s16 unk06[3];
} Row;

typedef struct {
    u8 pad000[0x248];
    u8 unk248[3];
    u8 unk24B[3];
    u8 unk24E[3];
    u8 unk251[3];
    s16 unk254[3];
    s16 unk25A[3];
} Self;

extern Row lbl_802274E4[64];

void fn_800466A4(Self *self, s32 a1, s32 a2) {
    s16 mode = 0;
    s32 i;

    if (a2 == 1) {
        mode = 1;
    } else if (a1 == 1) {
        mode = 2;
    }
    for (i = 0; i < 3; i++) {
        self->unk24E[i] = 1;
        self->unk248[i] = 1;
        self->unk251[i] = 1;
        self->unk24B[i] = 1;
        self->unk254[i] = lbl_802274E4[mode].unk00[i];
        self->unk25A[i] = lbl_802274E4[mode].unk06[i];
    }
}
