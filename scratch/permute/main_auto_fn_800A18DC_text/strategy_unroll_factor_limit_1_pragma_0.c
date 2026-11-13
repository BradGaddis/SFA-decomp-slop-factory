#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_8008D478(); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80248A80;
__declspec(section ".data") extern M2C_UNK lbl_802CFF30;
extern u32 lbl_80385B10;
extern s32 lbl_80385B14;
extern f32 lbl_8038600C;
extern f32 lbl_80386010;
extern f32 lbl_80388B38;
extern f32 lbl_80388B5C;
extern const f32 lbl_80388B64;
extern f32 lbl_80388B68;
extern f32 lbl_80388B6C;
extern const f32 lbl_80388B70;
extern const f32 lbl_80388B74;
extern const f32 lbl_80388B78;
extern const f32 lbl_80388B7C;
extern f32 lbl_80388B80;
extern f32 lbl_80388B84;
extern f32 lbl_80388B88;
extern const f32 lbl_80388B8C;
extern const f32 lbl_80388B90;
extern const f32 lbl_80388B94;
extern const f32 lbl_80388B98;
extern const f32 lbl_80388B9C;
extern f32 lbl_80388BA0;
extern f32 lbl_80388BA4;
extern f32 lbl_80388BA8;
extern const f32 lbl_80388BAC;

void fn_800A18DC() {
    u8 sp_frame[148] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(M2C_UNK *)(sp_frame + 0xC))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))

    f32 *temp_r27;
    f32 *temp_r28;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f5;
    f32 temp_f7;
    s32 temp_r26;
    s32 temp_r29;
    u8 *temp_r26_2;
    u8 *temp_r31;
    u8 *temp_r4;
    u8 *temp_r5;
    f32 phi_f3;

    if ((u32) lbl_80385B10 != 0U) {
        temp_r26 = lbl_80385B14 & ~(4 - (4 + M2C_CARRY));
        fn_8008D478(&arg_sp50, &arg_sp20, &arg_sp10, 4, lbl_80385B14);
        temp_r4 = (u8 *)&lbl_80248A80 + 0xA0;
        M2C_FIELD(&lbl_80248A80, f32 *, 0xA0) = (f32) (lbl_80388B64 * arg_sp20);
        M2C_FIELD(temp_r4, f32 *, 4) = (f32) (lbl_80388B64 * arg_sp24);
        M2C_FIELD(temp_r4, f32 *, 8) = (f32) (lbl_80388B64 * arg_sp28);
        fn_8015E874(&arg_sp2C, temp_r4, lbl_80385B10 + 0x40);
        temp_r29 = temp_r26 * 4;
        temp_r28 = (float *) ((u8 *)&lbl_802CFF30 + 0x169C + temp_r29);
        temp_r27 = (float *) ((u8 *)&lbl_802CFF30 + 0x16AC + temp_r29);
        fn_80176FD8(temp_r28, temp_r27, &lbl_8038600C, &lbl_80386010, NULL, NULL);
        fn_8015D1C4();
        fn_8015EB54((u32) &arg_sp40, (u32) &arg_sp2C, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_f5 = *temp_r28;
        if ((arg_sp40 < temp_f5) || (((s32)0), (((lbl_8038600C + temp_f5) == arg_sp40) != 0)) || (temp_f7 = *temp_r27, ((arg_sp44 < temp_f7) != 0)) || (((s32)0), (((lbl_80386010 + temp_f7) == arg_sp44) != 0)) || (((s32)0), ((arg_sp48 == lbl_80388B38) != 0))) {
            *((u8 *)&lbl_802CFF30 + 0x167C + temp_r29) = -1;
            return;
        }
        temp_f27 = lbl_80386010 * lbl_80388B68;
        temp_f28 = lbl_8038600C * lbl_80388B68;
        temp_f29 = (arg_sp44 - temp_f7) - temp_f27;
        temp_f30 = (arg_sp40 - temp_f5) - temp_f28;
        *((u8 *)&lbl_802CFF30 + 0x167C + temp_r29) = (s32) (s16) arg_sp40;
        temp_f3 = (temp_f30 * temp_f30) + (temp_f29 * temp_f29);
        *((u8 *)&lbl_802CFF30 + 0x168C + temp_r29) = (s32) (s16) arg_sp44;
        phi_f3 = temp_f3;
        if (temp_f3 > lbl_80388B6C) {
            phi_f3 = lbl_80388B6C;
        }
        temp_r5 = (u8 *)&lbl_80248A80 + 0x10;
        temp_r26_2 = (u8 *)&lbl_802CFF30 + 0x166C;
        temp_r31 = (u8 *)&lbl_80248A80 + 0x50;
        temp_f31 = lbl_80388B70 * ((lbl_80388B6C - phi_f3) / lbl_80388B6C);
        M2C_FIELD(temp_r31, f32 *, 0x1C) = (f32) lbl_80388B74;
        M2C_FIELD(temp_r31, f32 *, 0x18) = (f32) lbl_80388B74;
        M2C_FIELD(temp_r31, f32 *, 0x24) = (f32) lbl_80388B78;
        M2C_FIELD(temp_r31, f32 *, 0x20) = (f32) lbl_80388B78;
        M2C_FIELD(temp_r31, f32 *, 0x30) = (f32) M2C_FIELD(&lbl_80248A80, f32 *, 0x10);
        M2C_FIELD(temp_r31, f32 *, 0x34) = (f32) M2C_FIELD(temp_r5, f32 *, 4);
        M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) M2C_FIELD(temp_r5, f32 *, 8);
        M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) *(temp_r26_2 + temp_r29);
        M2C_FIELD(&lbl_80248A80, f32 *, 0x50) = (f32) (temp_f28 + (temp_f30 + temp_f5));
        M2C_FIELD(temp_r31, f32 *, 4) = (f32) (temp_f27 + (temp_f29 + temp_f7));
        M2C_FIELD(temp_r31, s32 *, 0x44) = 0x100007FF;
        M2C_FIELD(temp_r31, s32 *, 0x40) = 0x02020304;
        fn_8016F89C((u32) temp_r31);
        M2C_FIELD(temp_r31, f32 *, 0x1C) = (f32) lbl_80388B7C;
        M2C_FIELD(temp_r31, f32 *, 0x18) = (f32) lbl_80388B7C;
        M2C_FIELD(temp_r31, f32 *, 0x24) = (f32) lbl_80388B80;
        M2C_FIELD(temp_r31, f32 *, 0x20) = (f32) lbl_80388B80;
        M2C_FIELD(temp_r31, f32 *, 0x30) = (f32) lbl_80388B84;
        M2C_FIELD(temp_r31, f32 *, 0x34) = (f32) lbl_80388B70;
        M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) lbl_80388B70;
        M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) (lbl_80388B88 * *(temp_r26_2 + temp_r29));
        M2C_FIELD(&lbl_80248A80, f32 *, 0x50) = (f32) (temp_f28 + (temp_f30 + *temp_r28));
        M2C_FIELD(temp_r31, f32 *, 4) = (f32) (temp_f27 + (temp_f29 + *temp_r27));
        M2C_FIELD(temp_r31, s32 *, 0x44) = 0x100007FC;
        M2C_FIELD(temp_r31, s32 *, 0x40) = 0x02020304;
        fn_8016F89C((u32) temp_r31);
        M2C_FIELD(temp_r31, f32 *, 0x24) = (f32) lbl_80388B68;
        M2C_FIELD(temp_r31, f32 *, 0x20) = (f32) lbl_80388B68;
        M2C_FIELD(temp_r31, f32 *, 0x30) = (f32) lbl_80388B38;
        M2C_FIELD(temp_r31, f32 *, 0x34) = (f32) lbl_80388B88;
        M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) lbl_80388B38;
        M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) (lbl_80388B70 * (temp_f31 * *(temp_r26_2 + temp_r29)));
        M2C_FIELD(&lbl_80248A80, f32 *, 0x50) = (f32) (temp_f28 + ((lbl_80388B70 * temp_f30) + *temp_r28));
        M2C_FIELD(temp_r31, f32 *, 4) = (f32) (temp_f27 + ((lbl_80388B70 * temp_f29) + *temp_r27));
        M2C_FIELD(temp_r31, s32 *, 0x44) = 0x100007FE;
        fn_8016F89C((u32) temp_r31);
        M2C_FIELD(temp_r31, f32 *, 0x24) = (f32) lbl_80388B5C;
        M2C_FIELD(temp_r31, f32 *, 0x20) = (f32) lbl_80388B5C;
        M2C_FIELD(temp_r31, f32 *, 0x30) = (f32) lbl_80388B8C;
        M2C_FIELD(temp_r31, f32 *, 0x34) = (f32) lbl_80388B5C;
        M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) lbl_80388B38;
        M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) (lbl_80388B5C * (temp_f31 * *(temp_r26_2 + temp_r29)));
        M2C_FIELD(&lbl_80248A80, f32 *, 0x50) = (f32) (temp_f28 + ((lbl_80388B90 * temp_f30) + *temp_r28));
        M2C_FIELD(temp_r31, f32 *, 4) = (f32) (temp_f27 + ((lbl_80388B90 * temp_f29) + *temp_r27));
        M2C_FIELD(temp_r31, s32 *, 0x44) = 0x100007FE;
        fn_8016F89C((u32) temp_r31);
        M2C_FIELD(temp_r31, f32 *, 0x24) = (f32) lbl_80388B68;
        M2C_FIELD(temp_r31, f32 *, 0x20) = (f32) lbl_80388B68;
        M2C_FIELD(temp_r31, f32 *, 0x30) = (f32) lbl_80388B38;
        M2C_FIELD(temp_r31, f32 *, 0x34) = (f32) lbl_80388B5C;
        M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) lbl_80388B70;
        M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) (temp_f31 * *(temp_r26_2 + temp_r29));
        M2C_FIELD(&lbl_80248A80, f32 *, 0x50) = (f32) (temp_f28 + ((lbl_80388B94 * temp_f30) + *temp_r28));
        M2C_FIELD(temp_r31, f32 *, 4) = (f32) (temp_f27 + ((lbl_80388B94 * temp_f29) + *temp_r27));
        M2C_FIELD(temp_r31, s32 *, 0x44) = 0x100007FD;
        fn_8016F89C((u32) temp_r31);
        M2C_FIELD(temp_r31, f32 *, 0x24) = (f32) lbl_80388B98;
        M2C_FIELD(temp_r31, f32 *, 0x20) = (f32) lbl_80388B98;
        M2C_FIELD(temp_r31, f32 *, 0x30) = (f32) lbl_80388B38;
        M2C_FIELD(temp_r31, f32 *, 0x34) = (f32) lbl_80388B5C;
        M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) lbl_80388B88;
        M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) (temp_f31 * *(temp_r26_2 + temp_r29));
        M2C_FIELD(&lbl_80248A80, f32 *, 0x50) = (f32) (temp_f28 + ((lbl_80388B9C * temp_f30) + *temp_r28));
        M2C_FIELD(temp_r31, f32 *, 4) = (f32) (temp_f27 + ((lbl_80388B9C * temp_f29) + *temp_r27));
        M2C_FIELD(temp_r31, s32 *, 0x44) = 0x100007FE;
        fn_8016F89C((u32) temp_r31);
        M2C_FIELD(temp_r31, f32 *, 0x24) = (f32) lbl_80388BA0;
        M2C_FIELD(temp_r31, f32 *, 0x20) = (f32) lbl_80388BA0;
        M2C_FIELD(temp_r31, f32 *, 0x30) = (f32) lbl_80388B88;
        M2C_FIELD(temp_r31, f32 *, 0x34) = (f32) lbl_80388B38;
        M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) lbl_80388B88;
        M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) (lbl_80388B68 * (temp_f31 * *(temp_r26_2 + temp_r29)));
        M2C_FIELD(&lbl_80248A80, f32 *, 0x50) = (f32) (temp_f28 + ((lbl_80388BA4 * temp_f30) + *temp_r28));
        M2C_FIELD(temp_r31, f32 *, 4) = (f32) (temp_f27 + ((lbl_80388BA4 * temp_f29) + *temp_r27));
        M2C_FIELD(temp_r31, s32 *, 0x44) = 0x100007FE;
        fn_8016F89C((u32) temp_r31);
        M2C_FIELD(temp_r31, f32 *, 0x24) = (f32) lbl_80388BA8;
        M2C_FIELD(temp_r31, f32 *, 0x20) = (f32) lbl_80388BA8;
        M2C_FIELD(temp_r31, f32 *, 0x30) = (f32) lbl_80388B88;
        M2C_FIELD(temp_r31, f32 *, 0x34) = (f32) lbl_80388B38;
        M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) lbl_80388B8C;
        M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) (lbl_80388B70 * (temp_f31 * *(temp_r26_2 + temp_r29)));
        M2C_FIELD(&lbl_80248A80, f32 *, 0x50) = (f32) (temp_f28 + ((lbl_80388BAC * temp_f30) + *temp_r28));
        M2C_FIELD(temp_r31, f32 *, 4) = (f32) (temp_f27 + ((lbl_80388BAC * temp_f29) + *temp_r27));
        M2C_FIELD(temp_r31, s32 *, 0x44) = 0x100007FC;
        fn_8016F89C((u32) temp_r31);
    }
}
