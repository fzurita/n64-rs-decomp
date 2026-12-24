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
extern void hwPrepareSample(void **sdir_info, void **smp_data);

extern s32 dataSmpSDirNum;
extern SDIR_ENTRY_RS dataSmpSDirs[256];

bool dataInsertSDir(u16 sid, void *sdir_info, void *smp_data) {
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
