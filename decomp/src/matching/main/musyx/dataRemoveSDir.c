#include "musyx_types.h"
#include "types.h"

typedef struct SDIR_ENTRY_RS {
    u32 data;
    u32 base;
    u16 id;
    u16 refCount;
} SDIR_ENTRY_RS;

extern void hwDisableIrq(void);
extern void hwEnableIrq(void);
extern void hwRemoveSample(u32 data, u32 base);

extern s32 dataSmpSDirNum;
extern SDIR_ENTRY_RS dataSmpSDirs[256];

bool dataRemoveSDir(u16 sid) {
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
