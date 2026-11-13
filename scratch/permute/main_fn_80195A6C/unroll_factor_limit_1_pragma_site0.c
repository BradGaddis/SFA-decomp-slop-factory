#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 sp14;
extern u32 sp10;
extern u32 saved_reg_lr;

__declspec(section ".data") extern M2C_UNK lbl_80335F60;
extern M2C_UNK (*lbl_80386B58)(s32);
extern s32 lbl_80386B5C;

extern void *memcpy(...);
extern M2C_UNK fn_801E42C0(...);
extern M2C_UNK fn_801A6D80(...);
extern M2C_UNK fn_801DFCC4(...);
    extern M2C_UNK fn_8017BC00();
extern M2C_UNK DCFlushRange(...);
extern M2C_UNK fn_801E6234(...);
extern M2C_UNK fn_801E0DF4(...);
extern M2C_UNK fn_801DFFC8(...);
    extern M2C_UNK fn_801A5420();
void fn_80195A6C(void) {
    u16 s0;
    M2C_UNK sp4;
    void *temp_r4;
    u32 sp8;
    u32 b0;

    fn_801A5420();
    if ((s32) M2C_FIELD(&lbl_80335F60, s32 *, 0x17C) != 0) {
        if (((s32) M2C_FIELD(&lbl_80335F60, s32 *, 0x17C) >= 0) && ((s32) M2C_FIELD(&lbl_80335F60, s32 *, 0x17C) < 4)) {
            fn_801DFFC8(M2C_FIELD(&lbl_80335F60, u32 *, 0x50), (u32) &sp8);
            if (sp8 != 0U) {
                M2C_STRUCT_COPY((s32) ((u8 *)&lbl_80335F60 + 0x54) + 4, (s32) &sp4 + 4, 0x88);
                if ((s32) M2C_FIELD(&lbl_80335F60, s32 *, 0x17C) != 3) {
                    M2C_FIELD(&lbl_80335F60, s32 *, 0x17C) = (s32) (M2C_FIELD(&lbl_80335F60, s32 *, 0x17C) + 1);
                }
                fn_801E0DF4(M2C_FIELD(&lbl_80335F60, u32 *, 0x50), sp10 * 4, sp14);
                fn_801E6234(M2C_FIELD(&lbl_80335F60, u32 *, 0x50), (u32) &sp8, M2C_FIELD(((u8 *)&lbl_80335F60 + (M2C_FIELD(&lbl_80335F60, s32 *, 0x180) * 4)), u32 *, 0xE4));
                DCFlushRange((u32) ((u8 *)&lbl_80335F60 + (M2C_FIELD(&lbl_80335F60, s32 *, 0x180) * 4) + 0xE4), M2C_FIELD(&lbl_80335F60, u32 *, 0xF4), ((s32)0));
                fn_8017BC00();
                M2C_FIELD(&lbl_80335F60, s32 *, 0x180) = (s32) (M2C_FIELD(&lbl_80335F60, s32 *, 0x180) == 0);
                fn_801DFCC4(M2C_FIELD(&lbl_80335F60, u32 *, 0x50));
            }
            temp_r4 = (void *) (M2C_FIELD(M2C_FIELD(&lbl_80335F60, u32 *, 0x50), M2C_UNK *, 0));
            M2C_FIELD(&lbl_80335F60, s32 *, 0x54) = M2C_FIELD(temp_r4, s32 (**)(u32, void *), 0x20)(M2C_FIELD(&lbl_80335F60, u32 *, 0x50), temp_r4);
        }
    } else {
        fn_801A6D80(1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        if ((s32) ((s32)0) == 3) {
            fn_801E42C0(M2C_FIELD(&lbl_80335F60, u32 *, 0x50), 1U, M2C_FIELD(&lbl_80335F60, u32 *, 0x178));
            M2C_FIELD(&lbl_80335F60, s32 *, 0x17C) = 1;
        }
    }
    if (((s32) M2C_FIELD(&lbl_80335F60, s32 *, 0x17C) == 3) && (((M2C_UNK (*)(s32)) lbl_80386B58) != NULL)) {
        lbl_80386B58(lbl_80386B5C);
    }
}
