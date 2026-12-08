#include "types.h"

extern u32 fn_8017528C(void);
extern u32 fn_80141898(void);
extern void fn_801891D4(u32, f32, f32, f32, f32, f32, f32);
extern u32 fn_801EFB1C(f32);
extern void fn_80189314(u32, u32, u32, u32);
extern void fn_801818A4(void);
extern void fn_80176734(s32 *, s32, s32);
extern void fn_8015D25C(void *);
extern void fn_8015D1C4(void);
extern f32 fn_80175064(f32);
extern void fn_8015D840(f32, f32, f32);
extern void fn_8015D214(void *);
extern void fn_8016F9D4(void *);

extern f32 lbl_80386908;
extern f32 lbl_8038690C;
extern f32 lbl_80386910;
extern f32 lbl_80386914;
extern f32 lbl_80386918;
extern f32 lbl_8038691C;
extern u8 *lbl_803869E0;

void fn_8016F89C(void *arg0) {
    s32 timer[2];
    u8 buf[0x40] __attribute__((aligned(16)));

    if (*(u32 *)((u8 *)arg0 + 0x40) & 0x20000) {
        u32 ok;
        timer[0] = fn_8017528C();
        if (*(u8 *)(lbl_803869E0 + 0x18) != 0) {
            ok = (fn_80141898() == 0);
        } else {
            ok = 1;
        }
        fn_801891D4(ok, lbl_8038691C, lbl_80386918, lbl_80386914,
                    lbl_80386910, lbl_8038690C, lbl_80386908);
        {
            u32 c;
            u32 b;
            u32 a;
            a = fn_801EFB1C(lbl_80386910);
            b = fn_801EFB1C(lbl_80386914);
            c = fn_801EFB1C(lbl_80386918);
            fn_80189314(fn_801EFB1C(lbl_8038691C), c, b, a);
        }
        fn_801818A4();
        timer[1] = fn_8017528C() - timer[0];
        fn_80176734(timer, 1, 1);
    }
    fn_8015D25C(buf);
    fn_8015D1C4();
    fn_8015D840(*(f32 *)((u8 *)arg0 + 0), *(f32 *)((u8 *)arg0 + 4),
                fn_80175064(*(f32 *)((u8 *)arg0 + 8)));
    fn_8016F9D4(arg0);
    fn_8015D214(buf);
}
