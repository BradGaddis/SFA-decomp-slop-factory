typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef unsigned int size_t;
extern void *memset(void *, int, size_t);
__declspec(section ".data") extern s32 lbl_80359B18;
__declspec(section ".data") extern signed char lbl_80359B1C[];
__declspec(section ".rodata") extern u32 lbl_80218EA0;
void fn_801A8198(void *);
void fn_801A8178(void *);
void fn_801A8144(s32, s32);

void fn_801A894C(void) {
    u8 buf[8];
    /* retail reads the first word of the .rodata record at lbl_80218EA0 and
       discards it; only a volatile access reproduces the retained load */
    (void)*(volatile u32 *)&lbl_80218EA0;
    fn_801A8198(buf);
    if (lbl_80359B18 == 0) {
        memset(lbl_80359B1C, 0, 0x4700);
        fn_801A8144(0, 0);
    }
    lbl_80359B18++;
    fn_801A8178(buf);
}
