/* fn_80114188 - 0x80114188..0x8011424C (0xC4)
 *
 * A "is the interface up, then seed it" routine: it reads a byte out of a table in
 * .bss and writes one of a handful of constants into the object the small-data
 * pointer holds. mwcc lowers the byte test to an 18-entry table based at 9
 * (cases 0/0/..0, 5 and 10 and 16/17 hit the shared default body).
 *
 * The split gives this unit three consecutive .data ranges: the switch table above
 * and the two tables of the neighbouring fn_8011424C. The original object held all
 * three in one .data section because both functions came out of one translation
 * unit, so this source defines the neighbour's tables as pointer arrays (their
 * entries are the function's case bodies) and JTs 8025F5C8 / 8025F638 stay global
 * symbols the neighbour resolves against.
 */
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern void *lbl_80386418;
extern const f32 lbl_8038A4D8;
extern const f32 lbl_8038A534;
extern f32 lbl_8038A554;

s32 fn_80114188(void) {
    if ((void *) lbl_80386418 == NULL) {
        return -1;
    }
    M2C_FIELD(lbl_80386418, s32 *, 0x90) = 3;
    M2C_FIELD(lbl_80386418, s32 *, 0x94) = 3;
    M2C_FIELD(lbl_80386418, s32 *, 0x9C) = 0;
    switch (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C)) {
    case 9:
        M2C_FIELD(lbl_80386418, f32 *, 0xA4) = (f32) lbl_8038A4D8;
        break;
    case 14:
        M2C_FIELD(lbl_80386418, f32 *, 0xA4) = (f32) lbl_8038A534;
        break;
    case 19:
        M2C_FIELD(lbl_80386418, f32 *, 0xA4) = (f32) lbl_8038A4D8;
        break;
    case 25:
        M2C_FIELD(lbl_80386418, f32 *, 0xA4) = (f32) lbl_8038A554;
        break;
    case 26:
        M2C_FIELD(lbl_80386418, f32 *, 0xA4) = (f32) lbl_8038A554;
        break;
    default:
        M2C_FIELD(lbl_80386418, f32 *, 0xA4) = (f32) lbl_8038A4D8;
        break;
    }
    return 1;
}

/* tables this split unit owns (jt_tables) */
extern u8 fn_8011424C[];
u8* jumptable_8025F5C8[28] = { (u8*) fn_8011424C + 0xD8, (u8*) fn_8011424C + 0x16C, (u8*) fn_8011424C + 0x16C, (u8*) fn_8011424C + 0x16C, (u8*) fn_8011424C + 0xE8, (u8*) fn_8011424C + 0x16C, (u8*) fn_8011424C + 0xF8, (u8*) fn_8011424C + 0x16C, (u8*) fn_8011424C + 0x16C, (u8*) fn_8011424C + 0x16C, (u8*) fn_8011424C + 0x104, (u8*) fn_8011424C + 0x16C, (u8*) fn_8011424C + 0x16C, (u8*) fn_8011424C + 0x16C, (u8*) fn_8011424C + 0x114, (u8*) fn_8011424C + 0x124, (u8*) fn_8011424C + 0x16C, (u8*) fn_8011424C + 0x16C, (u8*) fn_8011424C + 0x130, (u8*) fn_8011424C + 0x16C, (u8*) fn_8011424C + 0x16C, (u8*) fn_8011424C + 0x16C, (u8*) fn_8011424C + 0x140, (u8*) fn_8011424C + 0x16C, (u8*) fn_8011424C + 0x150, (u8*) fn_8011424C + 0x16C, (u8*) fn_8011424C + 0x16C, (u8*) fn_8011424C + 0x15C };

extern u8 fn_8011424C[];
u8* jumptable_8025F638[28] = { (u8*) fn_8011424C + 0x4C, (u8*) fn_8011424C + 0x44, (u8*) fn_8011424C + 0x44, (u8*) fn_8011424C + 0x44, (u8*) fn_8011424C + 0x4C, (u8*) fn_8011424C + 0x44, (u8*) fn_8011424C + 0x4C, (u8*) fn_8011424C + 0x44, (u8*) fn_8011424C + 0x44, (u8*) fn_8011424C + 0x44, (u8*) fn_8011424C + 0x4C, (u8*) fn_8011424C + 0x44, (u8*) fn_8011424C + 0x44, (u8*) fn_8011424C + 0x44, (u8*) fn_8011424C + 0x4C, (u8*) fn_8011424C + 0x4C, (u8*) fn_8011424C + 0x44, (u8*) fn_8011424C + 0x44, (u8*) fn_8011424C + 0x4C, (u8*) fn_8011424C + 0x44, (u8*) fn_8011424C + 0x44, (u8*) fn_8011424C + 0x44, (u8*) fn_8011424C + 0x4C, (u8*) fn_8011424C + 0x44, (u8*) fn_8011424C + 0x4C, (u8*) fn_8011424C + 0x44, (u8*) fn_8011424C + 0x44, (u8*) fn_8011424C + 0x4C };
