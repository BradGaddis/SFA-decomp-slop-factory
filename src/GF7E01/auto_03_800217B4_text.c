typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

typedef struct {
    u8 pad00[0x2C];
    u32 unk2C;
    u8 pad30[0x48 - 0x30];
} Elem;

typedef struct {
    Elem arr[4];
    u8 pad120[0x15C - 0x120];
    u32 unk15C;
} Big;

extern u32 lbl_80385AF4;
extern Big lbl_802A2B60;

s32 fn_800217B4(u32 idx, u32 b) {
    u32 limit;
    s32 i;

    if (idx >= 4) {
        return 0;
    }
    limit = lbl_80385AF4 * b;
    for (i = 0; i < 4; i++) {
        if (i != idx && (lbl_802A2B60.unk15C - lbl_802A2B60.arr[i].unk2C) <= limit) {
            return 1;
        }
    }
    return 0;
}
