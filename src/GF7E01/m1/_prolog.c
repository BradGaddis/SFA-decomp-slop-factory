extern void (*_ctors[])(void);
extern unsigned int lbl_8029E440[];
extern unsigned int fn_5_16C(unsigned int);

void _prolog(void) {
    void (**p)(void);

    for (p = _ctors; *p != 0; p++) {
        (*p)();
    }
    lbl_8029E440[1] = fn_5_16C(lbl_8029E440[0]);
}
