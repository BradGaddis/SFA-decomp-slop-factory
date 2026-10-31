#include "types.h"

void fn_80108F88();
u32 fn_80160030(u32);
u32 fn_800C54D8();
u32 fn_80057E34(void *);
u32 fn_8015FFD4(u32);
u32 fn_800C53EC(u32, void *);
u32 fn_8001A884(u32, void *, u32, void *);
void fn_801F7320(void *, void *, ...);
__declspec(section ".data") extern M2C_UNK lbl_802159B0;
__declspec(section ".data") extern M2C_UNK lbl_802DC5F0;
extern s8 lbl_80386148;
extern u32 lbl_80386390;
extern u32 lbl_8038639C;
extern u32 lbl_803863A0;
extern u32 lbl_803863A4;

void fn_80108E94(s32 arg0) {
    u32 temp;
    u32 res;

    temp = arg0;
    if (lbl_80386390 != 0) {
        res = fn_80160030(lbl_80386390);
        lbl_80386390 = 0;
        lbl_8038639C = 0;
        lbl_803863A0 = 0;
        lbl_803863A4 = 0;
    }
    if ((s32) temp >= 0 && (s32) temp < 0x1A) {
        if (lbl_80386148 != 0) {
            temp = fn_800C54D8();
        } else {
            fn_801F7320(&lbl_802DC5F0, &lbl_802159B0, temp);
            temp = fn_80057E34(&lbl_802DC5F0);
        }
        if (temp != 0) {
            if ((res = fn_8015FFD4(temp)) != 0) {
                lbl_80386390 = res;
                if (lbl_80386148 != 0) {
                    fn_800C53EC(res, fn_80108F88);
                } else {
                    fn_8001A884(res, &lbl_802DC5F0, temp, fn_80108F88);
                }
            }
        }
    }
}
