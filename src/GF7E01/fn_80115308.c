#include "types.h"
extern u8 *lbl_80386420;
extern u8 fn_8011542C[];
void fn_80115308(u8 idx) {
    u8 *p = lbl_80386420;
    if (p == NULL) return;
    p[0x61 + idx * 2]++;
    if ((s8)p[0x61 + idx * 2] <= 1) p[0x60 + idx * 2] = 0;
}
u8* jumptable_8025F6A8[9] = {
    (u8*) fn_8011542C + 0x108, (u8*) fn_8011542C + 0x16C,
    (u8*) fn_8011542C + 0x1D0, (u8*) fn_8011542C + 0x1DC,
    (u8*) fn_8011542C + 0x1A8, (u8*) fn_8011542C + 0x1DC,
    (u8*) fn_8011542C + 0x1DC, (u8*) fn_8011542C + 0x1DC,
    (u8*) fn_8011542C + 0x1C0,
};
