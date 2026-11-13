typedef unsigned int u32;
typedef signed char s8;
typedef unsigned char u8;

extern "C" u8 lbl_8_data_2638[];
extern "C" u8 lbl_8_bss_4BB[];

struct Obj { u32 f_000; };
typedef void (Obj::*PMF)(u8 *);

extern "C" void fn_8_4E378(Obj *self, u8 *arg1) {
    u16 s0;
    u8 *base = lbl_8_data_2638;
    if ((s8) *lbl_8_bss_4BB == 0) {
        u32 *d = (u32 *) (base + 0x2AC);
        *d = *(u32 *) (base + 0x264);
        d[1] = *(u32 *) (base + 0x268);
        d[2] = *(u32 *) (base + 0x26C);
        d[3] = *(u32 *) (base + 0x270);
        d[4] = *(u32 *) (base + 0x274);
        d[5] = *(u32 *) (base + 0x278);
        d[6] = *(u32 *) (base + 0x27C);
        d[7] = *(u32 *) (base + 0x280);
        d[8] = *(u32 *) (base + 0x284);
        d[9] = *(u32 *) (base + 0x288);
        d[10] = *(u32 *) (base + 0x28C);
        d[11] = *(u32 *) (base + 0x290);
        d[12] = *(u32 *) (base + 0x294);
        d[13] = *(u32 *) (base + 0x298);
        d[14] = *(u32 *) (base + 0x29C);
        d[15] = *(u32 *) (base + 0x2A0);
        d[16] = *(u32 *) (base + 0x2A4);
        d[17] = *(u32 *) (base + 0x2A8);
        *lbl_8_bss_4BB = 1;
    }
    PMF *tab = (PMF *) (base + 0x2AC);
    (self->*tab[*(u32 *) arg1])(arg1);
}
