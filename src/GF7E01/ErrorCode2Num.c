/* ErrorCode2Num_8013F51C  (dvderror.c) 0x8013F51C..0x8013F638 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef int BOOL;

#define TRUE 1

typedef struct OSSramEx {
    u8 flashID[2][12];
    u32 wirelessKeyboardID;
    u16 wirelessPadID[4];
    u8 dvdErrorCode;
    u8 _padding0;
    u8 flashIDCheckSum[2];
    u16 gbs;
    u8 _padding1[2];
} OSSramEx;

extern u32 lbl_80264420[18];


extern OSSramEx* __OSLockSramEx(void);
extern u8 __OSUnlockSramEx(BOOL flush);

#define DIDNT_MATCH 29

static u8 ErrorCode2Num(u32 errorCode) {
    u32 i;

    for (i = 0; i < 18; i++) {
        if (errorCode == lbl_80264420[i]) {
            return i;
        }
    }

    if (errorCode >= 0x100000 && errorCode <= 0x100008) {
        return 17;
    }

    return DIDNT_MATCH;
}

u8 __DVDStoreErrorCode(u32 error) {
    u32 num;
    u8 code;
    OSSramEx* sram;

    if (error == 0x01234567) {
        num = 0xFF;
    } else if (error == 0x01234568) {
        num = 0xFE;
    } else {
        num = error >> 24;
        code = ErrorCode2Num(error & 0xFFFFFF);
        if (num >= 6) {
            num = 6;
        }
        num = num * 30 + code;
    }

    sram = __OSLockSramEx();
    sram->dvdErrorCode = num;
    return __OSUnlockSramEx(TRUE);
}

