typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef struct MatSlot {
    u16 flags;
    u16 idx;
} MatSlot;
extern s32 func_80018fdc(u16);
extern MatSlot *D_8010c034;
extern u16 D_8010c4ac[1];
s32 func_8001ca04(u16 arg0) {
    if (arg0 != 0) {
        if (D_8010c034[arg0].flags != 0) {
            if (D_8010c034[arg0].flags & 1) {
                u16 tex;
                u16 i;
                D_8010c034[arg0].flags = 0;
                tex = D_8010c034[arg0].idx;
                for (i = 0; i < D_8010c4ac[0]; i++) {
                    if (D_8010c034[i].flags != 0 && D_8010c034[i].idx == tex) {
                        return 1;
                    }
                }
                func_80018fdc(tex);
            } else {
                D_8010c034[arg0].flags = 0;
            }
            return 1;
        }
    }
    return 0;
}
