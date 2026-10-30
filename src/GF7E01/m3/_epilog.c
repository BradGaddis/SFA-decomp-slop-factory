typedef void (*Fn)(void);

extern Fn _dtors[];

void _epilog(void)
{
    Fn *p = _dtors;
    while (*p) {
        (*p)();
        p++;
    }
}
