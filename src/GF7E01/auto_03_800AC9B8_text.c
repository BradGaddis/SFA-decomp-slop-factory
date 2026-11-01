typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef signed int s32;

typedef struct {
    u8 pad00[0x10];
    u32 unk10;
    u8 pad14[0x20 - 0x14];
    u8 *unk20;
    u8 pad24[0xE4 - 0x24];
    u8 unkE4;
    u8 padE5[0x1B0 - 0xE5];
    u32 unk1B0;
    u8 pad1B4[0x1C0 - 0x1B4];
    u32 unk1C0;
} Ctx;

extern Ctx *lbl_80386070;

void fn_800AC9B8(void) {
}

void fn_800AC9BC(u32 v) {
    if (lbl_80386070 == 0) {
        return;
    }
    lbl_80386070->unk1C0 = v;
}

void fn_800AC9D0(u32 v) {
    if (lbl_80386070 == 0) {
        return;
    }
    lbl_80386070->unk1B0 = v;
    lbl_80386070->unkE4 = (v != 0);
}

typedef struct {
    u8 tag;
    u8 pad01[3];
    u32 *ptr;
    u8 pad08[0x30 - 0x08];
} Elem;

s32 fn_800AC9F8(Ctx *self) {
    u32 count;
    u32 i;
    Elem *arr;
    u8 *b;

    if (lbl_80386070 == 0) {
        return 0;
    }
    count = self->unk10;
    for (i = 0; i < count; i++) {
        arr = (Elem *)self->unk20;
        b = (u8 *)self->unk20;
        switch (b[i * 0x30]) {
        case 0x0D:
            {
                u32 *q = arr[i].ptr;

                return (s32)*q;
            }
        default:
            break;
        }
    }
    return -1;
}
