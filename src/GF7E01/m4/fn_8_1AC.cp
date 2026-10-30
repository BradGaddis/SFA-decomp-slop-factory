#include "types.h"

class Inner {
public:
    virtual s32 v00(s32);
    virtual s32 v01(s32);
    virtual s32 v02(s32);
    virtual s32 v03(s32);
    virtual s32 v04(s32);
    virtual s32 v05(s32);
    virtual s32 v06(s32);
    virtual s32 v07(s32);
    virtual s32 v08(s32);
    virtual s32 v09(s32);
    virtual s32 v10(s32);
    virtual s32 v11(s32);
    virtual s32 v12(s32);
    virtual s32 v13(s32);
    virtual s32 v14(s32);
    virtual s32 v15(s32);
    virtual s32 v16(s32);
    virtual s32 v17(s32);
    virtual s32 v18(s32);
    virtual s32 v19(s32);
    virtual s32 v20(s32);
    virtual s32 v21(s32);
    virtual s32 v22(s32);
    virtual s32 v23(s32);
    virtual s32 v24(s32);
    virtual s32 v25(s32);
    virtual s32 v26(s32);
    virtual s32 v27(s32);
    virtual s32 v28(s32);
    virtual s32 v29(s32);
    virtual s32 v30(s32);
    virtual s32 v31(s32);
    virtual s32 v32(s32);
    virtual s32 v33(s32);
    virtual s32 v34(s32);
    virtual s32 v35(s32);
    virtual s32 v36(s32);
    virtual s32 v37(s32);
    virtual s32 v38(s32);
    virtual s32 v39(s32);
    virtual s32 v40(s32);
    virtual s32 v41(s32);
    virtual s32 v42(s32);
    virtual s32 v43(s32);
    virtual s32 v44(s32);
    virtual s32 v45(s32);
    virtual s32 v46(s32);
    virtual s32 v47(s32);
    virtual s32 v48(s32);
    virtual s32 v49(s32);
    virtual s32 v50(s32);
    virtual s32 v51(s32);
    virtual s32 v52(s32);
    virtual s32 v53(s32);
    virtual s32 v54(s32);
    virtual s32 v55(s32);
    virtual s32 v56(s32);
    virtual s32 v57(s32);
    virtual s32 v58(s32);
    virtual s32 v59(s32);
    virtual s32 v60(s32);
    virtual s32 v61(s32);
    virtual s32 v62(s32);
    virtual s32 v63(s32);
    virtual s32 v64(s32);
};

extern "C" void fn_8_1AC(u8 *self) {
    Inner *p = *(Inner **) (self + 0xc);
    s32 r = p->v64(0);
    if (r == -1) {
        *(s32 *) (self + 0x14) = 0;
    } else {
        *(s32 *) (self + 0x14) = *(s32 *) (self + 0x10) + r;
    }
}
