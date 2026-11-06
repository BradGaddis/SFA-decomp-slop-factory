#include "types.h"

typedef struct S2368 {
    u8  pad0[0x98];
    s32 f98;
    u8  pad1[0xC];       /* 0x9C..0xA7 */
    f32 fa8;
    u8  pad2[4];         /* 0xAC..0xAF */
    f32 fb0;
    u8  pad3[0x10];      /* 0xB4..0xC3 */
    s32 fc4;
    s32 fc8;
    s32 fcc;
    s32 fd0;
    u8  pad3b[0x10];     /* 0xD4..0xE3 */
    s32 fe4;
    u8  pad3c[0x118];    /* 0xE8..0x1FF */
    f32 f200;
    f32 f204;
    f32 f208;
    u8  pad5[4];         /* 0x20C..0x20F */
    f32 f210;
    f32 f214;
    f32 f218;
    u8  pad6[4];         /* 0x21C..0x21F */
    f32 f220;
    f32 f224;
    f32 f228;
    u8  pad6b[4];        /* 0x22C..0x22F */
    s32 f230;
    s32 f234;
    s32 f238;
    u8  pad7[0x18];      /* 0x23C..0x253 */
    s32 f254;
} S2368;

extern f32 lbl_10_data_840[24];
extern f32 lbl_10_data_8A0[12];
extern const f32 lbl_10_rodata_38C;
extern const f32 lbl_10_rodata_42C;
extern const f32 lbl_10_rodata_430;
extern const f32 lbl_10_rodata_434;
extern const f32 lbl_10_rodata_448;
extern const f32 lbl_10_rodata_44C;
extern const f32 lbl_10_rodata_450;
extern const f32 lbl_10_rodata_570;
extern const f32 lbl_10_rodata_574;
extern const f32 lbl_10_rodata_578;
extern const f32 lbl_10_rodata_57C;
extern const f32 lbl_10_rodata_580;
extern const f32 lbl_10_rodata_584;
extern const f32 lbl_10_rodata_588;
extern f32 lbl_802991A0[];
extern s32 lbl_80385DE4;

extern void fn_80177C48(void);
extern void fn_80177DE8(s32 a, s32 b);
extern void fn_80177E2C(s32 a, s32 b);
extern void fn_80177EC8(s32 a, f32 b, f32 c, f32 d);
extern void fn_80177EF0(s32 a, f32 b, f32 c, f32 d);
extern void fn_80177E7C(s32 a, f32 b, f32 c, f32 d);
extern void fn_80177F18(s32 a, s32 b);
extern void fn_80177F38(f32 a, f32 b, f32 c);
extern void fn_8016255C(s32 a, f32 b, f32 c);
extern void fn_801625C0(f32 a, f32 b, f32 c);
extern void fn_80162610(s32 a);
extern void fn_80176098(f32 a, f32 b, f32 c, f32 d);
extern void fn_80180218(s32 a, f32 b, f32 c, f32 d);
extern void fn_80169B04(s32 a);
extern void fn_800AC9BC(s32 a);
extern void fn_800B0F00(s32 a);

void fn_10_2368(S2368 *p) {
    s32 i;

    p->f200 = lbl_10_rodata_570;
    p->f204 = lbl_10_rodata_574;
    p->f208 = lbl_10_rodata_578;
    p->f210 = lbl_10_rodata_38C;
    p->f214 = lbl_10_rodata_38C;
    p->f218 = lbl_10_rodata_38C;
    p->f220 = lbl_10_rodata_38C;
    p->f224 = lbl_10_rodata_42C;
    p->f228 = lbl_10_rodata_38C;
    p->f230 = -0x220;
    p->f234 = 0xFFFF755D;
    p->f238 = 0;
    *lbl_10_data_840 = lbl_10_rodata_38C;
    lbl_10_data_840[1] = lbl_10_rodata_38C;
    lbl_10_data_840[2] = lbl_10_rodata_430;
    lbl_10_data_840[3] = lbl_10_rodata_38C;
    lbl_10_data_840[4] = lbl_10_rodata_38C;
    lbl_10_data_840[5] = lbl_10_rodata_42C;
    lbl_10_data_840[6] = lbl_10_rodata_38C;
    lbl_10_data_840[7] = lbl_10_rodata_38C;
    lbl_10_data_840[8] = lbl_10_rodata_38C;
    lbl_10_data_840[9] = lbl_10_rodata_38C;
    lbl_10_data_840[10] = lbl_10_rodata_430;
    lbl_10_data_840[11] = lbl_10_rodata_38C;
    *lbl_10_data_8A0 = lbl_10_rodata_42C;
    lbl_10_data_8A0[1] = lbl_10_rodata_42C;
    lbl_10_data_8A0[2] = lbl_10_rodata_42C;
    lbl_10_data_8A0[3] = lbl_10_rodata_38C;
    lbl_10_data_8A0[4] = lbl_10_rodata_38C;
    lbl_10_data_8A0[5] = lbl_10_rodata_38C;
    lbl_10_data_8A0[6] = lbl_10_rodata_38C;
    lbl_10_data_8A0[7] = lbl_10_rodata_38C;
    lbl_10_data_8A0[8] = lbl_10_rodata_434;
    lbl_10_data_8A0[9] = lbl_10_rodata_434;
    lbl_10_data_8A0[10] = lbl_10_rodata_434;
    lbl_10_data_8A0[11] = lbl_10_rodata_38C;

    fn_80177C48();

    for (i = 0; i < 8; i++) {
        fn_80177DE8(i, 0);
    }

    for (i = 0; i < 2; i++) {
        fn_80177E2C(i, 1);
        fn_80177EC8(i, lbl_10_data_8A0[i * 4], lbl_10_data_8A0[i * 4 + 1], lbl_10_data_8A0[i * 4 + 2]);
        fn_80177EF0(i, lbl_10_data_8A0[i * 4], lbl_10_data_8A0[i * 4 + 1], lbl_10_data_8A0[i * 4 + 2]);
        fn_80177E7C(i, lbl_10_data_840[i * 4], lbl_10_data_840[i * 4 + 1], lbl_10_data_840[i * 4 + 2]);
        fn_80177F18(i, 0x40);
        fn_80177DE8(i, 1);
    }

    fn_80177F38(lbl_10_rodata_434, lbl_10_rodata_434, lbl_10_rodata_434);
    fn_80177E2C(0, 1);
    fn_80177E2C(1, 1);
    fn_8016255C(0, lbl_10_rodata_57C, lbl_10_rodata_580);
    fn_801625C0(lbl_10_rodata_584, lbl_10_rodata_584, lbl_10_rodata_44C);
    fn_80162610(0);
    fn_80176098(lbl_10_rodata_38C, lbl_10_rodata_38C, lbl_10_rodata_38C, lbl_10_rodata_38C);
    fn_80180218(0x18E3, lbl_10_rodata_448, lbl_10_rodata_588, lbl_10_rodata_450);

    p->fa8 = lbl_10_rodata_38C;
    p->fb0 = lbl_10_rodata_38C;
    p->f254 = 0;
    lbl_80385DE4 = 0;
    p->f98 = 0;
    fn_80169B04(0);
    p->fd0 = 0;
    p->fcc = 0;
    p->fc4 = -1;
    p->fc8 = p->fc4 + 1;
    p->fe4 = 0;
    lbl_802991A0[2] = lbl_10_rodata_38C;
    lbl_802991A0[1] = lbl_10_rodata_38C;
    lbl_802991A0[0] = lbl_10_rodata_38C;
    fn_800AC9BC(0);
    fn_800B0F00(0);
}
