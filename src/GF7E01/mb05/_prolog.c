extern void (*_ctors[])(void);
extern unsigned int lbl_8029E440[];
extern void fn_17_160(unsigned int);

void _prolog(void) {
    void (**p)(void);

    for (p = _ctors; *p != 0; p++) {
        (*p)();
    }
    fn_17_160(lbl_8029E440[0]);
}
