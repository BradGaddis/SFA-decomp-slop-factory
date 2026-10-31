typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad0C[0x30 - 0xC];
    u32 unk30;
    u8 pad34[0x40 - 0x34];
} Slot;

extern Slot lbl_802DCA10[4];
extern u32 lbl_803863B8;

s32 fn_8010A594(const f32 *pos) {
    s32 i;
    s32 ret = -1;

    if ((u32)lbl_803863B8 == 0) {
        return -1;
    }

    for (i = 0; i < 4; i++) {
        if (lbl_802DCA10[i].unk30 == 0) {
            lbl_802DCA10[i].x = pos[0];
            lbl_802DCA10[i].y = pos[1];
            lbl_802DCA10[i].z = pos[2];
            lbl_802DCA10[i].unk30++;
            ret = 1;
            break;
        }
    }

    return ret;
}
