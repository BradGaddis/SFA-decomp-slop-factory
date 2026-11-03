#include "types.h"

__declspec(section ".data") extern u8 lbl_802FAC00;
__declspec(section ".data") extern u8 lbl_80295700;
__declspec(section ".data") extern u8 lbl_80295740;
extern s32 lbl_80386994;

extern void fn_80181810(void *, u32);
extern void fn_80188110(u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_80181D70(u32, void *);
extern void fn_801824C4(u32, u32, u32);
extern void fn_80182218(u32, u32, u32, u32, u32);
extern void fn_801862C0(u32, u32, u32, u32, u32, u32, u32);
extern void fn_80185370(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_801849A4(u32, u32, u32, u32, u32, u32, u32);
extern void fn_801861BC(u32, u32, u32, u32, u32);
extern void fn_80182458(u32);
extern void fn_801819CC(void *);
extern u32 fn_80181854(void);
extern void DCFlushRange(void *, u32);

void fn_80171FB4(void) {
    fn_80181810(&lbl_802FAC00, 0xE0);
    fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C);
    fn_80181D70(0, &lbl_80295700);
    fn_801824C4(1, 1, 1);
    fn_80182218(0, 1, 4, 0, 0x7D);
    fn_801862C0(0, 0, 0, 4, 0xFF, 0xFF, 0xFF);
    fn_80185370(0, 0xF, 8, 0xA, 0xF, 0, 0, 0, 1, 0);
    fn_801849A4(4, 0, 0, 1, 0, 0, 2);
    fn_801849A4(5, 0, 0, 0, 0, 0, 2);
    fn_801861BC(7, 0, 0, 7, 0);
    fn_80182458(0);
    fn_801819CC(&lbl_80295740);
    DCFlushRange(&lbl_802FAC00, lbl_80386994 = fn_80181854());
}
