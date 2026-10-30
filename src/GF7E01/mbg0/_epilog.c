extern void (*_dtors[])(void);
extern unsigned char lbl_802B2900[];
extern unsigned int lbl_19_bss_0;
extern void fn_8003CFD0(void* dst, unsigned int value);

void _epilog(void) {
    void (**p)(void);

    for (p = _dtors; *p != 0; p++) {
        (*p)();
    }
    fn_8003CFD0(lbl_802B2900, lbl_19_bss_0);
}
