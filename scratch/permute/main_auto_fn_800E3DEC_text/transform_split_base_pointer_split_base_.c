void fn_800E3DEC(u8 * __restrict obj) {
    u8 *self = obj;
    Pair l3;
    Pair l2;
    Pair l1;
    Pair pair;
    u8 *base = lbl_80213D60;
    s32 z = 0;

    pair.a = z;
    if (z != 0) {
        pair.b = 0;
    } else {
        pair.b = -1;
    }
    *(f32 *)(self + 0x3c) = *(f32 *)(self + 0x3c) - lbl_80385B08;
    if (*(f32 *)(self + 0x3c) < lbl_803895A8) {
        *(f32 *)(self + 0x3c) = *(f32 *)(self + 0x3c) + lbl_803895E8;
        fn_800D335C(&l1, &pair, 0, 0x177, 0, 0, 0, 1, lbl_803895EC);
        l2 = pair;
        fn_800D1780(&l2, 0xdc, 0xef, 0xd4, 0x55, -1);
        l3 = pair;
        fn_800D1B50(&l3, 3, base + 0xffc, base + 0x1020, 0);
    }
    *(f32 *)(self + 0x40) = *(f32 *)(self + 0x40) - lbl_80385B08;
    if (*(f32 *)(self + 0x40) < lbl_803895A8) {
        u8 * base_b = lbl_80213D60;
        *(f32 *)(self + 0x40) = *(f32 *)(self + 0x40) + lbl_803895F0;
        fn_800D335C(&l1, &pair, 0, 0x177, 0, 0, 0, 1, lbl_803895F4);
        l2 = pair;
        fn_800D1780(&l2, 0xdc, 0xef, 0xd4, 0x55, -1);
        l3 = pair;
        fn_800D1B50(&l3, 4, base_b + 0x1034, base_b + 0x1064, 0);
    }
}
