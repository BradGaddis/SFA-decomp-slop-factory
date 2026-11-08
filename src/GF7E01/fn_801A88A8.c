typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef unsigned int size_t;
extern void *memset(void *, int, size_t);
__declspec(section ".data") extern s32 lbl_80359B18;
__declspec(section ".data") extern signed char lbl_80359B1C[];
void fn_801A8198(void *);
void fn_801A8178(void *);
void fn_801A8644(u8 *);
void fn_801A8144(s32, s32);

void fn_801A88A8(void) {
    u8 buf[16];
    s32 i;
    s32 *cnt;
    fn_801A8198(buf);
    cnt = &lbl_80359B18;
    if (--*cnt == 0) {
        for (i = 0; i < 0x20; i++) {
            if (lbl_80359B1C[i * 0x238] == 1) {
                fn_801A8644((u8 *)&lbl_80359B1C[i * 0x238]);
            }
        }
        memset(lbl_80359B1C, 0, 0x4700);
        fn_801A8144(0, 0);
    }
    fn_801A8178(buf);
}
