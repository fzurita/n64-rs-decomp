#include "musyx_types.h"
#include "types.h"

typedef struct SDIR_ENTRY_RS {
    u32 data;
    u32 base;
    u16 id;
    u16 refCount;
} SDIR_ENTRY_RS;

extern void *sndBSearch(void *key, void *base, s32 num, s32 len, SND_COMPARE cmp);
extern s32 smpcmp(void *a, void *b);

extern s32 dataSmpSDirNum;
extern SDIR_ENTRY_RS dataSmpSDirs[256];
extern SDIR_ENTRY_RS msx_st_dataGetSample_key;
extern SDIR_ENTRY_RS *msx_st_dataGetSample_result;
extern SAMPLE_HEADER *msx_st_dataGetSample_sheader;

s32 dataGetSample(u16 sid, SAMPLE_INFO *newsmp) {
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
