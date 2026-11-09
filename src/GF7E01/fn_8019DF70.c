typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

u32 fn_8019DF70(u16 *param_1, s32 param_2, u16 *param_3, u16 *param_4)
{
    s32 state;
    u8 b;

    if (param_2 < 0x14) {
        state = -1;
    } else if (*param_1 != 0x8000) {
        state = -2;
    } else if (*(s16 *)(param_1 + 1) < 0x10) {
        state = -1;
    } else {
        b = *((u8 *)param_1 + 0x12);
        state = 0;
    }
    if (state != 0) {
        return 0xffffffff;
    }
    if (b >= 4) {
        if (param_2 < 0x20) {
            return 0xffffffff;
        }
        if (*param_1 != 0x8000) {
            return 0xfffffffe;
        }
        if (*(s16 *)(param_1 + 1) < 0x1c) {
            return 0xffffffff;
        }
        param_3[0] = param_1[0xc];
        param_4[0] = param_1[0xd];
        param_3[1] = param_1[0xe];
        param_4[1] = param_1[0xf];
    } else {
        param_4[1] = 0;
        param_3[1] = 0;
        param_4[0] = 0;
        param_3[0] = 0;
    }
    return 0;
}
