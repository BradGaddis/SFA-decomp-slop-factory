extern unsigned char lbl_8_data_9E4[];
extern unsigned char lbl_8_data_9F4[];
extern void fn_801778A0(void* p);

void* fn_8_3318(unsigned char* p, short n) {
    if (p != 0) {
        *(unsigned int*)(p + 0x8) = (unsigned int)lbl_8_data_9E4;
        if (p != 0) {
            *(unsigned int*)(p + 0x8) = (unsigned int)lbl_8_data_9F4;
        }
        if (n > 0) {
            fn_801778A0(p);
        }
    }
    return p;
}
