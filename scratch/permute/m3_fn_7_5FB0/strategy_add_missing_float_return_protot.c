#include "types.h"

extern M2C_UNK fn_8_4DBC();                             /* extern */
extern void *lbl_7_bss_10;
__declspec(section ".data") extern M2C_UNK lbl_7_data_4E0;
__declspec(section ".data") extern f32 lbl_7_rodata_1B4;
__declspec(section ".data") extern f32 lbl_7_rodata_1BC;
__declspec(section ".data") extern f32 lbl_7_rodata_1C0;
__declspec(section ".data") extern f32 lbl_7_rodata_1C4;
__declspec(section ".data") extern f32 lbl_7_rodata_1C8;
__declspec(section ".data") extern f32 lbl_7_rodata_1CC;
__declspec(section ".data") extern f32 lbl_7_rodata_1D0;
__declspec(section ".data") extern f32 lbl_7_rodata_1F4;
__declspec(section ".data") extern f32 lbl_7_rodata_1F8;

void fn_7_5FB0(void *arg0) {
    M2C_UNK (*temp_r12)(void *);
    u32 temp_ret;
    void *temp_r3;
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 0x2CC);
    if (temp_r4 == NULL) {
        goto block_7;
    }
    if ((u32) M2C_FIELD(temp_r4, u32 *, 0) != 0U) {
        goto block_3;
    }
    return;
block_3:
    fn_80177604();
    fn_801775E4();
    fn_8018079C(lbl_7_rodata_1BC, lbl_7_rodata_1C0, lbl_7_rodata_1C4, lbl_7_rodata_1BC, lbl_7_rodata_1F4, lbl_7_rodata_1F8);
    /* add `extern f32 fn_80176098(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_80176098(lbl_7_rodata_1BC, lbl_7_rodata_1BC, lbl_7_rodata_1BC, lbl_7_rodata_1BC);
    fn_80176218(3U, (u32) (u64) temp_ret, (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D1C4();
    fn_801800C4((u32) ((u8 *)&lbl_7_data_4E0 + 0x1E0), (u32) ((u8 *)&lbl_7_data_4E0 + 0x1F0), (u32) ((u8 *)&lbl_7_data_4E0 + 0x200));
    M2C_FIELD(arg0, s32 *, 0xB8) = 0;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x2CC), void **, 0x10), s8 *, 8) = 0;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x2CC), void **, 0x10), s8 *, 0x18) = 0;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x2CC), void **, 0x10), s8 *, 0x28) = 0;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x2CC), void **, 0x10), s8 *, 0x38) = 0;
    fn_8_4DBC(M2C_FIELD(M2C_FIELD(arg0, void **, 0x2CC), u32 *, 0));
    fn_80177604();
    fn_801775E4();
    temp_r3 = M2C_FIELD(M2C_FIELD(arg0, u8 **, 0x2CC), u8 **, 0x10) + (M2C_FIELD(lbl_7_bss_10, s32 *, 0xAC) * 0x10);
    if ((s8) M2C_FIELD(temp_r3, u8 *, 8) != 0) {
        goto block_6;
    }
    temp_r12 = M2C_FIELD(temp_r3, M2C_UNK (**)(void *), 0xC);
    if (temp_r12 == NULL) {
        goto block_6;
    }
    temp_r12(arg0);
block_6:
    fn_80177604();
    fn_80180218(0x2000U, lbl_7_rodata_1C8, lbl_7_rodata_1CC, lbl_7_rodata_1D0, ((s32)0), ((s32)0));
    fn_8017703C(lbl_7_rodata_1BC, lbl_7_rodata_1BC, lbl_7_rodata_1C0, lbl_7_rodata_1C4, lbl_7_rodata_1BC, lbl_7_rodata_1B4);
block_7:
    return;
}
