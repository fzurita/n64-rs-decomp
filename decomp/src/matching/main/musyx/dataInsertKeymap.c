#include "musyx_types.h"
#include "types.h"
#include "bfn_constants.h"

extern void hwDisableIrq();

extern void hwEnableIrq();

extern s32 msx_dataKeymapNum;

extern DATA_TAB synth_keymap_data_table[1024];

extern DATA_TAB dataKeymapTab[256];

extern LAYER_TAB dataLayerTab[256];

extern s32 dataLayerNum;

extern DATA_TAB dataCurveTab[2048];

extern s32 dataCurveNum;

extern SDIR_TAB dataSmpSDirs[128];

extern s32 dataSmpSDirNum;

extern MAC_MAINTAB dataMacMainTab[512];

extern MAC_SUBTAB dataMacSubTabmem[2048];

extern s32 dataMacTotal;

extern void* sndBSearch(void* key, void* base, s32 num, s32 len, SND_COMPARE cmp);

extern s32 maccmp();

extern s32 msx_st_dataGetMacro_base;

extern s32 msx_st_dataGetMacro_main;

extern MAC_SUBTAB msx_st_dataGetMacro_key;

extern u32 msx_st_dataGetMacro_result;

extern s32 smpcmp();

extern SDIR_DATA msx_st_dataGetSample_key;

extern u32 msx_st_dataGetSample_result;

extern F5Ptr32 msx_st_dataGetSample_sheader;

extern FX_GROUP dataFXGroups[128];

extern s32 dataFXGroupNum;

extern s32 curvecmp();

extern DATA_TAB msx_st_dataGetCurve_key;

extern u32 msx_st_dataGetCurve_result;

extern DATA_TAB msx_st_dataGetKeymap_key;

extern u32 msx_st_dataGetKeymap_result;

extern s32 layercmp();

extern LAYER_TAB msx_st_dataGetLayer_key;

extern u32 msx_st_dataGetLayer_result;

extern int fxcmp();

extern FX_TAB msx_st_dataGetFX_key;

bool dataRemoveKeymap(u16 sid);

bool dataInsertLayer(u16 cid, void *layerdata, u16 size);

bool dataRemoveLayer(u16 sid);

bool dataInsertCurve(u16 cid, void *curvedata
);

bool dataRemoveCurve(u16 sid);

bool dataInsertSDir(SDIR_DATA *sdir, void *smp_data);

bool dataRemoveSDir(struct SDIR_DATA *sdir);

bool dataInsertMacro(u16 mid, void *macroaddr);

bool dataRemoveMacro(u16 mid);

MSTEP *dataGetMacro(u16 mid);

s32 dataGetSample(u16 sid, SAMPLE_INFO *newsmp);

bool dataAddSampleReference(u16 sid, SDIR_DATA *sdir);

bool dataRemoveSampleReference(u16 sid
);

bool dataInsertFX(u16 gid, struct FX_TAB *fx, u16 fxNum);

bool dataRemoveFX(u16 gid);

void *dataGetCurve(u16 cid);

void *dataGetKeymap(u16 cid);

void *dataGetLayer(u16 cid, u16 *n);

FX_TAB *dataGetFX(u16 fid);

void dataInit(void);

s32 maccmp(void *first_cmp_rec_ptr, void *second_cmp_rec_ptr);

s32 smpcmp(u16 *first_cmp_entry_ptr, u16 *second_cmp_entry_ptr);

s32 curvecmp(void *first_cmp_rec_ptr, void *second_cmp_rec_ptr);

s32 layercmp(void *first_cmp_rec_ptr, void *second_cmp_rec_ptr);

int fxcmp(u16 *first_cmp_entry_ptr,u16 *second_cmp_entry_ptr);



bool dataInsertKeymap(u16 cid, void *keymapdata) {
    long i;
    long j;
    hwDisableIrq();

    for (i = 0; i < msx_dataKeymapNum && synth_keymap_data_table[i].id < cid; ++i)
        ;

    if (i < msx_dataKeymapNum) {
        if (synth_keymap_data_table[i].id != cid) {
            if (msx_dataKeymapNum < 256) {
                for (j = msx_dataKeymapNum - 1; j >= i; --j) {
                    synth_keymap_data_table[j + 1] = synth_keymap_data_table[j];
                }
                ++msx_dataKeymapNum;
            } else {
                hwEnableIrq();
                return 0;
            }
        } else {
            synth_keymap_data_table[i].refCount++;
            hwEnableIrq();
            return 0;
        }
    } else if (msx_dataKeymapNum < 256) {
        ++msx_dataKeymapNum;
    } else {
        hwEnableIrq();
        return 0;
    }

    synth_keymap_data_table[i].id = cid;
    synth_keymap_data_table[i].data = (u32)keymapdata;
    synth_keymap_data_table[i].refCount = 1;
    hwEnableIrq();
    return 1;
}
