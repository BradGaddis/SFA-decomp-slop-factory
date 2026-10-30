extern "C" {
typedef unsigned int u32;
typedef unsigned char u8;

extern u32 lbl_802B2B00[4];
extern u8 lbl_802B2900[];

void fn_8003CE84(void *, u32);
void fn_8003CFD0(void *, u32);

void fn_8003E484(int arg0) {
    int i;
    u32 h;

    for (i = 0; i < 4; i++) {
        if (i != arg0) {
            h = lbl_802B2B00[i];
            if (h != 0) {
                fn_8003CE84(lbl_802B2900, h);
                fn_8003CFD0(lbl_802B2900, h);
                lbl_802B2B00[i] = 0;
            }
        }
    }
}
}
