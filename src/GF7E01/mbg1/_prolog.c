extern void (*_ctors[])(void);
extern unsigned int lbl_8029E440[];
extern unsigned char lbl_802B2900[];
extern unsigned int lbl_20_bss_0;
extern void fn_20_34BC(void);
extern unsigned int fn_8003D1D4(void* dst, unsigned int size, int arg, int flag);

void _prolog(void) {
    void (**p)(void);
    unsigned int r;

    for (p = _ctors; *p != 0; p++) {
        (*p)();
    }
    fn_20_34BC();
    r = fn_8003D1D4(lbl_802B2900, lbl_8029E440[0], -1, 0x400);
    lbl_20_bss_0 = r;
    lbl_8029E440[1] = r;
}
