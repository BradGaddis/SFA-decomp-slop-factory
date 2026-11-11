#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022749C;
__declspec(section ".data") extern M2C_UNK lbl_802274D8;
extern M2C_UNK lbl_803851E8;
extern const f32 lbl_803876A8;
extern const f32 lbl_803876AC;

void fn_800CF3D0(void *self, u32 type, void *dst, M2C_UNK *name, u32 flag, f32 f);
void fn_8001295C(void *out, void *in, u32 sel);
void fn_800131C4(void *out, M2C_UNK *name, void *in);
f32 fn_80028700(void *self, void *a, void *b, u32 type);

f32 fn_800469A8(u8 *self) {
    f32 sp28[12];
    f32 sp1C[3];
    f32 sp10[3];
    s16 sp8[3];
    u32 var_r31;
    s32 i;

    if (!(M2C_FIELD(self, u8 *, 0x10D) & 1)) {
        return lbl_803876A8;
    }
    var_r31 = 0x10;
    if (M2C_FIELD(self, u8 *, 0x155) == 1) {
        var_r31 = 0x19;
    }
    fn_800CF3D0(self, var_r31, self + 0x40, &lbl_8022749C, 1, lbl_803876AC);
    for (i = 0; i < 3; i++) {
        sp8[i] = (s16) M2C_FIELD(self, s32 *, 0x90 + i * 4);
    }
    fn_8001295C(sp28, sp8, *((u8 *)&lbl_803851E8 + M2C_FIELD(self, u8 *, 0xAC)));
    fn_800131C4(sp1C, &lbl_8022749C, sp28);
    for (i = 0; i < 3; i++) {
        sp1C[i] = M2C_FIELD(self, f32 *, 0x80 + i * 4) + sp1C[i];
    }
    fn_800131C4(sp10, &lbl_802274D8, sp28);
    return fn_80028700(self, sp1C, sp10, var_r31);
}
