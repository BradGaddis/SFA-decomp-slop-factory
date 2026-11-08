#include "types.h"

extern s32 lbl_9_bss_274;
extern const f32 lbl_9_rodata_CC;
extern const f32 lbl_9_rodata_D0;
extern const f32 lbl_9_rodata_E0;
extern const f32 lbl_9_rodata_E4;
extern const f32 lbl_9_rodata_F4;
extern const f32 lbl_9_rodata_128;
extern const f32 lbl_9_rodata_188;
extern const f32 lbl_9_rodata_18C;
extern const f32 lbl_9_rodata_190;
extern const f32 lbl_9_rodata_194;
extern const f32 lbl_9_rodata_198;

extern u32 fn_801EFB1C(f32);
extern f32 fn_8015F068(s32);
extern void fn_8015CD34(void);
extern void fn_8015D974(f32 *);
extern void fn_80170E18(f32 *);
extern void fn_8015CD98(void);

typedef struct { f32 g[10]; u32 h0; u32 h1; } P1;
typedef struct { f32 m[16]; P1 p1; f32 p2[6]; } Blk;

void fn_9_2C5C(u8 *obj) {
    Blk blk __attribute__((aligned(16)));
    f32 a;

    if (lbl_9_bss_274 == 0) {
        if (*(s32 *) (obj + 0xFC) == 0) return;
    }
    if (lbl_9_bss_274 == 7) {
        goto out;
    } else {
    }
    if (lbl_9_bss_274 != 7) {
        blk.p1.g[0] = lbl_9_rodata_CC;
        blk.p1.g[1] = lbl_9_rodata_CC;
        blk.p1.g[2] = lbl_9_rodata_CC;
        blk.p1.g[5] = lbl_9_rodata_CC;
        blk.p1.g[4] = lbl_9_rodata_CC;
        blk.p1.g[6] = lbl_9_rodata_F4;
        blk.p1.g[7] = lbl_9_rodata_188;
        blk.p1.h0 = 0;
        blk.p1.h1 = 0;
        blk.p1.g[9] = lbl_9_rodata_D0;
        blk.p1.g[8] = lbl_9_rodata_D0;
        a = fn_8015F068((s32) (lbl_9_rodata_18C * ((f32) (fn_801EFB1C(*(f32 *) (obj + 0x110)) % 120) / lbl_9_rodata_190)));
        a = lbl_9_rodata_E4 * a - lbl_9_rodata_194;
        if (lbl_9_rodata_E4 * a < lbl_9_rodata_CC) a = lbl_9_rodata_CC;
        blk.p2[0] = lbl_9_rodata_D0;
        blk.p2[1] = lbl_9_rodata_D0;
        blk.p2[2] = lbl_9_rodata_D0;
        blk.p2[3] = a;
        ((s32 *) blk.p2)[4] = 0x01000504;
        ((s32 *) blk.p2)[5] = 0x10020002;
        fn_8015CD34();
        blk.m[0] = lbl_9_rodata_D0;
        blk.m[4] = lbl_9_rodata_CC;
        blk.m[8] = lbl_9_rodata_CC;
        blk.m[12] = lbl_9_rodata_CC;
        blk.m[1] = lbl_9_rodata_CC;
        blk.m[5] = lbl_9_rodata_E0;
        blk.m[9] = lbl_9_rodata_CC;
        blk.m[13] = lbl_9_rodata_198;
        blk.m[2] = lbl_9_rodata_CC;
        blk.m[6] = lbl_9_rodata_CC;
        blk.m[10] = lbl_9_rodata_D0;
        blk.m[14] = lbl_9_rodata_CC;
        blk.m[3] = lbl_9_rodata_CC;
        blk.m[7] = lbl_9_rodata_CC;
        blk.m[11] = lbl_9_rodata_CC;
        blk.m[15] = lbl_9_rodata_D0;
        fn_8015D974((f32 *) &blk);
        fn_80170E18((f32 *) ((u8 *) &blk + 0x40));
        fn_8015CD98();
    }
out:
    ;
}
