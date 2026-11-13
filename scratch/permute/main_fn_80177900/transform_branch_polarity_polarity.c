#include "types.h"

extern s32 lbl_80385938;
extern u32 lbl_8038593C;
extern u32 lbl_80385940;
extern u32 lbl_80385944;
extern u32 lbl_80385948;
extern u32 lbl_8038594C;
extern s32 lbl_80385950;
extern s32 lbl_80385954;
extern s32 lbl_80385958;
extern s32 lbl_8038595C;
extern s32 lbl_80385960;
extern s32 lbl_80385964;
extern s32 lbl_80385968;
extern s32 lbl_80386A68;
extern u32 lbl_80386A6C;
extern s32 lbl_80386A70;
extern s32 lbl_80386A74;
extern s32 lbl_80386A78;
extern s32 lbl_80386A7C;
extern s32 lbl_80386A80;
extern s32 lbl_80386A84;
extern s32 lbl_80386A88;
extern s32 lbl_80386A8C;
extern s32 lbl_80386A90;
extern s32 lbl_80386A94;
extern s32 lbl_80386A98;
extern const f32 lbl_8038AE10;

u32 fn_80177900(u32 arg0) {
    u32 sp8;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 var_r3;

    sp8 = M2C_ERROR(/* Read from unset register $r4 */);
    if ((s32) arg0 == 0x8000000B) {
        goto block_67;
    }
    if ((s32) arg0 >= 0x8000000B) {
        goto block_16;
    }
    if ((s32) arg0 == 0x80000005) {
        goto block_43;
    }
    if ((s32) arg0 >= 0x80000005) {
        goto block_10;
    }
    if ((s32) arg0 == 0x80000002) {
        goto block_39;
    }
    if ((s32) arg0 >= 0x80000002) {
        goto block_8;
    }
    if ((s32) arg0 >= 0x80000001) {
        goto block_32;
    }
    return arg0;
block_8:
    if ((s32) arg0 >= 0x80000004) {
        goto block_41;
    }
    goto block_40;
block_10:
    if ((s32) arg0 == 0x80000008) {
        goto block_73;
    }
    if ((s32) arg0 >= 0x80000008) {
        goto block_14;
    }
    if ((s32) arg0 >= 0x80000007) {
        goto block_70;
    }
    goto block_65;
block_14:
    if ((s32) arg0 >= 0x8000000A) {
        goto block_66;
    }
    goto block_54;
block_16:
    if ((s32) arg0 == 2) {
        goto block_31;
    }
    if ((s32) arg0 >= 2) {
        goto block_24;
    }
    if ((s32) arg0 == 0x8000000E) {
        goto block_77;
    }
    if ((s32) arg0 >= 0x8000000E) {
        goto block_22;
    }
    if ((s32) arg0 >= 0x8000000D) {
        goto block_42;
    }
    goto block_76;
block_22:
    if ((s32) arg0 >= 1) {
        goto block_30;
    }
    return arg0;
block_24:
    if ((s32) arg0 == 0x10001) {
        goto block_37;
    }
    if ((s32) arg0 >= 0x10001) {
        goto block_28;
    }
    if ((s32) arg0 >= 4) {
        goto block_78;
    }
    goto block_33;
block_28:
    if ((s32) arg0 >= 0x10003) {
        goto block_78;
    }
    goto block_38;
block_30:
    lbl_80385938 = M2C_ERROR(/* Read from unset register $r4 */);
    return arg0;
block_31:
    lbl_80386A68 = M2C_ERROR(/* Read from unset register $r4 */);
    return arg0;
block_32:
    temp_r0 = M2C_ERROR(/* Read from unset register $r4 */) != 0;
    sp8 = temp_r0;
    lbl_80386A6C = temp_r0;
    return arg0;
block_33:
    var_r3 = M2C_ERROR(/* Read from unset register $r4 */) != 0;
    sp8 = var_r3;
    if ((u32) lbl_8038593C != 0) {
        goto block_36;
    }
    if (!(var_r3 == 0)) {
        return arg0;
    }
        goto block_36;
        }
        var_r3 = fn_80169B0C((s32) var_r3);
        block_36:
        lbl_8038593C = sp8;
        return var_r3;
        block_37:
        lbl_80386A70 = M2C_ERROR(/* Read from unset register $r4 */);
        goto block_53;
        block_38:
        lbl_80386A74 = M2C_ERROR(/* Read from unset register $r4 */);
        goto block_62;
        block_39:
        temp_r0_2 = M2C_ERROR(/* Read from unset register $r4 */) != 0;
        sp8 = temp_r0_2;
        lbl_80385940 = temp_r0_2;
        return arg0;
        block_40:
        temp_r0_3 = M2C_ERROR(/* Read from unset register $r4 */) != 0;
        sp8 = temp_r0_3;
        lbl_80385944 = temp_r0_3;
        goto block_64;
        block_41:
        temp_r0_4 = M2C_ERROR(/* Read from unset register $r4 */) != 0;
        sp8 = temp_r0_4;
        lbl_80385948 = temp_r0_4;
        return arg0;
        block_42:
        temp_r0_5 = M2C_ERROR(/* Read from unset register $r4 */) != 0;
        sp8 = temp_r0_5;
        lbl_8038594C = temp_r0_5;
        return arg0;
        block_43:
        lbl_80386A78 = M2C_ERROR(/* Read from unset register $r4 */);
        if ((s32) M2C_ERROR(/* Read from unset register $r4 */) == 2) {
        goto block_51;
        }
        if ((s32) M2C_ERROR(/* Read from unset register $r4 */) >= 2) {
        goto block_48;
        }
        if ((s32) M2C_ERROR(/* Read from unset register $r4 */) == 0) {
        goto block_53;
        }
        if ((s32) M2C_ERROR(/* Read from unset register $r4 */) >= 0) {
        goto block_50;
block_48:
    if ((s32) M2C_ERROR(/* Read from unset register $r4 */) >= 4) {
        goto block_53;
    }
    goto block_52;
block_50:
    lbl_80386A7C = 1;
    return arg0;
block_51:
    lbl_80386A7C = 2;
    return arg0;
block_52:
    lbl_80386A7C = 3;
    return arg0;
block_53:
    lbl_80386A7C = 0;
    return arg0;
block_54:
    lbl_80386A80 = M2C_ERROR(/* Read from unset register $r4 */);
    if ((s32) M2C_ERROR(/* Read from unset register $r4 */) == 2) {
    return arg0;
    }
    if ((s32) M2C_ERROR(/* Read from unset register $r4 */) >= 2) {
        goto block_59;
    }
    if ((s32) M2C_ERROR(/* Read from unset register $r4 */) == 0) {
    return arg0;
    }
    if ((s32) M2C_ERROR(/* Read from unset register $r4 */) >= 0) {
        goto block_61;
    }
    return arg0;
block_59:
    if ((s32) M2C_ERROR(/* Read from unset register $r4 */) >= 4) {
        goto block_78;
    }
    goto block_63;
block_61:
    lbl_80385950 = 0;
    return arg0;
block_62:
    lbl_80385950 = 0x80000;
    return arg0;
block_63:
    lbl_80385950 = 0x100000;
    return arg0;
block_64:
    lbl_80385950 = -1;
    return arg0;
block_65:
    lbl_80386A84 = M2C_ERROR(/* Read from unset register $r4 */);
    lbl_80386A88 = (M2C_ERROR(/* Read from unset register $r4 */) << 9) & 0x1FE00;
    return arg0;
block_66:
    lbl_80386A8C = M2C_ERROR(/* Read from unset register $r4 */);
    lbl_80386A90 = (s32) (lbl_8038AE10 * (*( f32 *)(void *)&(sp8)));
    return arg0;
block_67:
    lbl_80385954 = M2C_ERROR(/* Read from unset register $r4 */);
    if ((u32) (M2C_ERROR(/* Read from unset register $r4 */) + 0x10000) == 0xFFFF) {
        goto block_69;
    }
    lbl_80385958 = (s32) (u8) M2C_ERROR(/* Read from unset register $r4 */);
    return arg0;
block_69:
    lbl_80385958 = -1;
    return arg0;
block_70:
    lbl_8038595C = M2C_ERROR(/* Read from unset register $r4 */);
    if ((u32) (M2C_ERROR(/* Read from unset register $r4 */) + 0x10000) == 0xFFFF) {
        goto block_72;
    }
    lbl_80385960 = (M2C_ERROR(/* Read from unset register $r4 */) << 8) & 0xFF00;
    return arg0;
block_72:
    lbl_80385960 = -1;
    return arg0;
block_73:
    lbl_80385964 = M2C_ERROR(/* Read from unset register $r4 */);
    if ((u32) (M2C_ERROR(/* Read from unset register $r4 */) + 0x10000) == 0xFFFF) {
        goto block_75;
    }
    lbl_80385968 = (M2C_ERROR(/* Read from unset register $r4 */) << 5) & 0x1FE0;
    return arg0;
block_75:
    lbl_80385968 = -1;
    return arg0;
block_76:
    lbl_80386A94 = M2C_ERROR(/* Read from unset register $r4 */);
    return arg0;
block_77:
    lbl_80386A98 = M2C_ERROR(/* Read from unset register $r4 */);
block_78:
    return arg0;
}
