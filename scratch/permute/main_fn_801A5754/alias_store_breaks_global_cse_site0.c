typedef signed char s8;
typedef short s16;
typedef unsigned char u8;
typedef int s32;

extern s32 lbl_80217B48[];

int fn_801A5754(s16 * __restrict param_1, int param_2, s16 * __restrict param_3, s16 * __restrict param_4, s16 * __restrict param_5, s16 * __restrict param_6, s16 param_7, s16 param_8, s16 * __restrict param_9, s16 param_10, s16 param_11) {
    s16 *self = param_1;
    s8 cVar1;
    s8 cVar2;
    s16 sVar3;
    s16 sVar4;
    u8 *p;
    int iVar6;
    int iVar7;
    int iVar8;
    int iVar9;
    int iVar10;
    int iVar11;
    int iVar12;
    int iVar13;
    int iVar14;
    int iVar15;
    int iVar16;
    int half;

    half = param_2 / 2;
    *((s32 *) &iVar7) = param_8;
    *((s32 *) &iVar6) = param_7;
    iVar11 = 0;
    iVar12 = *param_4;
    iVar15 = param_4[1];
    iVar13 = *param_6;
    iVar14 = param_6[1];
    p = (u8 *)self;
    while (iVar11 < param_2 / 2) {
        sVar3 = *(s16 *)p;
        if ((sVar3 & 0x8000) != 0) {
            return iVar11 << 1;
        }
        sVar4 = *param_9;
        *param_9 = param_11 + sVar4 * param_10;
        iVar9 = (s16)(((sVar3 ^ sVar4) & 0x1fff) + 1);
        *param_9 = *param_9 & ~0xFFFF8000;
        sVar3 = *(s16 *)(p + 0x12);
        if ((sVar3 & 0x8000) != 0) {
            return iVar11 << 1;
        }
        sVar4 = *param_9;
        *param_9 = param_11 + sVar4 * param_10;
        iVar8 = (s16)(((sVar3 ^ sVar4) & 0x1fff) + 1);
        *param_9 = *param_9 & 0x7fff;
        p += 2;
        for (iVar16 = 0x10; iVar16 != 0; iVar16--) {
            cVar1 = *(s8 *)p;
            cVar2 = *(s8 *)(p + 0x12);
            p++;
            iVar15 = ((int)cVar1 >> 4) * iVar9 + (iVar6 * iVar12 + iVar7 * iVar15 >> 0xc);
            if (0x7fff < iVar15 || iVar15 < -0x8000) {
                if ((iVar15 < -0x8000) != 0) {
                    iVar15 = -0x8000;
                }
                else if (0x7fff < iVar15) {
                    iVar15 = 0x7fff;
                }
            }
            iVar14 = ((int)cVar2 >> 4) * iVar8 + (iVar6 * iVar13 + iVar7 * iVar14 >> 0xc);
            if (0x7fff < iVar14 || iVar14 < -0x8000) {
                if (iVar14 < -0x8000) {
                    iVar14 = -0x8000;
                }
                else if (0x7fff < iVar14) {
                    iVar14 = 0x7fff;
                }
            }
            *param_3 = (s16)iVar15;
            iVar10 = lbl_80217B48[(int)cVar1 & 0xf];
            *param_5 = (s16)iVar14;
            iVar12 = iVar10 * iVar9 + (iVar6 * iVar15 + iVar7 * iVar12 >> 0xc);
            if (0x7fff < iVar12 || iVar12 < -0x8000) {
                if (iVar12 < -0x8000) {
                    iVar12 = -0x8000;
                }
                else if (0x7fff < iVar12) {
                    iVar12 = 0x7fff;
                }
            }
            iVar13 = lbl_80217B48[(int)cVar2 & 0xf] * iVar8 +
                     (iVar6 * iVar14 + iVar7 * iVar13 >> 0xc);
            if (0x7fff < iVar13 || iVar13 < -0x8000) {
                if (iVar13 < -0x8000) {
                    iVar13 = -0x8000;
                }
                else if (0x7fff < iVar13) {
                    iVar13 = 0x7fff;
                }
            }
            param_3[1] = (s16)iVar12;
            param_3 += 2;
            param_5[1] = (s16)iVar13;
            param_5 += 2;
        }
        p += 0x12;
        iVar11++;
    }
    *param_4 = (s16)iVar12;
    param_4[1] = (s16)iVar15;
    *param_6 = (s16)iVar13;
    param_6[1] = (s16)iVar14;
    return param_2;
}
