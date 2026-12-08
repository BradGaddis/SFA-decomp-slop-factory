#include "types.h"

extern void memcpy(void *, void *, u32);
__declspec(section ".data") extern f32 lbl_6_rodata_70;
__declspec(section ".data") extern f32 lbl_6_rodata_74;
__declspec(section ".data") extern f32 lbl_6_rodata_78;
__declspec(section ".data") extern f32 lbl_6_rodata_7C;
__declspec(section ".data") extern f32 lbl_6_rodata_80;
__declspec(section ".data") extern f64 lbl_6_rodata_88;
extern u16 lbl_8022BE10[];
extern u16 lbl_8022BE28[];
extern f32 lbl_80385B00;

extern void fn_801775E4(void);
extern void fn_8015D1C4(void);
extern void fn_80180218(s32, f32, f32, f32);
extern void fn_8017703C(f32, f32, f32, f32, f32, f32);
extern void fn_801800C4(u8 *, u8 *, u8 *);
extern s32 fn_8009F818(s32, s32);
extern void fn_80177F4C(void **, s32);
extern s32 fn_801EFB1C(f32, f64);
extern void fn_80179A94(s32, void *, s32);
extern void fn_8017A544(s32, s32, void *);
extern void fn_8015CD34(void);
extern void fn_8015D214(void *);
extern void fn_8015D974(void *);
extern void fn_8015D25C(void *);
extern void fn_8015CD98(void);
extern void fn_8017B510(s32, s32);
extern void fn_80160D18(s32, f32, f32);
extern void fn_80162418(s32, s32, f32);
extern void fn_801621B0(s32, f32);
extern void fn_80177604(void);

typedef struct {
    void *p;
    u8 pad0[0x18];
    f32 f;
} S50;

void fn_6_190(u8 *arg0, void *arg1, s32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f64 sp10[8];
    S50 sp50;

    s32 temp_r0;
    s32 temp_r27;
    s32 temp_r31;
    s32 temp_r3;
    s32 var_r28;
    s32 var_r27;
    s32 var_r27_2;
    u16 *temp_r4;
    s32 temp_ret;
    u32 var_r26;
    u32 var_r26_2;
    f32 var_f31;

    fn_801775E4();
    fn_8015D1C4();
    fn_80180218(0x2000, farg2 / farg3, lbl_6_rodata_70, lbl_6_rodata_74);
    fn_8017703C(farg0, farg1, farg2, farg3, lbl_6_rodata_78, lbl_6_rodata_7C);
    fn_801800C4(arg0 + 0xD0, arg0 + 0xE0, arg0 + 0xF0);
    var_f31 = M2C_FIELD(arg0, f32 *, 0x74);
    if (var_f31 >= lbl_6_rodata_80) {
        var_f31 = lbl_6_rodata_80;
    }
    temp_ret = fn_8009F818(M2C_FIELD(arg0, s32 *, 0x2AC), (arg2 * 2) + ((s8) M2C_FIELD(arg1, u8 *, 0x11) * 5) + (s8) M2C_FIELD(arg1, u8 *, 0x12) + 3);
    fn_80177F4C(&sp50.p, temp_ret);
    M2C_FIELD(arg1, s32 *, 0xC) = (s32) M2C_FIELD(sp50.p, u16 *, 4);
    temp_r31 = (s32) M2C_FIELD(sp50.p, u16 *, 2) >> 1;
    sp50.f = (f32) (M2C_FIELD(arg1, s32 *, 8) % M2C_FIELD(arg1, s32 *, 0xC));
    temp_ret = fn_801EFB1C(lbl_80385B00, lbl_6_rodata_88);
    M2C_FIELD(arg1, s32 *, 8) = (s32) (M2C_FIELD(arg1, s32 *, 8) + temp_ret);
    fn_80179A94(M2C_FIELD(arg0, s32 *, 0x2A0), &sp50, 0);
    fn_8017A544(M2C_FIELD(arg0, s32 *, 0x2A4), M2C_FIELD(arg0, s32 *, 0x2A0), &sp50);
    var_r28 = 0;
    var_r26 = 0U;
    var_r27 = var_r28;
    goto loop_5;
block_4:
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2A4);
    memcpy((void *)(temp_r0 + var_r27), (void *)(temp_r0 + (var_r28 + 0x40)), 0x40);
    var_r28 += 0x80;
    var_r27 += 0x40;
    var_r26 += 1;
loop_5:
    if (var_r26 < (u32) temp_r31) {
        goto block_4;
    }
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x2A4);
    sp10[0] = M2C_FIELD(temp_r3, f64 *, 0x600);
    sp10[1] = M2C_FIELD(temp_r3, f64 *, 0x608);
    sp10[2] = M2C_FIELD(temp_r3, f64 *, 0x610);
    sp10[3] = M2C_FIELD(temp_r3, f64 *, 0x618);
    sp10[4] = M2C_FIELD(temp_r3, f64 *, 0x620);
    sp10[5] = M2C_FIELD(temp_r3, f64 *, 0x628);
    sp10[6] = M2C_FIELD(temp_r3, f64 *, 0x630);
    sp10[7] = M2C_FIELD(temp_r3, f64 *, 0x638);
    temp_r27 = M2C_FIELD(arg0, s32 *, 0x2A8) + ((s8) M2C_FIELD(arg1, u8 *, 0x10) << 0xE);
    fn_8015CD34();
    var_r26_2 = 0U;
    var_r28 = temp_r27;
    var_r27_2 = var_r26_2;
    goto loop_8;
block_7:
    fn_8015D214((void *)(M2C_FIELD(arg0, s32 *, 0x2A4) + var_r27_2));
    fn_8015D974((void *) var_r28);
    fn_8015D25C((void *)(M2C_FIELD(arg0, s32 *, 0x2A4) + var_r27_2));
    var_r27_2 += 0x40;
    var_r28 += 0x40;
    var_r26_2 += 1;
loop_8:
    if (var_r26_2 < (u32) temp_r31) {
        goto block_7;
    }
    fn_8015CD98();
    temp_r4 = &lbl_8022BE28[0x24 + ((s8) M2C_FIELD(arg1, u8 *, 0x11) * 8)];
    fn_8017B510((s32) (temp_r4[0] + 0x10000000), (s32) (temp_r4[(s8) M2C_FIELD(arg1, u8 *, 0x10)] + 0x10000000));
    fn_80160D18(0, lbl_6_rodata_78, lbl_6_rodata_78);
    if ((u32) M2C_FIELD(arg0, u32 *, 0x84) == 0U) {
        goto block_11;
    }
    fn_80162418(0x1F67, M2C_FIELD(arg0, s32 *, 0x2A4), var_f31);
    goto block_12;
block_11:
    fn_80162418((s32) lbl_8022BE10[(s8) M2C_FIELD(arg1, u8 *, 0x11) * 2], M2C_FIELD(arg0, s32 *, 0x2A4), var_f31);
block_12:
    fn_8015CD34();
    fn_8015D974((void *) (M2C_FIELD(arg0, s32 *, 0x2A4) + 0x1C0));
    if ((u32) M2C_FIELD(arg0, u32 *, 0x84) == 0U) {
        goto block_14;
    }
    fn_801621B0(0x1F65, var_f31);
    goto block_15;
block_14:
    fn_801621B0((s32) lbl_8022BE28[0xC + ((s8) M2C_FIELD(arg1, u8 *, 0x11) * 2)], var_f31);
block_15:
    fn_8015CD98();
    fn_8015CD34();
    fn_8015D974(sp10);
    fn_801621B0(0x10064, var_f31);
    fn_8015CD98();
    fn_80177604();
    return;
}
