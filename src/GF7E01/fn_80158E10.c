#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"


void fn_80158E10(GXBool aa, const u8 sample_pattern[12][2], GXBool vf, const u8 vfilter[7]) {
    u32 msLoc[4];
    u32 coeff0;
    u32 coeff1;

    CHECK_GXBEGIN(1641, "fn_80158E10");

    if (aa != 0) {
        msLoc[0] = 0;
        SET_REG_FIELD(1645, msLoc[0], 4,  0, sample_pattern[0][0]);
        SET_REG_FIELD(1646, msLoc[0], 4,  4, sample_pattern[0][1]);
        SET_REG_FIELD(1647, msLoc[0], 4,  8, sample_pattern[1][0]);
        SET_REG_FIELD(1648, msLoc[0], 4, 12, sample_pattern[1][1]);
        SET_REG_FIELD(1649, msLoc[0], 4, 16, sample_pattern[2][0]);
        SET_REG_FIELD(1650, msLoc[0], 4, 20, sample_pattern[2][1]);
        SET_REG_FIELD(1651, msLoc[0], 8, 24, 1);

        msLoc[1] = 0;
        SET_REG_FIELD(1654, msLoc[1], 4,  0, sample_pattern[3][0]);
        SET_REG_FIELD(1655, msLoc[1], 4,  4, sample_pattern[3][1]);
        SET_REG_FIELD(1656, msLoc[1], 4,  8, sample_pattern[4][0]);
        SET_REG_FIELD(1657, msLoc[1], 4, 12, sample_pattern[4][1]);
        SET_REG_FIELD(1658, msLoc[1], 4, 16, sample_pattern[5][0]);
        SET_REG_FIELD(1659, msLoc[1], 4, 20, sample_pattern[5][1]);
        SET_REG_FIELD(1660, msLoc[1], 8, 24, 2);

        msLoc[2] = 0;
        SET_REG_FIELD(1663, msLoc[2], 4,  0, sample_pattern[6][0]);
        SET_REG_FIELD(1664, msLoc[2], 4,  4, sample_pattern[6][1]);
        SET_REG_FIELD(1665, msLoc[2], 4,  8, sample_pattern[7][0]);
        SET_REG_FIELD(1666, msLoc[2], 4, 12, sample_pattern[7][1]);
        SET_REG_FIELD(1667, msLoc[2], 4, 16, sample_pattern[8][0]);
        SET_REG_FIELD(1668, msLoc[2], 4, 20, sample_pattern[8][1]);
        SET_REG_FIELD(1669, msLoc[2], 8, 24, 3);

        msLoc[3] = 0;
        SET_REG_FIELD(1672, msLoc[3], 4,  0, sample_pattern[9][0]);
        SET_REG_FIELD(1673, msLoc[3], 4,  4, sample_pattern[9][1]);
        SET_REG_FIELD(1674, msLoc[3], 4,  8, sample_pattern[10][0]);
        SET_REG_FIELD(1675, msLoc[3], 4, 12, sample_pattern[10][1]);
        SET_REG_FIELD(1676, msLoc[3], 4, 16, sample_pattern[11][0]);
        SET_REG_FIELD(1677, msLoc[3], 4, 20, sample_pattern[11][1]);
        SET_REG_FIELD(1678, msLoc[3], 8, 24, 4);
    } else {
        msLoc[0] = 0x01666666;
        msLoc[1] = 0x02666666;
        msLoc[2] = 0x03666666;
        msLoc[3] = 0x04666666;
    }

    GX_WRITE_RAS_REG(msLoc[0]);
    GX_WRITE_RAS_REG(msLoc[1]);
    GX_WRITE_RAS_REG(msLoc[2]);
    GX_WRITE_RAS_REG(msLoc[3]);

    coeff0 = 0;
    SET_REG_FIELD(0, coeff0, 8, 24, 0x53);
    coeff1 = 0;
    SET_REG_FIELD(0, coeff1, 8, 24, 0x54);

    if (vf != 0) {
        SET_REG_FIELD(1702, coeff0, 6,  0, vfilter[0]);
        SET_REG_FIELD(1703, coeff0, 6,  6, vfilter[1]);
        SET_REG_FIELD(1704, coeff0, 6, 12, vfilter[2]);
        SET_REG_FIELD(1705, coeff0, 6, 18, vfilter[3]);
        SET_REG_FIELD(1706, coeff1, 6,  0, vfilter[4]);
        SET_REG_FIELD(1707, coeff1, 6,  6, vfilter[5]);
        SET_REG_FIELD(1708, coeff1, 6, 12, vfilter[6]);
    } else {
        SET_REG_FIELD(0, coeff0, 6,  0, 0);
        SET_REG_FIELD(0, coeff0, 6,  6, 0);
        SET_REG_FIELD(0, coeff0, 6, 12, 21);
        SET_REG_FIELD(0, coeff0, 6, 18, 22);
        SET_REG_FIELD(0, coeff1, 6,  0, 21);
        SET_REG_FIELD(0, coeff1, 6,  6,  0);
        SET_REG_FIELD(0, coeff1, 6, 12,  0);
    }

    GX_WRITE_RAS_REG(coeff0);
    GX_WRITE_RAS_REG(coeff1);
    __GXData->bpSentNot = 0;
}
