extern unsigned char lbl_8029B2F0[];
extern unsigned char lbl_802BD0EC[];
extern const float lbl_80387F1C;
extern const float lbl_80387DEC;
extern const float lbl_80387F20;
extern const float lbl_80387F2C;
extern const float lbl_80387F28;
extern const float lbl_80387F24;
extern const float lbl_80387ED0;
extern void fn_80014854(void*);

void fn_8006D2B0(void)
{
    float v = lbl_80387F1C + *(float*)(lbl_8029B2F0 + 8);
    fn_80014854(lbl_802BD0EC);
    if (!(v < lbl_80387DEC)) {
        return;
    }
    if (v < lbl_80387F20) {
        *(float*)(lbl_802BD0EC + 0x2C) =
            lbl_80387F28 * (lbl_80387F2C + v) + lbl_80387F24;
    } else {
        float t = lbl_80387ED0 * v;
        *(float*)(lbl_802BD0EC + 0x2C) = t * v;
    }
}
