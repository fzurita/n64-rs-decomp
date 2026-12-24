#include "musyx_types.h"
#include "types.h"
#include "bfn_constants.h"

extern SEQ_INST_N64 msx_seq_instances[8];
extern u8 sndActive;
extern void hwDisableIrq(void);
extern void hwEnableIrq(void);
extern void seqVolume(u8 volume, u16 time, u32 seqId, u8 mode);
extern void seqContinue(u32 seqId);
extern void seqMute(u32 seqId, u32 mask1, u32 mask2);
extern void sndSeqSpeed(u32 seqId, u16 speedScale);
extern u32 seqPlaySong(u16 gid, u16 sid, void *arr, SND_PLAYPARA *pp, u8 irq);
extern u32 sndSeqPlay(u16 gid, u16 sid, void *arr, SND_PLAYPARA *pp);

static __inline__ u32 _seqGetPrivateId_n64(u32 seqId) {
  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqSpeed_inline(u32 seqId, u16 speedScale) {
  seqId = _seqGetPrivateId_n64(seqId);
  if (seqId != INVALID_HANDLE_U32) {
    if ((seqId & 0x80000000) == 0) {
      msx_seq_instances[seqId].speed = speedScale;
    } else {
      seqId &= ~0x80000000;
      msx_seq_instances[seqId].syncCrossU.flat.speed2 = speedScale;
      msx_seq_instances[seqId].syncCrossU.flat.xfFlags |= 0x20;
    }
  }
}

static __inline__ void _sndSeqVolume(u8 vol, u16 time, u32 seqId, u8 mode) {
  if (sndActive) {
    hwDisableIrq();
    seqVolume(vol, time, seqId, mode);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqContinue(u32 seqId) {
  if (sndActive) {
    hwDisableIrq();
    seqContinue(seqId);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqMute(u32 seqId, u32 mask1, u32 mask2) {
  if (sndActive) {
    hwDisableIrq();
    seqMute(seqId, mask1, mask2);
    hwEnableIrq();
  }
}

void seqCrossFade(SND_CROSSFADE *ci, u32 *new_seqId, u8 irq_call) {
  SND_PLAYPARA pp;
  u32 seqId;

  seqId = _seqGetPrivateId_n64(ci->seqId1);
  if (seqId == INVALID_HANDLE_U32) {
    return;
  }

  if ((ci->flags & 4) != 0) {
    msx_seq_instances[seqId].syncCrossU.syncCrossInfo = *(SND_CROSSFADE_N64 *)ci;
    msx_seq_instances[seqId].syncCrossU.flat.syncActive = 1;
    msx_seq_instances[seqId].syncCrossU.flat.syncSeqIdPtr = (u32)new_seqId;
    msx_seq_instances[seqId].syncCrossU.syncCrossInfo.flags &= ~4;
    *new_seqId = ci->seqId1 | 0x80000000;
    return;
  }

  if (irq_call) {
    if ((ci->flags & 1) != 0) {
      seqVolume(0, ci->time1, ci->seqId1, 2);
    } else if ((ci->flags & 0x40) != 0) {
      seqVolume(0, ci->time1, ci->seqId1, 3);
    } else {
      seqVolume(0, ci->time1, ci->seqId1, 1);
    }
  } else {
    if ((ci->flags & 1) != 0) {
      _sndSeqVolume(0, ci->time1, ci->seqId1, 2);
    } else if ((ci->flags & 0x40) != 0) {
      _sndSeqVolume(0, ci->time1, ci->seqId1, 3);
    } else {
      _sndSeqVolume(0, ci->time1, ci->seqId1, 1);
    }
  }

  if (new_seqId == NULL) {
    return;
  }

  if ((ci->flags & 2) != 0) {
    if (_seqGetPrivateId_n64(ci->seqId2) != INVALID_HANDLE_U32) {
      if (irq_call) {
        seqContinue(ci->seqId2);
        seqVolume(ci->vol2, ci->time2, ci->seqId2, 0);
        if ((ci->flags & 0x10) != 0) {
          seqMute(ci->seqId2, ci->trackMute2[0], ci->trackMute2[1]);
        }
        if ((ci->flags & 0x20) != 0) {
          _seqSpeed_inline(ci->seqId2, ci->speed2);
        }
      } else {
        _sndSeqContinue(ci->seqId2);
        _sndSeqVolume(ci->vol2, ci->time2, ci->seqId2, 0);
        if ((ci->flags & 0x10) != 0) {
          _sndSeqMute(ci->seqId2, ci->trackMute2[0], ci->trackMute2[1]);
        }
        if ((ci->flags & 0x20) != 0) {
          sndSeqSpeed(ci->seqId2, ci->speed2);
        }
      }
      *new_seqId = ci->seqId2;
    } else {
      *new_seqId = INVALID_HANDLE_U32;
    }
  } else {
    pp.flags = 4;
    if ((ci->flags & 8) != 0) {
      pp.flags |= 0x10;
    }
    if ((ci->flags & 0x20) != 0) {
      pp.flags |= 2;
      pp.speed = ci->speed2;
    }
    if ((ci->flags & 0x10) != 0) {
      pp.flags |= 1;
      pp.trackMute[0] = ci->trackMute2[0];
      pp.trackMute[1] = ci->trackMute2[1];
    }
    pp.volume.time = ci->time2;
    pp.volume.target = ci->vol2;
    pp.numFaded = 0;
    if (irq_call != 0) {
      if ((*new_seqId = seqPlaySong(ci->gid2, ci->sid2, F5_PTR(void, ci->arrfile2), &pp, 1)) != INVALID_HANDLE_U32 &&
          (ci->flags & 0x80) != 0) {
        seqMute(*new_seqId, 0, 0);
      }
    } else {
      if ((*new_seqId = sndSeqPlay(ci->gid2, ci->sid2, F5_PTR(void, ci->arrfile2), &pp)) != INVALID_HANDLE_U32 &&
          (ci->flags & 0x80) != 0) {
        _sndSeqMute(*new_seqId, 0, 0);
      }
    }
  }
}
