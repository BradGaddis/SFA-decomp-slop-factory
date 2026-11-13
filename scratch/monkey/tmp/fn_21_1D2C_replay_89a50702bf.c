typedef unsigned char u8; typedef unsigned int u32; typedef int s32; typedef signed char s8;
typedef struct { s32 w0,w1,w2,w3; } Blk16;
extern u8 lbl_21_data_6260[];
static void enter(u8 *self) {
    self[0x138E] = 5;
    self[0x1389] = 15;
    if (*(u32 *)(self + 0x13FC) != 0x80000) return;
    self[0x138D] = 1;
    self[0x138A] = 16;
}
int fn_21_1D2C(u32 a, u8 *self) {
    Blk16 t;
    s32 idx = *(s8 *)(self + 0x1364);
    u8 *e;
    if (idx >= 1) return 2409;
    e = (u8 *)lbl_21_data_6260 + idx * 20;
    t = *(Blk16 *)(e + 4);
    *(Blk16 *)(self + 0x11F0) = t;
    if (*(s32 *)(e + 4) == 0) return 2409;
    if (*(void **)e != 0) { ((void (*)(void))*(void **)e)(); } else {
        self[0x138E] = 5;
        self[0x1389] = 15;
        if (*(u32 *)(self + 0x13FC) != 0x80000) return 0;
        self[0x138D] = 1;
        self[0x138A] = 16;
    }
    return 0;
}
