#include "types.h"

extern M2C_UNK fn_8_4DBC();                                /* extern */
extern void *lbl_7_bss_0;
__declspec(section ".data") extern M2C_UNK lbl_7_data_0;
__declspec(section ".data") extern f32 lbl_7_rodata_138;
__declspec(section ".data") extern const f32 lbl_7_rodata_14C;
__declspec(section ".data") extern f32 lbl_7_rodata_7C;
__declspec(section ".data") extern f32 lbl_7_rodata_84;
__declspec(section ".data") extern f32 lbl_7_rodata_88;
__declspec(section ".data") extern f32 lbl_7_rodata_8C;
__declspec(section ".data") extern f32 lbl_7_rodata_90;
__declspec(section ".data") extern f32 lbl_7_rodata_94;
__declspec(section ".data") extern f32 lbl_7_rodata_98;

void fn_7_1944(void * __restrict arg0) {
    void *self = arg0;
    M2C_UNK (*temp_r12)(void *);
    u32 temp_ret;
    void *temp_r3;
    void *temp_r3_2;

    fn_80177604();
    fn_801775E4();
    fn_8018079C(lbl_7_rodata_84, lbl_7_rodata_88, lbl_7_rodata_8C, lbl_7_rodata_84, lbl_7_rodata_14C, lbl_7_rodata_138);
    temp_ret = fn_80176098(lbl_7_rodata_84, lbl_7_rodata_84, lbl_7_rodata_84, lbl_7_rodata_84);
    fn_80176218(3U, (u32) (u64) temp_ret, (*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    fn_8015D1C4();
    fn_801800C4((u32) ((u8 *)&lbl_7_data_0 + 0x10), (u32) ((u8 *)&lbl_7_data_0 + 0x20), (u32) ((u8 *)&lbl_7_data_0 + 0x30));
    temp_r3 = (u8 *)&lbl_7_data_0 + 0x6C;
    M2C_FIELD(self, s32 *, 0xB8) = 0;
    M2C_FIELD(temp_r3, s8 *, 8) = 0;
    M2C_FIELD(temp_r3, s8 *, 0x18) = 0;
    M2C_FIELD(temp_r3, s8 *, 0x28) = 0;
    M2C_FIELD(temp_r3, s8 *, 0x38) = 0;
    M2C_FIELD(temp_r3, s8 *, 0x48) = 0;
    M2C_FIELD(temp_r3, s8 *, 0x58) = 0;
    M2C_FIELD(temp_r3, s8 *, 0x68) = 0;
    M2C_FIELD(temp_r3, s8 *, 0x78) = 0;
    M2C_FIELD(temp_r3, s8 *, 0x88) = 0;
    M2C_FIELD(temp_r3, s8 *, 0x98) = 0;
    M2C_FIELD(temp_r3, s8 *, 0xA8) = 0;
    M2C_FIELD(temp_r3, s8 *, 0xB8) = 0;
    M2C_FIELD(temp_r3, s8 *, 0xC8) = 0;
    M2C_FIELD(temp_r3, s8 *, 0xD8) = 0;
    M2C_FIELD(temp_r3, s8 *, 0xE8) = 0;
    M2C_FIELD(temp_r3, s8 *, 0xF8) = 0;
    M2C_FIELD(temp_r3, s8 *, 0x108) = 0;
    M2C_FIELD(temp_r3, s8 *, 0x118) = 0;
    if ((u32) M2C_FIELD(self, u32 *, 0x3C) == 0U) {
        goto block_2;
    }
    fn_8_4DBC();
block_2:
    fn_80177604();
    fn_801775E4();
    temp_r3_2 = (u8 *)&lbl_7_data_0 + 0x6C + (M2C_FIELD(lbl_7_bss_0, s32 *, 0xAC) * 0x10);
    if ((s8) M2C_FIELD(temp_r3_2, u8 *, 8) != 0) {
        goto block_5;
    }
    temp_r12 = M2C_FIELD(temp_r3_2, M2C_UNK (**)(void *), 0xC);
    if (temp_r12 == NULL) {
        goto block_5;
    }
    temp_r12(self);
block_5:
    fn_80177604();
    fn_80180218(0x2000U, lbl_7_rodata_90, lbl_7_rodata_94, lbl_7_rodata_98, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    fn_8017703C(lbl_7_rodata_84, lbl_7_rodata_84, lbl_7_rodata_88, lbl_7_rodata_8C, lbl_7_rodata_84, lbl_7_rodata_7C);
    return;
}
