#include "types.h"

typedef struct {
    u16 f14A;
    u8 pad[0x14A];
} G1;

typedef struct {
    u8 pad00[0x10];
    f32 f10;               /* 0x10 */
    f32 f14;               /* 0x14 */
    f32 f18;               /* 0x18 */
    u32 f1C;               /* 0x1C */
} Ent;                     /* 0x20 */

__declspec(section ".data") extern G1 lbl_802A2B60;
__declspec(section ".data") extern Ent lbl_802DCB90[];
__declspec(section ".data") extern void *lbl_8025EF18[];

extern "C" s32 lbl_80385B14;
extern "C" const f32 lbl_8038A138;
extern "C" const f32 lbl_8038A13C;
extern "C" const f32 lbl_8038A140;
extern "C" const f32 lbl_8038A144;
extern "C" const f32 lbl_8038A148;
extern "C" const f32 lbl_8038A14C;

extern "C" void fn_8001DA20(s32, void *);
extern "C" void fn_8015E8A8(void *, void *, void *);
extern "C" void fn_8015ECE4(void *);
extern "C" void fn_8015D1C4(void);
extern "C" s32 fn_8015EB54(void *, void *);
extern "C" s32 fn_800FADE0(void *, s32, void *, f32, f32, f32, f32, f32);
extern "C" s32 fn_8016F89C(void *);

extern "C" void fn_8010AFF4(u8 *arg0) {
    u8 sp[16] __attribute__((aligned(16)));
    Ent *p;
    f32 lim;
    s32 i;

    if (lbl_802A2B60.f14A & 0x10) {
        return;
    }
    if (lbl_80385B14 > 4) {
        return;
    }
    p = lbl_802DCB90;
    lim = lbl_8038A138;
    for (i = 0; i < *(s32 *)(arg0 + 0x90); i++, p++) {
        fn_8001DA20(0, sp);
        fn_8015E8A8(sp, sp, p);
        fn_8015ECE4(sp);
        fn_8015D1C4();
        fn_8015EB54(&p->f10, p);
        if (p->f18 < lim) {
            fn_800FADE0(arg0 + 0x40, 5, lbl_8025EF18[p->f1C],
                        lbl_8038A13C + p->f10, lbl_8038A140 + p->f14,
                        lbl_8038A144, lbl_8038A148, lbl_8038A14C);
            fn_8016F89C(arg0 + 0x40);
        }
    }
}
