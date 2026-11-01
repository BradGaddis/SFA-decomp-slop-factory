typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct {
    f32 f[16];
} Mat16;

extern f32 lbl_8021D1E0[];
extern s32 lbl_80299728[];
extern u16 lbl_80299718[];

void fn_80015884(f32 *out, const f32 *v, const f32 (*m)[4]) {
    int j;
    f32 x = v[0], y = v[1], z = v[2];
    for (j = 0; j < 3; j++) {
        out[j] = x * m[0][j] + y * m[1][j] + z * m[2][j] + m[3][j];
    }
}

void fn_80015900(f32 (*out)[4], const f32 (*in)[4]) {
    int i;
    f32 x, y, z;

    for (i = 0; i < 3; i++) {
        out[i][0] = in[0][i];
        out[i][1] = in[1][i];
        out[i][2] = in[2][i];
        out[i][3] = 0.0f;
    }
    x = -in[3][0];
    y = -in[3][1];
    z = -in[3][2];
    for (i = 0; i < 3; i++) {
        out[3][i] = x * in[i][0] + y * in[i][1] + z * in[i][2];
    }
    out[3][3] = 1.0f;
}

void fn_800159AC(Mat16 *out, const Mat16 *in) {
    out->f[0] = in->f[0];
    out->f[1] = in->f[1];
    out->f[2] = in->f[2];
    out->f[3] = in->f[3];
    out->f[4] = in->f[4];
    out->f[5] = in->f[5];
    out->f[6] = in->f[6];
    out->f[7] = in->f[7];
    out->f[8] = in->f[8];
    out->f[9] = in->f[9];
    out->f[10] = in->f[10];
    out->f[11] = in->f[11];
    out->f[12] = in->f[12];
    out->f[13] = in->f[13];
    out->f[14] = in->f[14];
    out->f[15] = in->f[15];
}

void fn_80015A30(Mat16 *out) {
    out->f[0] = lbl_8021D1E0[0];
    out->f[1] = lbl_8021D1E0[1];
    out->f[2] = lbl_8021D1E0[2];
    out->f[3] = lbl_8021D1E0[3];
    out->f[4] = lbl_8021D1E0[4];
    out->f[5] = lbl_8021D1E0[5];
    out->f[6] = lbl_8021D1E0[6];
    out->f[7] = lbl_8021D1E0[7];
    out->f[8] = lbl_8021D1E0[8];
    out->f[9] = lbl_8021D1E0[9];
    out->f[10] = lbl_8021D1E0[10];
    out->f[11] = lbl_8021D1E0[11];
    out->f[12] = lbl_8021D1E0[12];
    out->f[13] = lbl_8021D1E0[13];
    out->f[14] = lbl_8021D1E0[14];
    out->f[15] = lbl_8021D1E0[15];
}

s32 fn_80015AB8(s32 idx) {
    lbl_80299728[idx] = lbl_80299728[idx] * 0x41c64e6d + 12345;
    return (lbl_80299728[idx] >> 13) & 0xffff;
}

void fn_80015AE8(s32 idx, s32 val) {
    lbl_80299728[idx] = val;
}

s32 fn_80015AFC(s32 idx) {
    lbl_80299718[idx] = lbl_80299718[idx] * 617 + 111;
    return (lbl_80299718[idx] >> 1) & 0xff;
}

void fn_80015B24(s32 idx, s32 val) {
    lbl_80299718[idx] = val;
}
