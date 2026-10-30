extern void (*_ctors[])(void);
extern unsigned int lbl_8029E440[];
extern unsigned int fn_4_864(unsigned int);

void _prolog(void) {
    void (**p)(void);

    for (p = _ctors; *p != 0; p++) {
        (*p)();
    }
    lbl_8029E440[1] = fn_4_864(lbl_8029E440[0]);
}
