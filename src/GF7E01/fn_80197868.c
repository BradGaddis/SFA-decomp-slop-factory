#include "types.h"

typedef struct {
    u32 f0;
    u32 f1;
    u32 f2;
    u32 f3;
    u32 f4;
} TblEntry;

__declspec(section ".data") extern TblEntry lbl_80336BC0[];

extern u32 CARDGetStatus(u32, u32, u32 *);
extern u32 fn_80196E04(u32);

u32 fn_80197868(u32 arg0) {
    u32 sp8[0x1e];
    s32 temp_r3;

    temp_r3 = CARDGetStatus(lbl_80336BC0[arg0].f0, lbl_80336BC0[arg0].f1, sp8);
    if (temp_r3 != 0) {
        return fn_80196E04(temp_r3);
    }
    return sp8[8];
}
