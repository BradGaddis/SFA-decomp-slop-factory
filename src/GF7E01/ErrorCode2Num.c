/* ErrorCode2Num_8013F51C  (dvderror.c) 0x8013F51C..0x8013F638 */
typedef unsigned int u32;
typedef unsigned char u8;

extern u32 lbl_80264420[18];

#define DIDNT_MATCH 29

u8 ErrorCode2Num_8013F51C(u32 errorCode) {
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
