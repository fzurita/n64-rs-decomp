#ifndef RS_WORLD_H
#define RS_WORLD_H

/* Heightmap world, terrain collision, tile cache/lighting, sky, and water prototypes */
#include "types.h"
#include "rs_math.h"
#include "rs_types.h"

extern s32 DLight_Handler(void *, u32, void *);
extern s32 L3d_CheckZone(void *, f32, void *);
extern void L3d_LinkZones(F5Ptr32 *, u32);
extern void L3d_MarkTiles4000(f32, f32, f32, f32);
extern void L3d_MarkTiles8000(f32, f32, f32, f32);
extern void TileCache_Age(void);
extern void TileCache_Free(void);
extern void TileCache_Init(s32);
extern void TileCache_Touch(void *, f32);
extern s32 TileLight_AddToMap(void *, s32);
extern void TileLight_Bake(void *);
extern void TileLight_UpdateTile(void *);
extern void TileNorm_Corners(void *, WorldMap *);
extern void TileNorm_Middles(void *, WorldMap *);
extern void TileNorm_Rest(void *, WorldMap *);
extern void TileTexCache_Free(void);
extern void TileTexCache_Init(u32);
extern void TileTexCache_Reset(void);
extern void Water_DrawTile(void *);
extern void Water_Init(void *, u16);
extern Color4 *Water_TileLevel(void *);
extern void Water_Update(f32);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern f32 World_GetHeightEx(f32, f32, void *, void *);
extern s32 World_GetSurfaceType(f32, f32, void *);
extern s32 World_Handler(void *, u16, void *);
extern void World_Init(s32);
extern void World_InitTexAnims(u16);
extern s32 World_LineOfSight(void *, void *, void *, void *);
extern void World_SetDetail(f32, f32);
extern void World_SetViewAspect(f32);
extern void World_Shutdown(void);
extern void World_UpdateTexAnims(f32);
extern void coll_model_world_center_get(void *, void *);
extern s32 coll_ray_vs_model(void *, void *, void *, void *);
extern f32 coll_ray_vs_model_sphere_t(void *, Vec3f *, Vec3f *);
extern s32 sky_weather_actor_handler(void *, u16, void *);

#endif /* RS_WORLD_H */
