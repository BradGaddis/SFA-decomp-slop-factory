void fn_12_14FCC(u8 * __restrict arg0, void * __restrict arg1) {
    u16 s0;
    u8 *self = arg0;
    u8 sp_frame[104] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(u32* *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp20 (*(u32* *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(M2C_UNK *)(sp_frame + 0x8))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(u16 *)(sp_frame + 0x14))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))

    u32 *temp_r3;
    u32 *temp_r3_2;
    u8 temp_r0;
    u8 phi_r4;
    u8 phi_r4_2;

    M2C_FIELD(self, s16 *, 0x100) = 0x9000;
    if ((u16) M2C_FIELD(arg1, u16 *, 2) == 0x1E) {
        M2C_FIELD(self, s32 *, 0xA8) = 0x5E8;
        M2C_FIELD(self, s32 *, 0x20C) = 0x38;
    } else {
        u8 * self_b________________ = arg0;
        M2C_FIELD(self_b________________, s32 *, 0xA8) = 0x15D9;
        M2C_FIELD(self_b________________, s32 *, 0x20C) = 0x2D;
    }
    if ((u16) M2C_FIELD(arg1, u16 *, 2) == 0x1E) {
        u8 * self_b_______________ = arg0;
        fn_8001F4C0(self_b_______________, 0x1388);
    } else {
        u8 * self_b______________ = arg0;
        fn_8001F4C0(self_b______________, 0x1F40);
    }
    if ((u16) M2C_FIELD(arg1, u16 *, 2) == 0x15) {
        u8 * self_b_____________ = arg0;
        M2C_FIELD(self_b_____________, f32 *, 0x190) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
        M2C_FIELD(self_b_____________, f32 *, 0x194) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
        M2C_FIELD(self_b_____________, f32 *, 0x198) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
        M2C_FIELD(self_b_____________, f32 *, 0x194) = (f32) (M2C_FIELD(self_b_____________, f32 *, 0x194) + lbl_12_rodata_954);
        M2C_FIELD(self_b_____________, f32 *, 0x80) = (f32) (M2C_FIELD(self_b_____________, f32 *, 0x80) + M2C_FIELD(self_b_____________, f32 *, 0x190));
        M2C_FIELD(self_b_____________, f32 *, 0x84) = (f32) (M2C_FIELD(self_b_____________, f32 *, 0x84) + M2C_FIELD(self_b_____________, f32 *, 0x194));
        M2C_FIELD(self_b_____________, f32 *, 0x88) = (f32) (M2C_FIELD(self_b_____________, f32 *, 0x88) + M2C_FIELD(self_b_____________, f32 *, 0x198));
    } else {
        u8 * self_b____________ = arg0;
        M2C_FIELD(self_b____________, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
        M2C_FIELD(self_b____________, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
        M2C_FIELD(self_b____________, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    }
    M2C_FIELD(self, s32 *, 0x90) = (s32) M2C_FIELD(arg1, s32 *, 0x20);
    M2C_FIELD(self, s32 *, 0x94) = (s32) M2C_FIELD(arg1, s32 *, 0x24);
    M2C_FIELD(self, s32 *, 0x98) = (s32) M2C_FIELD(arg1, s32 *, 0x28);
    M2C_FIELD(self, f32 *, 0x1A0) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(self, f32 *, 0x1A4) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(self, f32 *, 0x1A8) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(self, f32 *, 0x1C4) = (f32) lbl_12_rodata_93C;
    M2C_FIELD(self, f32 *, 0x1C0) = (f32) lbl_12_rodata_93C;
    M2C_FIELD(self, f32 *, 0x1C8) = (f32) lbl_12_rodata_940;
    M2C_FIELD(self, u8 *, 0xAC) = 2U;
    fn_80123974((s32) (self + 0x120), (s32) (self + 0x90), (s32) M2C_FIELD(self, u8 *, 0xAC));
    if ((u16) M2C_FIELD(arg1, u16 *, 2) == 0x1E) {
        u8 * self_b___________ = arg0;
        M2C_FIELD(self_b___________, s32 *, 0x2F0) = 0;
    } else {
        u8 * self_b__________ = arg0;
        M2C_FIELD(self_b__________, s32 *, 0x2F0) = 0x10F;
    }
    M2C_FIELD(self, f32 *, 0x2F8) = (f32) lbl_12_rodata_944;
    M2C_FIELD(self, s32 *, 0x300) = 0;
    if ((u16) M2C_FIELD(arg1, u16 *, 2) == 0x1E) {
        u8 * self_b_________ = arg0;
        M2C_FIELD(self_b_________, s32 *, 0x30C) = 0x40;
    } else {
        u8 * self_b________ = arg0;
        M2C_FIELD(self_b________, s32 *, 0x30C) = 0x41;
    }
    fn_80106FBC(&arg_sp40);
    M2C_FIELD(self, f32 *, 0x1D0) = arg_sp40;
    M2C_FIELD(self, f32 *, 0x1D4) = arg_sp44;
    M2C_FIELD(self, f32 *, 0x1D8) = arg_sp48;
    M2C_FIELD(self, f32 *, 0x19C) = (f32) lbl_12_rodata_944;
    temp_r0 = M2C_FIELD(arg1, u8 *, 0x32);
    if (temp_r0) {
        u8 * self_b_______ = arg0;
        M2C_FIELD(self_b_______, s16 *, 0xE4) = (s16) (temp_r0 * 0x64);
    } else {
        u8 * self_b______ = arg0;
        M2C_FIELD(self_b______, s16 *, 0xE4) = 8;
    }
    M2C_FIELD(self, u8 *, 0x2DD) = (u8) (((u8) M2C_FIELD(arg1, u8 *, 0x30) >> 6U) & 3);
    if ((u8) M2C_FIELD(self, u8 *, 0x2DD) != 0) {
        u8 * self_b_____ = arg0;
        M2C_FIELD(self_b_____, u8 *, 0x2DE) = (u8) ((u16) M2C_FIELD(arg1, u8 *, 0x30) >> 4U);
        M2C_FIELD(self_b_____, u8 *, 0x2E0) = 0U;
        M2C_FIELD(self_b_____, f32 *, 0x2E4) = (f32) lbl_12_rodata_93C;
        M2C_FIELD(self_b_____, void **, 0x2E8) = (void *) (fn_80108CD8((s32) M2C_FIELD(self_b_____, u8 *, 0x2DE), (s32) M2C_FIELD(self_b_____, u8 *, 0x2E0)));
        M2C_FIELD(self_b_____, s8 *, 0x2DF) = fn_80108DA4((s32) M2C_FIELD(self_b_____, u8 *, 0x2DE));
        if ((s32) M2C_FIELD(self_b_____, u8 *, 0x2DE) != 0x2D) {
            M2C_FIELD(self_b_____, s32 *, 0x2EC) = 0;
            M2C_FIELD(self_b_____, void **, 0x154) = (void *) ((u8 *)&lbl_12_data_608 + 8);
            M2C_FIELD(self_b_____, s32 *, 0x2F4) = (s32) M2C_FIELD(&lbl_12_data_608, s32 *, 0x120);
        } else {
            M2C_FIELD(self_b_____, s32 *, 0x2EC) = 1;
            M2C_FIELD(self_b_____, void **, 0x154) = (void *) ((u8 *)&lbl_12_data_608 + 0x124);
            M2C_FIELD(self_b_____, s32 *, 0x2F4) = (s32) M2C_FIELD(&lbl_12_data_608, s32 *, 0x23C);
        }
        if ((void *) M2C_FIELD(self_b_____, void **, 0x2E8) == NULL) {
            fn_8003CFD0((u32) &lbl_802B2900, (u32) self_b_____);
            return;
        }
        goto block_24;
    }
block_24:
    arg_sp30 = M2C_FIELD(&lbl_12_rodata_934, s32 *, 0);
    arg_sp34 = M2C_FIELD(&lbl_12_rodata_934, u16 *, 4);
    temp_r3 = M2C_FIELD(self, u32 **, 0x28C);
    phi_r4 = 0U;
    if ((temp_r3 != NULL) && ((u32) *temp_r3 == (u32) M2C_FIELD(self, u32 *, 0x290))) {
        phi_r4 = 1U;
    }
    if ((!phi_r4)) {
        u8 * self_b____ = arg0;
        fn_800D335C((u32) &arg_sp28, (u32) (self_b____ + 0x28C), (u32) self_b____, 0x11CU, 0U, (u32) &arg_sp30, 0U, 1U, lbl_12_rodata_958);
        arg_sp20 = M2C_FIELD(self_b____, u32 **, 0x28C);
        arg_sp24 = M2C_FIELD(self_b____, u32 *, 0x290);
        fn_800D2D78(&arg_sp20, (s32) (self_b____ + 0x2B0));
    }
    temp_r3_2 = M2C_FIELD(self, u32 **, 0x294);
    phi_r4_2 = 0U;
    if ((temp_r3_2 != NULL) && ((u32) *temp_r3_2 == (u32) M2C_FIELD(self, u32 *, 0x298))) {
        phi_r4_2 = 1U;
    }
    if (!phi_r4_2) {
        u8 * self_b___ = arg0;
        fn_800D335C((u32) &arg_sp18, (u32) (self_b___ + 0x294), (u32) self_b___, 0x11CU, 0U, (u32) &arg_sp30, 0U, 1U, lbl_12_rodata_958);
        arg_sp10 = M2C_FIELD(self_b___, u32 **, 0x294);
        arg_sp14 = M2C_FIELD(self_b___, u32 *, 0x298);
        fn_800D2D78(&arg_sp10, (s32) (self_b___ + 0x2C0));
    }
    if ((u16) M2C_FIELD(arg1, u16 *, 2) == 0x15) {
        u8 * self_b__ = arg0;
        fn_80094AB0(M2C_FIELD(self_b__, s32 *, 0x150), 0xE, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    } else {
        u8 * self_b_ = arg0;
        fn_80094AB0(M2C_FIELD(self_b_, s32 *, 0x150), 1, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    }
    if ((u16) M2C_FIELD(arg1, u16 *, 2) == 0x15) {
        u8 * self_b = arg0;
        M2C_FIELD(self_b, s32 *, 0x284) = 0x11F;
        M2C_FIELD(self_b, f32 *, 0x288) = (f32) lbl_12_rodata_95C;
        return;
    }
    M2C_FIELD(self, s32 *, 0x284) = 0x9E;
    M2C_FIELD(self, f32 *, 0x288) = (f32) lbl_12_rodata_960;
}
