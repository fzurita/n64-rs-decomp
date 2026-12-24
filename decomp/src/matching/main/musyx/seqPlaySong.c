#include "musyx_types.h"

typedef struct GroupRS {
    s32 size;
    u16 groupId;
    u16 type;
    s32 macroList;
    s32 sdirList;
    s32 tableList;
    s32 keymapList;
    s32 layerList;
    s32 normpageOff;
    s32 drumpageOff;
    s32 midiSetupOff;
} GroupRS;

typedef struct MidiSetupRS {
    u16 songId;
    u8 pad[0x82];
} MidiSetupRS;

extern u8 D_80095660;
extern s16 D_80138f40;
extern GroupRS *D_80138f50[16];
extern void func_80081380(void);
extern void func_800813c8(void);
extern u32 func_8007b670(void *, void *, void *, void *, void *);

u32 seqPlaySong(u16 sgid, u16 sid, void *arrfile, void *para, u8 irq_call) {
    s32 i;
    GroupRS *g;
    void *norm;
    void *drum;
    MidiSetupRS *midiSetup;
    u32 seqId;

    if (D_80095660 != 0) {
        for (i = 0; i < D_80138f40; ++i) {
            if (D_80138f50[i]->groupId != sgid) {
                continue;
            }
            if (D_80138f50[i]->type == 0) {
                g = D_80138f50[i];
                norm = (u8 *)g + (g->normpageOff + 8);
                drum = (u8 *)g + (g->drumpageOff + 8);
                midiSetup = (MidiSetupRS *)((u8 *)g + (g->midiSetupOff + 8));
                while (midiSetup->songId != 0xFFFF) {
                    if (midiSetup->songId == sid) {
                        if (irq_call != 0) {
                            seqId = func_8007b670(norm, drum, midiSetup, arrfile, para);
                        } else {
                            func_80081380();
                            seqId = func_8007b670(norm, drum, midiSetup, arrfile, para);
                            func_800813c8();
                        }
                        return seqId;
                    }
                    ++midiSetup;
                }
                return 0xFFFFFFFF;
            } else {
                return 0xFFFFFFFF;
            }
        }
    }
    return 0xFFFFFFFF;
}
