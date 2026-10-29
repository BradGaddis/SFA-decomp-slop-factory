typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

extern u32 lbl_80269F80[8];   /* SectorSizeTable */
extern u16 lbl_80385898;      /* __CARDVendorID */

BOOL fn_80152794(u32 id) {
    u32 size;
    s32 sectorSize;

    if (id & (0xFFFF0000) && (id != 0x80000004 || lbl_80385898 == 0xFFFF)) {
        return 0;
    }

    if ((id & 3) != 0) {
        return 0;
    }

    size = id & 0xfc;
    switch (size) {
    case 4:
    case 8:
    case 16:
    case 32:
    case 64:
    case 128:
        break;
    default:
        return 0;
        break;
    }

    sectorSize = lbl_80269F80[(id & 0x00003800) >> 11];
    if (sectorSize == 0) {
        return 0;
    }

    if ((size * 1024 * 1024 / 8) / sectorSize < 8) {
        return 0;
    }

    return 1;
}
