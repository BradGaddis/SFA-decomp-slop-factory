typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed int s32;

typedef struct {
    u8 pad000[0x202];
    s8 unk202[0x11];
    u8 pad213[0x21A - 0x213];
    u16 unk21A[0x11];
    u8 unk23C[0x11];
} Self;

s32 fn_80084D5C(Self *self, s32 idx, s32 val) {
    s32 i;

    if (idx < 0 || idx >= 0x11) {
        return -1;
    }
    self->unk21A[idx] = val;
    for (i = 0; i < 0x11; i++) {
        if (self->unk202[i] == idx) {
            break;
        }
    }
    return 0;
}

s32 fn_80084DB0(Self *self, s32 idx, s32 val) {
    if (idx < 0 || idx >= 0x11) {
        return -1;
    }
    self->unk23C[idx] = (u8)val;
    self->unk21A[idx] = (u16)val;
    return 0;
}
