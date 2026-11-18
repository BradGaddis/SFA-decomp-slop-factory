typedef unsigned int u32;
typedef int s32;
typedef float f32;

extern f32 lbl_8026A928[];
extern f32 lbl_802FA0B0[12];
extern const f32 lbl_8038AB50;

void fn_8015D2A4(u32 ang) {
    s32 q = (ang >> 14) & 3;
    s32 i = ang & 0x3FFF;
    f32 __attribute__((aligned(16))) s;
    f32 __attribute__((aligned(16))) c;
    f32 __attribute__((aligned(16))) ns;
    f32 a0, a1, a2, a3;
    f32 b0, b1, b2, b3;

    switch (q) {
    case 0:
        s = lbl_8026A928[i];
        break;
    case 1:
        s = lbl_8026A928[0x4000 - i];
        break;
    case 2:
        s = -lbl_8026A928[i];
        break;
    case 3:
        s = -lbl_8026A928[0x4000 - i];
        break;
    default:
        s = lbl_8038AB50;
        break;
    }
    switch (q) {
    case 0:
        c = lbl_8026A928[0x4000 - (unsigned short) i];
        break;
    case 1:
        c = -lbl_8026A928[i];
        break;
    case 2:
        c = -lbl_8026A928[0x4000 - (unsigned short) i];
        break;
    case 3:
        c = lbl_8026A928[i];
        break;
    default:
        c = lbl_8038AB50;
        break;
    }
    ns = (f32) -s;
    a0 = lbl_802FA0B0[4];
    a1 = lbl_802FA0B0[5];
    a2 = lbl_802FA0B0[6];
    a3 = lbl_802FA0B0[7];
    b0 = lbl_802FA0B0[8];
    b1 = lbl_802FA0B0[9];
    b2 = lbl_802FA0B0[10];
    b3 = lbl_802FA0B0[11];
    lbl_802FA0B0[4] = a0 * c + b0 * s;
    lbl_802FA0B0[5] = a1 * b1 + c * s;
    lbl_802FA0B0[6] = a2 * c + b2 * s;
    lbl_802FA0B0[7] = a3 * c + b3 * s;
    lbl_802FA0B0[8] = b0 * c + a0 * ns;
    lbl_802FA0B0[9] = b1 * c + a1 * ns;
    lbl_802FA0B0[10] = b2 * c + a2 * ns;
    lbl_802FA0B0[11] = b3 * c + a3 * ns;
}
