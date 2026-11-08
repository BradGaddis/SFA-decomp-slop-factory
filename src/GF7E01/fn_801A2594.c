typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef unsigned int size_t;
extern void *memset(void *, int, size_t);
__declspec(section ".data") extern s32 lbl_80350B1C;
__declspec(section ".data") extern signed char lbl_8034AEB4[];
void fn_8019DBD0(void);
void fn_8019DBB0(void);
void fn_80198204(void);
void fn_801A558C(void);
void fn_801A3A1C(u8 *);

void fn_801A2594(void) {
    s32 i;
    fn_8019DBD0();
    if (lbl_80350B1C != 0) {
        fn_8019DBB0();
        return;
    }
    lbl_80350B1C = 1;
    fn_8019DBB0();
    fn_80198204();
    lbl_80350B1C = 2;
    for (i = 0; i < 0x10; i++) {
        if (lbl_8034AEB4[i * 0xC0] == 1) {
            fn_801A3A1C((u8 *)&lbl_8034AEB4[i * 0xC0]);
        }
    }
    lbl_80350B1C = 3;
    fn_801A558C();
    lbl_80350B1C = 0;
}
