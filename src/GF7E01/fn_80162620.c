typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 a;
    u8 pad;
    u16 b;
    u8 c[0x14];
} Blk;

extern Blk lbl_802FA440;

void fn_80162620(u8 a, u16 b, void *src) {
    lbl_802FA440.a = a;
    lbl_802FA440.b = b;
    memcpy(lbl_802FA440.c, src, 0x14);
}
