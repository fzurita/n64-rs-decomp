#include "musyx_types.h"
#include "types.h"

extern s32 dataSmpSDirNum;
extern s32 dataCurveNum;
extern s32 msx_dataKeymapNum;
extern s32 dataLayerNum;
extern s32 dataFXGroupNum;
extern s32 dataMacTotal;
extern MAC_MAINTAB dataMacMainTab[512];
extern void hwInitSampleMem(void);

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
