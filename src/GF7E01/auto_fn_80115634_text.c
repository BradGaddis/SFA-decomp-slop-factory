#include "types.h"

u32 fn_8001FE20(u32, u32, u32);
u32 fn_80125270(u32, u32);
u32 fn_80124E20(u32, u32);
u32 fn_80125138(u32, u32);
u32 fn_80124CDC(u32, u32);
u32 fn_80124904(u32, u32);

u32 fn_80115634(u32 arg0, u32 arg1) {
    u16 temp_r0;
    u32 var_r3;

    M2C_FIELD(arg1, u32 *, 4) = 0U;
    temp_r0 = M2C_FIELD(arg1, u16 *, 2);
    switch ((s32) temp_r0) {
    case 0x0:
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x5:
    case 0x6:
    case 0x7:
    case 0x8:
    case 0x9:
    case 0xa:
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf:
    case 0x10:
    case 0x12:
    case 0x13:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x1b:
    case 0x1c:
    case 0x1d:
    case 0x1e:
    case 0x1f:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x27:
    case 0x28:
        M2C_FIELD(arg1, u32 *, 4) = fn_8001FE20((u32) temp_r0, arg0, arg1);
        break;
    case 0x2c:
    case 0x2d:
    case 0x2e:
    case 0x2f:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
        M2C_FIELD(arg1, u32 *, 4) = fn_80125270(arg0, arg1);
        break;
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3a:
        M2C_FIELD(arg1, u32 *, 4) = fn_80124E20(arg0, arg1);
        break;
    case 0x3B:
        M2C_FIELD(arg1, u32 *, 4) = fn_80125138(arg0, arg1);
        break;
    case 0x3C:
        M2C_FIELD(arg1, u32 *, 4) = fn_80124CDC(arg0, arg1);
        break;
    case 0x3D:
        M2C_FIELD(arg1, u32 *, 4) = fn_80124904(arg0, arg1);
        break;
    case 0x4:
    case 0x11:
    case 0x14:
    case 0x25:
    case 0x26:
    case 0x29:
    case 0x2a:
    case 0x2b:
    default:
        return var_r3;
    }
    var_r3 = M2C_FIELD(arg1, u32 *, 4);
    if (var_r3 != 0) {
        M2C_FIELD(arg1, s32 *, 8) = (s32) M2C_FIELD(var_r3, s32 *, 0);
        M2C_FIELD(arg1, u16 *, 0) = (u16) (M2C_FIELD(arg1, u16 *, 0) | 0x4000);
        var_r3 = M2C_FIELD(arg1, u32 *, 4);
        M2C_FIELD(var_r3, s8 *, 0xFE) = 0;
    }
    return var_r3;
}
