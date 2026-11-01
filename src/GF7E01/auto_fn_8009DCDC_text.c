typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

extern f32 lbl_803889D0;
extern f32 lbl_803889D4;
extern f32 lbl_803889D8;
extern f32 lbl_803889DC;
extern void fn_80070C78(void *, f32, f32);
extern f32 fn_80070B80(void);
extern void fn_80011CCC(void *, void *);
extern void fn_8015D214(void *);
extern void fn_80162250(u32, u32, f32, f32);

void fn_8009DCDC(u8 *self)
{
    u8 buf[0x40] __attribute__((aligned(16)));
    f32 t;
    f32 v;
    u32 line;
    fn_80070C78(self + 0xc0, lbl_803889D0, lbl_803889D4);
    t = fn_80070B80();
    if (t > lbl_803889D8) {
        fn_80011CCC(buf, self + 0xe4);
        fn_8015D214(buf);
        v = *(f32 *)(self + 0x144);
        if (v >= lbl_803889DC) {
            line = 0x14db;
        } else {
            v = -v;
            line = 0x14dd;
        }
        fn_80162250(0x14dc, line, v, t);
    }
}
