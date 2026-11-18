#include "types.h"

extern M2C_UNK memcpy();                  /* extern */
__declspec(section ".data") extern f32 lbl_6_rodata_70;
__declspec(section ".data") extern f32 lbl_6_rodata_74;
__declspec(section ".data") extern f32 lbl_6_rodata_78;
__declspec(section ".data") extern f32 lbl_6_rodata_7C;
__declspec(section ".data") extern f32 lbl_6_rodata_80;
__declspec(section ".data") extern f64 lbl_6_rodata_88;
extern M2C_UNK lbl_8022BE10;
extern M2C_UNK lbl_8022BE28;
extern f32 lbl_80385B00;

void fn_6_190(u8 *arg0, void *arg1, s32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u8 sp_frame[128] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f64 *)(sp_frame - 0x10))
#define arg_sp18 (*(f64 *)(sp_frame - 0x8))
#define arg_sp20 (*(f64 *)(sp_frame + 0x0))
#define arg_sp28 (*(f64 *)(sp_frame + 0x8))
#define arg_sp30 (*(f64 *)(sp_frame + 0x10))
#define arg_sp38 (*(f64 *)(sp_frame + 0x18))
#define arg_sp40 (*(f64 *)(sp_frame + 0x20))
#define arg_sp48 (*(f64 *)(sp_frame + 0x28))
#define arg_sp50 (*(void* *)(sp_frame + 0x30))
#define arg_sp6C (*(f32 *)(sp_frame + 0x4C))

    s32 __attribute__((aligned(16))) temp_r0;
    s32 __attribute__((aligned(16))) temp_r27;
    s32 __attribute__((aligned(16))) temp_r31;
    s32 __attribute__((aligned(16))) temp_r3;
    s32 __attribute__((aligned(16))) var_r28;
    s32 __attribute__((aligned(16))) var_r27;
    s32 __attribute__((aligned(16))) var_r27_2;
    u16 *temp_r4;
    u32 temp_r4_2;
    u32 temp_ret;
    u32 __attribute__((aligned(16))) var_r26;
    u32 __attribute__((aligned(16))) var_r26_2;

    fn_801775E4();
    fn_8015D1C4();
    fn_80180218(0x2000U, farg2 / farg3, lbl_6_rodata_70, lbl_6_rodata_74, ((s32)0), ((s32)0));
    fn_8017703C(farg0, farg1, farg2, farg3, lbl_6_rodata_78, lbl_6_rodata_7C);
    fn_801800C4(arg0 + 0xD0, arg0 + 0xE0, arg0 + 0xF0);
    if (!(M2C_FIELD(arg0, f32 *, 0x74) < lbl_6_rodata_80)) {
        goto block_2;
    }
    goto block_3;
block_2:
block_3:
    fn_8009F818(M2C_FIELD(arg0, s32 *, 0x2AC), (arg2 * 2) + ((s8) M2C_FIELD(arg1, u8 *, 0x11) * 5) + (s8) M2C_FIELD(arg1, u8 *, 0x12) + 3);
    fn_80177F4C(&arg_sp50, ((s32)0));
    M2C_FIELD(arg1, s32 *, 0xC) = (s32) M2C_FIELD(arg_sp50, u16 *, 4);
    temp_r31 = (s32) M2C_FIELD(arg_sp50, u16 *, 2) >> 1;
    arg_sp6C = (f32) (M2C_FIELD(arg1, s32 *, 8) % M2C_FIELD(arg1, s32 *, 0xC));
    /* add `extern f32 fn_801EFB1C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_801EFB1C(lbl_80385B00, (f32) lbl_6_rodata_88);
    M2C_FIELD(arg1, s32 *, 8) = (s32) (M2C_FIELD(arg1, s32 *, 8) + temp_ret);
    fn_80179A94(M2C_FIELD(arg0, u32 *, 0x2A0), (u32) &arg_sp50, 0U, (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8017A544(M2C_FIELD(arg0, s32 *, 0x2A4), (s32) M2C_FIELD(arg0, u32 *, 0x2A0), (s32) &arg_sp50, ((s32)0), ((s32)0), ((s32)0));
    var_r28 = 0;
    var_r26 = 0U;
    var_r27 = 0;
    goto loop_5;
block_4:
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2A4);
    memcpy(temp_r0 + var_r27, temp_r0 + (var_r28 + 0x40), 0x40);
    var_r28 += 0x80;
    var_r27 += 0x40;
    var_r26 += 1;
loop_5:
    if (var_r26 < (u32) temp_r31) {
        goto block_4;
    }
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x2A4);
    arg_sp10 = M2C_FIELD(temp_r3, f64 *, 0x600);
    arg_sp18 = M2C_FIELD(temp_r3, f64 *, 0x608);
    arg_sp20 = M2C_FIELD(temp_r3, f64 *, 0x610);
    arg_sp28 = M2C_FIELD(temp_r3, f64 *, 0x618);
    arg_sp30 = M2C_FIELD(temp_r3, f64 *, 0x620);
    arg_sp38 = M2C_FIELD(temp_r3, f64 *, 0x628);
    arg_sp40 = M2C_FIELD(temp_r3, f64 *, 0x630);
    arg_sp48 = M2C_FIELD(temp_r3, f64 *, 0x638);
    temp_r27 = M2C_FIELD(arg0, s32 *, 0x2A8) + ((s8) M2C_FIELD(arg1, u8 *, 0x10) << 0xE);
    fn_8015CD34();
    var_r26_2 = 0U;
    var_r27_2 = 0;
    goto loop_8;
block_7:
    fn_8015D214(M2C_FIELD(arg0, s32 *, 0x2A4) + var_r27_2);
    fn_8015D974(((s32)0), ((s32)0));
    fn_8015D25C(M2C_FIELD(arg0, s32 *, 0x2A4) + var_r27_2);
    var_r27_2 += 0x40;
    var_r26_2 += 1;
loop_8:
    if (var_r26_2 < (u32) temp_r31) {
        goto block_7;
    }
    fn_8015CD98();
    temp_r4 = (unsigned short *) (&lbl_8022BE28 + 0x48 + ((s8) M2C_FIELD(arg1, u8 *, 0x11) * 0x10));
    fn_8017B510(*temp_r4 + 0x10000000, *(temp_r4 + ((s8) M2C_FIELD(arg1, u8 *, 0x10) * 2)) + 0x10000000);
    fn_80160D18(0, (s32) &lbl_6_rodata_78, ((s32)0));
    if ((u32) M2C_FIELD(arg0, u32 *, 0x84) == 0U) {
        goto block_11;
    }
    fn_80162418(0x1F67, M2C_FIELD(arg0, s32 *, 0x2A4), ((s32)0));
    goto block_12;
block_11:
    fn_80162418((s32) *(&lbl_8022BE10 + ((s8) M2C_FIELD(arg1, u8 *, 0x11) * 4)), M2C_FIELD(arg0, s32 *, 0x2A4), ((s32)0));
block_12:
    fn_8015CD34();
    temp_r4_2 = (u32) (u64) fn_8015D974(((s32)0), ((s32)0));
    if ((u32) M2C_FIELD(arg0, u32 *, 0x84) == 0U) {
        goto block_14;
    }
    fn_801621B0(0x1F65, (s32) temp_r4_2);
    goto block_15;
block_14:
    fn_801621B0((s32) *(&lbl_8022BE28 + 0x18 + ((s8) M2C_FIELD(arg1, u8 *, 0x11) * 4)), (s32) temp_r4_2);
block_15:
    fn_8015CD98();
    fn_8015CD34();
    fn_801621B0(0x10064, (s32) (u32) (u64) fn_8015D974(((s32)0), ((s32)0)));
    fn_8015CD98();
    fn_80177604();
    return;
}
