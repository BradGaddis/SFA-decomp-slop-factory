typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
#define NULL 0

typedef struct {
    u32 unk0;
    u32 unk4;
} _fn_800D1E94_arg0;

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 pad08[0x48 - 0x8];
    u8 unk48;
} _fn_800D1E94_ptr;

void fn_800D1E94(_fn_800D1E94_arg0 *arg0, s8 arg1) {
    _fn_800D1E94_ptr *var_r7;
    u8 var_r6;
    u8 var_r6_2;

    var_r7 = (_fn_800D1E94_ptr *)arg0->unk0;
    var_r6 = 0;
    if ((var_r7 != NULL) && ((u32)var_r7->unk0 == (u32)arg0->unk4)) {
        var_r6 = 1;
    }
    if (var_r6 != 0) {
        var_r6_2 = 0;
        if ((var_r7 != NULL) && ((u32)var_r7->unk0 == (u32)arg0->unk4)) {
            var_r6_2 = 1;
        }
        switch (var_r6_2) {
        case 0:
            var_r7 = NULL;
            break;
        default:
            break;
        }
        var_r7->unk48 = arg1;
    }
}

typedef struct {
    u32 unk0;
    u32 unk4;
} _fn_800D1EF8_arg0;

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 pad08[0x49 - 0x8];
    u8 unk49;
} _fn_800D1EF8_ptr;

void fn_800D1EF8(_fn_800D1EF8_arg0 *arg0, s8 arg1) {
    _fn_800D1EF8_ptr *var_r7;
    u8 var_r6;
    u8 var_r6_2;

    var_r7 = (_fn_800D1EF8_ptr *)arg0->unk0;
    var_r6 = 0;
    if ((var_r7 != NULL) && ((u32)var_r7->unk0 == (u32)arg0->unk4)) {
        var_r6 = 1;
    }
    if (var_r6 != 0) {
        var_r6_2 = 0;
        if ((var_r7 != NULL) && ((u32)var_r7->unk0 == (u32)arg0->unk4)) {
            var_r6_2 = 1;
        }
        switch (var_r6_2) {
        case 0:
            var_r7 = NULL;
            break;
        default:
            break;
        }
        var_r7->unk49 = arg1;
    }
}

typedef struct {
    u32 unk0;
    u32 unk4;
} _fn_800D1F5C_arg0;

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 pad08[0x47 - 0x8];
    u8 unk47;
} _fn_800D1F5C_ptr;

void fn_800D1F5C(_fn_800D1F5C_arg0 *arg0, u32 arg1) {
    _fn_800D1F5C_ptr *var_r7;
    u8 var_r6;
    u8 var_r6_2;

    var_r7 = (_fn_800D1F5C_ptr *)arg0->unk0;
    var_r6 = 0;
    if ((var_r7 != NULL) && ((u32)var_r7->unk0 == (u32)arg0->unk4)) {
        var_r6 = 1;
    }
    if (var_r6 != 0) {
        var_r6_2 = 0;
        if ((var_r7 != NULL) && ((u32)var_r7->unk0 == (u32)arg0->unk4)) {
            var_r6_2 = 1;
        }
        switch (var_r6_2) {
        case 0:
            var_r7 = NULL;
            break;
        default:
            break;
        }
        if (arg1 != 0) {
            var_r7->unk47 = (u8)(var_r7->unk47 | 0x10);
            return;
        }
        var_r7->unk47 = (u8)(var_r7->unk47 & 0xFFFFFFEF);
    }
}

typedef struct {
    u32 unk0;
    u32 unk4;
} _fn_800D1FE0_arg0;

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 pad08[0x4D - 0x8];
    u8 unk4D;
} _fn_800D1FE0_ptr;

void fn_800D1FE0(_fn_800D1FE0_arg0 *arg0, s8 arg1) {
    _fn_800D1FE0_ptr *var_r7;
    u8 var_r6;
    u8 var_r6_2;

    var_r7 = (_fn_800D1FE0_ptr *)arg0->unk0;
    var_r6 = 0;
    if ((var_r7 != NULL) && ((u32)var_r7->unk0 == (u32)arg0->unk4)) {
        var_r6 = 1;
    }
    if (var_r6 != 0) {
        var_r6_2 = 0;
        if ((var_r7 != NULL) && ((u32)var_r7->unk0 == (u32)arg0->unk4)) {
            var_r6_2 = 1;
        }
        switch (var_r6_2) {
        case 0:
            var_r7 = NULL;
            break;
        default:
            break;
        }
        var_r7->unk4D = arg1;
    }
}

typedef struct {
    u32 unk0;
    u32 unk4;
} _fn_800D2044_arg0;

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 pad08[0x44 - 0x8];
    u16 unk44;
} _fn_800D2044_ptr;

void fn_800D2044(_fn_800D2044_arg0 *arg0, u32 arg1) {
    _fn_800D2044_ptr *var_r7;
    u8 var_r6;
    u8 var_r6_2;

    var_r7 = (_fn_800D2044_ptr *)arg0->unk0;
    var_r6 = 0;
    if ((var_r7 != NULL) && ((u32)var_r7->unk0 == (u32)arg0->unk4)) {
        var_r6 = 1;
    }
    if (var_r6 != 0) {
        var_r6_2 = 0;
        if ((var_r7 != NULL) && ((u32)var_r7->unk0 == (u32)arg0->unk4)) {
            var_r6_2 = 1;
        }
        switch (var_r6_2) {
        case 0:
            var_r7 = NULL;
            break;
        default:
            break;
        }
        if (arg1 != 0) {
            var_r7->unk44 = (u16)(var_r7->unk44 | 0x20);
            return;
        }
        var_r7->unk44 = (u16)(var_r7->unk44 & 0xFFFFFFDF);
    }
}

typedef struct {
    u32 unk0;
    u32 unk4;
} _fn_800D20C8_arg0;

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 pad08[0x44 - 0x8];
    u16 unk44;
} _fn_800D20C8_ptr;

void fn_800D20C8(_fn_800D20C8_arg0 *arg0, u32 arg1) {
    _fn_800D20C8_ptr *var_r7;
    u8 var_r6;
    u8 var_r6_2;

    var_r7 = (_fn_800D20C8_ptr *)arg0->unk0;
    var_r6 = 0;
    if ((var_r7 != NULL) && ((u32)var_r7->unk0 == (u32)arg0->unk4)) {
        var_r6 = 1;
    }
    if (var_r6 != 0) {
        var_r6_2 = 0;
        if ((var_r7 != NULL) && ((u32)var_r7->unk0 == (u32)arg0->unk4)) {
            var_r6_2 = 1;
        }
        switch (var_r6_2) {
        case 0:
            var_r7 = NULL;
            break;
        default:
            break;
        }
        if (arg1 != 0) {
            var_r7->unk44 = (u16)(var_r7->unk44 | 8);
            return;
        }
        var_r7->unk44 = (u16)(var_r7->unk44 & 0xFFFFFFF7);
    }
}
