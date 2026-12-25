/* Merged Pure-C TU: main/musyx/runtime/synthdata (24 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "musyx_types.h"
#include "types.h"
#include "bfn_constants.h"

typedef struct SDIR_ENTRY_RS {
    u32 data;
    u32 base;
    u16 id;
    u16 refCount;
} SDIR_ENTRY_RS;

extern s32 msx_dataKeymapNum;
extern DATA_TAB synth_keymap_data_table[1024];
extern DATA_TAB dataKeymapTab[256];
extern LAYER_TAB dataLayerTab[256];
extern s32 dataLayerNum;
extern DATA_TAB dataCurveTab[2048];
extern s32 dataCurveNum;
extern s32 dataSmpSDirNum;
extern MAC_MAINTAB dataMacMainTab[512];
extern MAC_SUBTAB dataMacSubTabmem[2048];
extern s32 dataMacTotal;
extern s32 msx_st_dataGetMacro_base;
extern s32 msx_st_dataGetMacro_main;
extern MAC_SUBTAB msx_st_dataGetMacro_key;
extern u32 msx_st_dataGetMacro_result;
extern FX_GROUP dataFXGroups[128];
extern s32 dataFXGroupNum;
extern DATA_TAB msx_st_dataGetCurve_key;
extern u32 msx_st_dataGetCurve_result;
extern DATA_TAB msx_st_dataGetKeymap_key;
extern u32 msx_st_dataGetKeymap_result;
extern LAYER_TAB msx_st_dataGetLayer_key;
extern u32 msx_st_dataGetLayer_result;
extern FX_TAB msx_st_dataGetFX_key;

extern void hwDisableIrq(void);
extern void hwEnableIrq(void);
bool dataAddSampleReference(u16 sid, SDIR_DATA *sdir);
bool dataRemoveSampleReference(u16 sid
);
extern void hwPrepareSample(void **sdir_info, void **smp_data);
extern void hwRemoveSample(u32 data, u32 base);
extern void hwInitSampleMem(void);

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

bool dataRemoveKeymap(u16 sid) {
  long i;
  long j;
  hwDisableIrq();
  for (i = 0; i < msx_dataKeymapNum && dataKeymapTab[i].id != sid; ++i)
    ;
  if (i != msx_dataKeymapNum && --dataKeymapTab[i].refCount == 0) {
    for (j = i + 1; j < msx_dataKeymapNum; j++) {
      dataKeymapTab[j - 1] = dataKeymapTab[j];
    }
    --msx_dataKeymapNum;
    hwEnableIrq();
    return 1;
  }
  hwEnableIrq();
  return 0;
}

bool dataInsertLayer(u16 cid, void *layerdata, u16 size) {
  long i;
  long j;
  hwDisableIrq();
  for (i = 0; i < dataLayerNum && dataLayerTab[i].id < cid; ++i)
    ;
  if (i < dataLayerNum) {
    if (dataLayerTab[i].id != cid) {
      if (dataLayerNum < 256) {
        for (j = dataLayerNum - 1; j >= i; --j)
          dataLayerTab[j + 1] = dataLayerTab[j];
        ++dataLayerNum;
      } else {
        hwEnableIrq();
        return 0;
      }
    } else {
      dataLayerTab[i].refCount++;
      hwEnableIrq();
      return 0;
    }
  } else if (dataLayerNum < 256) {
    ++dataLayerNum;
  } else {
    hwEnableIrq();
    return 0;
  }
  dataLayerTab[i].id = cid;
  dataLayerTab[i].data = (u32)layerdata;
  dataLayerTab[i].num = size;
  dataLayerTab[i].refCount = 1;
  hwEnableIrq();
  return 1;
}

bool dataRemoveLayer(u16 sid) {
  long i;
  long j;
  hwDisableIrq();
  for (i = 0; i < dataLayerNum && dataLayerTab[i].id != sid; ++i)
    ;
  if (i != dataLayerNum && --dataLayerTab[i].refCount == 0) {
    for (j = i + 1; j < dataLayerNum; j++) {
      dataLayerTab[j - 1] = dataLayerTab[j];
    }
    --dataLayerNum;
    hwEnableIrq();
    return 1;
  }
  hwEnableIrq();
  return 0;
}

bool dataInsertCurve(u16 cid, void *curvedata
) {
  long i;
  long j;
  hwDisableIrq();
  for (i = 0; i < dataCurveNum && dataCurveTab[i].id < cid; ++i)
    ;
  if (i < dataCurveNum) {
    if (dataCurveTab[i].id != cid) {
      if (dataCurveNum < 256) {
        for (j = dataCurveNum - 1; j >= i; --j)
          dataCurveTab[j + 1] = dataCurveTab[j];
        ++dataCurveNum;
      } else {
        hwEnableIrq();
        return 0;
      }
    } else {
      hwEnableIrq();
      dataCurveTab[i].refCount++;
      return 0;
    }
  } else if (dataCurveNum < 256) {
    ++dataCurveNum;
  } else {
    hwEnableIrq();
    return 0;
  }
  dataCurveTab[i].id = cid;
  dataCurveTab[i].data = (u32)curvedata;
  dataCurveTab[i].refCount = 1;
  hwEnableIrq();
  return 1;
}

bool dataRemoveCurve(u16 sid) {
  long i;
  long j;
  hwDisableIrq();
  for (i = 0; i < dataCurveNum && dataCurveTab[i].id != sid; ++i)
    ;
  if (i != dataCurveNum && --dataCurveTab[i].refCount == 0) {
    for (j = i + 1; j < dataCurveNum; j++) {
      dataCurveTab[j - 1] = dataCurveTab[j];
    }
    --dataCurveNum;
    hwEnableIrq();
    return 1;
  }
  hwEnableIrq();
  return 0;
}

bool dataInsertSDir(u16 sid, void *sdir_info, void *smp_data) {
    extern SDIR_ENTRY_RS dataSmpSDirs[256];

    long i;
    long j;
    hwDisableIrq();
    for (i = 0; i < dataSmpSDirNum && dataSmpSDirs[i].id < sid; ++i)
        ;
    if (i < dataSmpSDirNum) {
        if (dataSmpSDirs[i].id != sid) {
            if (dataSmpSDirNum < 256) {
                for (j = dataSmpSDirNum - 1; j >= i; --j) {
                    dataSmpSDirs[j + 1] = dataSmpSDirs[j];
                }
                ++dataSmpSDirNum;
            } else {
                hwEnableIrq();
                return 0;
            }
        } else {
            dataSmpSDirs[i].refCount++;
            hwEnableIrq();
            return 0;
        }
    } else if (dataSmpSDirNum < 256) {
        ++dataSmpSDirNum;
    } else {
        hwEnableIrq();
        return 0;
    }
    hwPrepareSample(&sdir_info, &smp_data);
    dataSmpSDirs[i].id = sid;
    dataSmpSDirs[i].data = (u32)sdir_info;
    dataSmpSDirs[i].base = (u32)smp_data;
    dataSmpSDirs[i].refCount = 1;
    hwEnableIrq();
    return 1;
}

bool dataRemoveSDir(u16 sid) {
    extern SDIR_ENTRY_RS dataSmpSDirs[256];

    long i;
    long j;
    hwDisableIrq();
    for (i = 0; i < dataSmpSDirNum && dataSmpSDirs[i].id != sid; ++i)
        ;
    if (i != dataSmpSDirNum && --dataSmpSDirs[i].refCount == 0) {
        hwRemoveSample(dataSmpSDirs[i].data, dataSmpSDirs[i].base);
        for (j = i + 1; j < dataSmpSDirNum; j++) {
            dataSmpSDirs[j - 1] = dataSmpSDirs[j];
        }
        --dataSmpSDirNum;
        hwEnableIrq();
        return 1;
    }
    hwEnableIrq();
    return 0;
}

bool dataInsertMacro(u16 mid, void *macroaddr) {
  long main;
  long pos;
  long base;
  long i;
  hwDisableIrq();
  main = mid >> 6;
  if (dataMacMainTab[main].num == 0) {
    pos = base = dataMacMainTab[main].subTabIndex = dataMacTotal;
  } else {
    base = dataMacMainTab[main].subTabIndex;
    for (i = 0; i < dataMacMainTab[main].num && dataMacSubTabmem[base + i].id < mid; ++i) {
    }
    if (i < dataMacMainTab[main].num) {
      pos = base + i;
      if (dataMacSubTabmem[pos].id == mid) {
        dataMacSubTabmem[pos].refCount++;
        hwEnableIrq();
        return 0;
      }
    } else {
      pos = base + i;
    }
  }
  if (((1 << 16) | (5 << 8) | (0)) <= ((2 << 16) | (0 << 8) | (1)) ? (dataMacTotal < 1024) : 1) {
    for (i = 0; i < 512; ++i) {
      if (dataMacMainTab[i].subTabIndex > base) {
        dataMacMainTab[i].subTabIndex++;
      }
    }
    i = dataMacTotal - 1;
    for (; i >= pos; --i) {
      dataMacSubTabmem[i + 1] = dataMacSubTabmem[i];
    }
    dataMacSubTabmem[pos].id = mid;
    dataMacSubTabmem[pos].data = (u32)(macroaddr);
    dataMacSubTabmem[pos].refCount = 1;
    dataMacMainTab[main].num++;
    dataMacTotal++;
    hwEnableIrq();
    return 1;
  }
  hwEnableIrq();
  return 0;
}

bool dataRemoveMacro(u16 mid) {
  s32 main;
  s32 base;
  s32 i;
  hwDisableIrq();
  main = mid >> 6;
  if (dataMacMainTab[main].num != 0) {
    base = dataMacMainTab[main].subTabIndex;
    for (i = 0; i < dataMacMainTab[main].num && dataMacSubTabmem[base + i].id != mid; ++i) {
    }
    if (i < dataMacMainTab[main].num) {
      if (--dataMacSubTabmem[base + i].refCount == 0) {
        for (i = base + i + 1; i < dataMacTotal; ++i) {
          dataMacSubTabmem[i - 1] = dataMacSubTabmem[i];
        }
        for (i = 0; i < 512; ++i) {
          if (dataMacMainTab[i].subTabIndex > base) {
            --dataMacMainTab[i].subTabIndex;
          }
        }
        --dataMacMainTab[main].num;
        --dataMacTotal;
      }
    }
  }
  hwEnableIrq();
  return 0;
}

MSTEP *dataGetMacro(u16 mid) {
    extern void* sndBSearch(void* key, void* base, s32 num, s32 len, SND_COMPARE cmp);
    extern s32 maccmp(void *first_cmp_rec_ptr, void *second_cmp_rec_ptr);



  msx_st_dataGetMacro_main = mid >> 6;
  if (dataMacMainTab[msx_st_dataGetMacro_main].num != 0) {
    msx_st_dataGetMacro_base = dataMacMainTab[msx_st_dataGetMacro_main].subTabIndex;
    msx_st_dataGetMacro_key.id = mid;
    if ((msx_st_dataGetMacro_result = (u32)(MAC_SUBTAB *)sndBSearch(&msx_st_dataGetMacro_key, &dataMacSubTabmem[msx_st_dataGetMacro_base], dataMacMainTab[msx_st_dataGetMacro_main].num,
                                           sizeof(MAC_SUBTAB), maccmp)) != 0) {
      return (MSTEP *)F5_PTR(void, ((MAC_SUBTAB *)msx_st_dataGetMacro_result)->data);
    }
  }
  return NULL;
}

bool dataInsertFX(u16 gid, struct FX_TAB *fx, u16 fxNum) {
  long i;
  for (i = 0; i < dataFXGroupNum && dataFXGroups[i].gid != gid; ++i) {
  }
  if (i == dataFXGroupNum) {
    if (dataFXGroupNum < 32) {
      hwDisableIrq();
      dataFXGroups[dataFXGroupNum].gid = gid;
      dataFXGroups[dataFXGroupNum].fxNum = fxNum;
      dataFXGroups[dataFXGroupNum].fxTab = (u32)fx;
      for (i = 0; i < fxNum; ++i, fx++) {
        fx->vGroup = 31;
      }
      dataFXGroupNum++;
      hwEnableIrq();
      return 1;
    }
  }
  return 0;
}

bool dataRemoveFX(u16 gid) {
  long i;
  long j;
  for (i = 0; i < dataFXGroupNum && dataFXGroups[i].gid != gid; ++i) {
  }
  if (i != dataFXGroupNum) {
      hwDisableIrq();
      for (j = i + 1; j < dataFXGroupNum; j++) {
        dataFXGroups[j - 1] = dataFXGroups[j];
      }
      --dataFXGroupNum;
      hwEnableIrq();
    return 1;
  }
  return 0;
}

s32 dataGetSample(u16 sid, SAMPLE_INFO *newsmp) {
    extern void *sndBSearch(void *key, void *base, s32 num, s32 len, SND_COMPARE cmp);
    extern s32 smpcmp(void *a, void *b);
    extern SDIR_ENTRY_RS dataSmpSDirs[256];
    extern SDIR_ENTRY_RS msx_st_dataGetSample_key;
    extern SDIR_ENTRY_RS *msx_st_dataGetSample_result;
    extern SAMPLE_HEADER *msx_st_dataGetSample_sheader;

    msx_st_dataGetSample_key.id = sid;
    if ((msx_st_dataGetSample_result = (SDIR_ENTRY_RS *)sndBSearch(
             &msx_st_dataGetSample_key, dataSmpSDirs, dataSmpSDirNum, sizeof(SDIR_ENTRY_RS), smpcmp)) != 0) {
        msx_st_dataGetSample_sheader = (SAMPLE_HEADER *)msx_st_dataGetSample_result->data;
        newsmp->info = msx_st_dataGetSample_sheader->info;
        newsmp->addr = msx_st_dataGetSample_result->base;
        newsmp->offset = 0;
        newsmp->loop = msx_st_dataGetSample_sheader->loopOffset;
        newsmp->length = msx_st_dataGetSample_sheader->length & 0xffffff;
        newsmp->loopLength = msx_st_dataGetSample_sheader->loopLength;
        newsmp->compType = msx_st_dataGetSample_sheader->length >> 24;
        return 0;
    }
    return -1;
}

void *dataGetCurve(u16 cid) {
    extern void* sndBSearch(void* key, void* base, s32 num, s32 len, SND_COMPARE cmp);
    extern s32 curvecmp(void *first_cmp_rec_ptr, void *second_cmp_rec_ptr);



  msx_st_dataGetCurve_key.id = cid;
  if ((msx_st_dataGetCurve_result =
           (u32)(DATA_TAB *)sndBSearch(&msx_st_dataGetCurve_key, dataCurveTab, dataCurveNum, sizeof(DATA_TAB), curvecmp))) {
    return F5_PTR(void, ((DATA_TAB *)msx_st_dataGetCurve_result)->data);
  }
  return NULL;
}

void *dataGetKeymap(u16 cid) {
    extern void* sndBSearch(void* key, void* base, s32 num, s32 len, SND_COMPARE cmp);
    extern s32 curvecmp(void *first_cmp_rec_ptr, void *second_cmp_rec_ptr);



  msx_st_dataGetKeymap_key.id = cid;
  if ((msx_st_dataGetKeymap_result =
           (u32)(DATA_TAB *)sndBSearch(&msx_st_dataGetKeymap_key, dataKeymapTab, msx_dataKeymapNum, sizeof(DATA_TAB), curvecmp))) {
    return F5_PTR(void, ((DATA_TAB *)msx_st_dataGetKeymap_result)->data);
  }
  return NULL;
}

void *dataGetLayer(u16 cid, u16 *n) {
    extern void* sndBSearch(void* key, void* base, s32 num, s32 len, SND_COMPARE cmp);
    extern s32 layercmp(void *first_cmp_rec_ptr, void *second_cmp_rec_ptr);



  msx_st_dataGetLayer_key.id = cid;
  if ((msx_st_dataGetLayer_result = (u32)(LAYER_TAB *)sndBSearch(&msx_st_dataGetLayer_key, dataLayerTab, dataLayerNum, sizeof(LAYER_TAB),
                                        layercmp))) {
    *n = ((LAYER_TAB *)msx_st_dataGetLayer_result)->num;
    return F5_PTR(void, ((LAYER_TAB *)msx_st_dataGetLayer_result)->data);
  }
  return NULL;
}

FX_TAB *dataGetFX(u16 fid) {
    extern void* sndBSearch(void* key, void* base, s32 num, s32 len, SND_COMPARE cmp);
    extern int fxcmp(u16 *first_cmp_entry_ptr,u16 *second_cmp_entry_ptr);


  FX_TAB *ret;
  long i;
  msx_st_dataGetFX_key.id = fid;
  for (i = 0; i < dataFXGroupNum; ++i) {
    if ((ret = (FX_TAB *)sndBSearch(&msx_st_dataGetFX_key, F5_PTR(FX_TAB, dataFXGroups[i].fxTab), dataFXGroups[i].fxNum,
                                    sizeof(FX_TAB), fxcmp))) {
      return ret;
    }
  }
  return NULL;
}

void dataInit(void) {
    long i;
    dataSmpSDirNum = 0;
    dataCurveNum = 0;
    msx_dataKeymapNum = 0;
    dataLayerNum = 0;
    dataFXGroupNum = 0;
    dataMacTotal = 0;
    for (i = 0; i < 512; ++i) {
        dataMacMainTab[i].num = 0;
        dataMacMainTab[i].subTabIndex = 0;
    }
    hwInitSampleMem();
}

s32 func_80089a80(void *arg0, void *arg1) {
    return (*(u16 *)((s8 *)(arg0) + (4))) - (*(u16 *)((s8 *)(arg1) + (4)));
}

s32 func_80089a90(void *arg0, void *arg1) {
    return (*(u16 *)((s8 *)(arg0) + (8))) - (*(u16 *)((s8 *)(arg1) + (8)));
}

s32 func_80089aa0(void *arg0, void *arg1) {
    return (*(u16 *)((s8 *)(arg0) + (4))) - (*(u16 *)((s8 *)(arg1) + (4)));
}

s32 func_80089ab0(void *arg0, void *arg1) {
    return (*(u16 *)((s8 *)(arg0) + (4))) - (*(u16 *)((s8 *)(arg1) + (4)));
}

s32 func_80089ac0(u16 *arg0, u16 *arg1) {
    return *arg0 - *arg1;
}
