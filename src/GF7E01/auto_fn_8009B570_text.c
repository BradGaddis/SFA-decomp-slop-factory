typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef float f32;
typedef int s32;
typedef unsigned char u8;

extern s16 lbl_80385488;
extern f32 lbl_803888BC;
extern f32 lbl_803888C0;
extern f32 lbl_803888C4;
extern f32 lbl_80388900;
extern void fn_8008ABB4(void);
extern f32 fn_80070990(u32, void *, f32);
extern void fn_80162610(u32);
extern void fn_8008ABF4(void *, f32, f32, f32, f32);
extern void fn_8015D214(void *);
extern void fn_801621B0(u32, f32);

void fn_8009B570(u8 *self)
{
    s32 id;
    f32 s;
    if (*(s16 *)(self + 0x11a) != 0)
        return;
    id = (&lbl_80385488)[*(s16 *)(self + 0x118)];
    fn_8008ABB4();
    s = fn_80070990(id, self + 0x40, lbl_803888BC);
    if (s > lbl_803888C4) {
        fn_80162610(1);
        if (*(s16 *)(self + 0x11c) > 0) {
            fn_8008ABF4(self + 0x70, lbl_803888BC, lbl_803888BC, lbl_803888BC, lbl_803888C0);
            s = s * lbl_80388900;
        }
        fn_8015D214(self + 0x40);
        fn_801621B0(id, s);
        if (*(s16 *)(self + 0x11c) > 0)
            fn_8008ABB4();
    }
}
