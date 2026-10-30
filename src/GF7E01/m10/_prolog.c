extern void (*_ctors[])(void);
extern unsigned int lbl_8029E440[];
extern void fn_13_30C(unsigned int);

void _prolog(void) {
    void (**p)(void);

    for (p = _ctors; *p != 0; p++) {
        (*p)();
    }
    fn_13_30C(lbl_8029E440[0]);
}
