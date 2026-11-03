#include "types.h"

extern void fn_8016F308(u8 *, s32);
extern void fn_80184810(s32, s32 *);
extern void fn_801849A4(s32, s32, s32, s32, s32, s32, s32);
extern void fn_80184FD0(s32, s32, s32, s32, u8, u8, u8);
extern void fn_8018507C(s32, s32, s32);
extern void fn_80185370(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void fn_801855BC(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void fn_80185EA8(s32, s32, s32, s32, s32);
extern void fn_801861BC(s32, s32, s32, s32, s32);
extern void fn_8018916C(s32);
extern s32 lbl_80385940;
extern s32 lbl_80385944;
extern s32 lbl_80385948;
extern u32 lbl_80386A6C;

void fn_80172EF8(s32 arg0, u32 arg1, s32 arg2, s32 arg3, u32 arg4) {
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } col;
    s32 sp1C;
    s32 sp18;
    s32 var_r5;
    s32 var_r4;
    s32 temp_r31;
    u32 var_r30;

    var_r30 = (arg3 == 0x27) & 255U;
    if (arg4 != 0U) {
        if (arg1 & 4) {
            fn_8016F308((u8 *)&col, arg2);
            if (!(arg1 & 0x0F000000)) {
                fn_801855BC(arg0, 7, 7, 7, 5, 0, 0, 0, 1, 0, 0, 0);
            } else if (arg0 == 0) {
                fn_801855BC(arg0, 7, 4, 5, 7, 0, 0, 0, 1, 0, 0, 0);
            } else {
                fn_801855BC(arg0, 7, 0, 5, 7, 0, 0, 0, 1, 0, 0, 0);
            }
        } else {
            col.r = col.g = col.b = col.a = 0xFF;
            if (!(arg1 & 0x0F000000)) {
                fn_801855BC(arg0, 7, 7, 7, 5, 0, 0, 0, 1, 0, 0, 0);
            } else if (arg0 == 0) {
                fn_801855BC(arg0, 7, 7, 7, 4, 0, 0, 0, 1, 0, 0, 0);
            } else {
                fn_801855BC(arg0, 7, 7, 7, 0, 0, 0, 0, 1, 0, 0, 0);
            }
        }
        sp1C = *(s32 *)&col;
        fn_80184810(4, &sp1C);
    } else if (arg1 & 4) {
        fn_801849A4(4, 0, 0, 1, 0, 0, 2);
        if (arg0 == 0) {
            fn_801855BC(arg0, 7, 4, 5, 7, 0, 0, 0, 1, 0, 0, 0);
        } else {
            fn_801855BC(arg0, 7, 0, 5, 7, 0, 0, 0, 1, 0, 0, 0);
        }
    } else {
        fn_801849A4(4, 0, 0, 0, 0, 0, 2);
        col.r = col.g = col.b = col.a = 0xFF;
        sp18 = *(s32 *)&col;
        fn_80184810(4, &sp18);
        if (!(arg1 & 0x0F000000)) {
            fn_801855BC(arg0, 7, 7, 7, 5, 0, 0, 0, 1, 0, 0, 0);
        } else if (arg0 == 0) {
            fn_801855BC(arg0, 7, 7, 7, 4, 0, 0, 0, 1, 0, 0, 0);
        } else {
            fn_801855BC(arg0, 7, 7, 7, 0, 0, 0, 0, 1, 0, 0, 0);
        }
    }
    temp_r31 = arg1 & 0x0F000000;
    switch (temp_r31) {
    case 0x1000000:
        fn_80184FD0(1, 4, 5, 0xF, (u8)lbl_80385940, (u8)lbl_80385944, (u8)lbl_80385948);
        break;
    case 0x2000000:
        fn_80184FD0(1, 4, 1, 0xF, (u8)lbl_80385940, (u8)lbl_80385944, (u8)lbl_80385948);
        break;
    case 0x3000000:
        if (var_r30 != 0) {
            fn_80185370(arg0, 0xF, 0xA, 0xB, 0xF, 0, 0, 0, 1, 0);
        } else if (arg0 == 0) {
            fn_80185370(arg0, 0xF, 8, 0xB, 0xF, 0, 0, 0, 1, 0);
        } else {
            fn_80185370(arg0, 0xF, 0, 0xB, 0xF, 0, 0, 0, 1, 0);
        }
        var_r30 = 0;
        fn_80184FD0(3, 0, 0, 0xF, (u8)lbl_80385940, (u8)lbl_80385944, (u8)lbl_80385948);
        break;
    case 0x4000000:
        fn_80184FD0(1, 0, 4, 0xF, (u8)lbl_80385940, (u8)lbl_80385944, (u8)lbl_80385948);
        break;
    case 0x5000000:
        fn_80184FD0(1, 6, 7, 0xF, (u8)lbl_80385940, (u8)lbl_80385944, (u8)lbl_80385948);
        break;
    case 0x6000000:
        fn_80184FD0(1, 6, 1, 0xF, (u8)lbl_80385940, (u8)lbl_80385944, (u8)lbl_80385948);
        break;
    case 0x7000000:
        if (arg0 == 0) {
            fn_80185370(arg0, 0xF, 8, 0xB, 0xF, 0, 0, 0, 1, 0);
        } else {
            fn_80185370(arg0, 0xF, 0, 0xB, 0xF, 0, 0, 0, 1, 0);
        }
        fn_80184FD0(3, 0, 0, 0xF, (u8)lbl_80385940, (u8)lbl_80385944, (u8)lbl_80385948);
        break;
    case 0x8000000:
        fn_80184FD0(1, 6, 0, 0xF, (u8)lbl_80385940, (u8)lbl_80385944, (u8)lbl_80385948);
        break;
    case 0xF000000:
        fn_80185EA8(1, 0, 1, 2, 1);
        if (arg0 == 0) {
            fn_801855BC(arg0, 4, 7, 5, 7, 0xE, 0, 0, 1, 0, 0, 1);
        } else {
            fn_801855BC(arg0, 0, 7, 5, 7, 0xE, 0, 0, 1, 0, 0, 1);
        }
        fn_80184FD0(1, 0, 5, 0xF, (u8)lbl_80385940, (u8)lbl_80385944, (u8)lbl_80385948);
        break;
    default:
        var_r30 = 0;
        fn_80184FD0(0, 0, 0, 0xF, (u8)lbl_80385940, (u8)lbl_80385944, (u8)lbl_80385948);
        break;
    }
    if (var_r30 != 0) {
        fn_80185370(arg0, 0xF, 0xF, 0xF, 0xA, 0, 0, 0, 1, 0);
    }
    if ((u32)temp_r31 != 0U) {
        if (arg1 & 0x80) {
            fn_801861BC(6, 0xFF, 0, 7, 0);
            fn_8018916C(0);
        } else if (arg1 & 0x40) {
            fn_801861BC(4, 0, 0, 7, 0);
            fn_8018916C(0);
        } else {
            fn_801861BC(7, 0, 0, 7, 0);
            fn_8018916C(1);
        }
    } else {
        fn_801861BC(7, 0, 0, 7, 0);
        fn_8018916C(1);
    }
    if ((lbl_80386A6C != 0U) || (arg1 & 0x20000)) {
        fn_8018507C(0, 0, 0);
        return;
    }
    var_r5 = (arg1 & 0x100) ? 0 : 1;
    fn_8018507C(1, (arg1 & 0x200) ? 7 : ((arg1 & 0x4000) ? 6 : 3), var_r5);
}
