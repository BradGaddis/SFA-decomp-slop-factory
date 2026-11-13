#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021D1B0;

void fn_8001475C(void * __restrict arg0, void const * __restrict arg1) {
    void *self = arg0;
    M2C_FIELD(self, f32 *, 0) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(self, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(self, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(self, f32 *, 0xC) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
    M2C_FIELD(self, f32 *, 0x10) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(self, f32 *, 0x14) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(self, f32 *, 0x18) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(self, f32 *, 0x1C) = (f32) M2C_FIELD(arg1, f32 *, 0x1C);
    M2C_FIELD(self, f32 *, 0x20) = (f32) M2C_FIELD(arg1, f32 *, 0x20);
    M2C_FIELD(self, f32 *, 0x24) = (f32) M2C_FIELD(arg1, f32 *, 0x24);
    M2C_FIELD(self, f32 *, 0x28) = (f32) M2C_FIELD(arg1, f32 *, 0x28);
    M2C_FIELD(self, f32 *, 0x2C) = (f32) M2C_FIELD(arg1, f32 *, 0x2C);
}

void fn_800147C0(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f5;
    f32 temp_f4;
    f32 temp_f9;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f4_2;

    temp_f8 = *((u8 *)0);
    *((u8 *)0) = temp_f8;
    temp_f7 = M2C_FIELD(((u8 *)0), f32 *, 0xC);
    temp_f5 = -M2C_FIELD(((u8 *)0), f32 *, 0x28);
    temp_f6 = M2C_FIELD(((u8 *)0), f32 *, 0x18);
    M2C_FIELD(((u8 *)0), f32 *, 4) = temp_f7;
    temp_f0 = M2C_FIELD(((u8 *)0), f32 *, 4);
    M2C_FIELD(((u8 *)0), f32 *, 8) = temp_f6;
    temp_f3 = M2C_FIELD(((u8 *)0), f32 *, 0x10);
    M2C_FIELD(((u8 *)0), f32 *, 0xC) = temp_f0;
  temp_f9 = -M2C_FIELD(((u8 *)0), f32 *, 0x24);
     temp_f4 = M2C_FIELD(((u8 *)0), f32 *, 0x1C);
    M2C_FIELD(((u8 *)0), f32 *, 0x10) = temp_f3;
    M2C_FIELD(((u8 *)0), f32 *, 0x14) = temp_f4;
    temp_f5_2 = M2C_FIELD(((u8 *)0), f32 *, 8);
    temp_f10 = -M2C_FIELD(((u8 *)0), f32 *, 0x2C);
    temp_f4_2 = M2C_FIELD(((u8 *)0), f32 *, 0x14);
    M2C_FIELD(((u8 *)0), f32 *, 0x18) = temp_f5_2;
    temp_f3_2 = M2C_FIELD(((u8 *)0), f32 *, 0x20);
    M2C_FIELD(((u8 *)0), f32 *, 0x1C) = temp_f4_2;
    M2C_FIELD(((u8 *)0), f32 *, 0x20) = temp_f3_2;
    M2C_FIELD(((u8 *)0), f32 *, 0x24) = (f32) ((temp_f10 * temp_f5_2) + ((temp_f9 * temp_f8) + (temp_f5 * temp_f0)));
    M2C_FIELD(((u8 *)0), f32 *, 0x28) = (f32) ((temp_f10 * temp_f4_2) + ((temp_f9 * temp_f7) + (temp_f5 * temp_f3)));
    M2C_FIELD(((u8 *)0), f32 *, 0x2C) = (f32) ((temp_f10 * temp_f3_2) + ((temp_f9 * temp_f6) + (temp_f5 * temp_f4)));
}

void fn_80014854(void *self) {
    M2C_FIELD(self, f32 *, 0) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0);
    M2C_FIELD(self, f32 *, 4) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 4);
    M2C_FIELD(self, f32 *, 8) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 8);
    M2C_FIELD(self, f32 *, 0xC) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0xC);
    M2C_FIELD(self, f32 *, 0x10) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0x10);
    M2C_FIELD(self, f32 *, 0x14) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0x14);
    M2C_FIELD(self, f32 *, 0x18) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0x18);
    M2C_FIELD(self, f32 *, 0x1C) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0x1C);
    M2C_FIELD(self, f32 *, 0x20) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0x20);
    M2C_FIELD(self, f32 *, 0x24) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0x24);
    M2C_FIELD(self, f32 *, 0x28) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0x28);
    M2C_FIELD(self, f32 *, 0x2C) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0x2C);
}

void fn_800148BC(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    *((u8 *)0) = ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x10) = (f32) ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x20) = (f32) ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x30) = (f32) ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 4) = (f32) ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x14) = (f32) ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x24) = (f32) ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x34) = (f32) ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 8) = (f32) ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x18) = (f32) ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x28) = (f32) ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), s32 *, 0xC) = 0;
    M2C_FIELD(((u8 *)0), f32 *, 0x38) = (f32) ((s32)0);
    M2C_FIELD(((u8 *)0), s32 *, 0x1C) = 0;
    M2C_FIELD(((u8 *)0), s32 *, 0x2C) = 0;
    M2C_FIELD(((u8 *)0), f32 *, 0x3C) = (f32) ((s32)0);
}
