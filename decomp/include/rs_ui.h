#ifndef RS_UI_H
#define RS_UI_H

/* Fonts, strings, subtitles, and HUD prototypes */
#include "types.h"
#include "rs_math.h"
#include "rs_types.h"

extern void *FontFade_Create(s32, void *, s32, s32, s32, s32);
extern FontLayer *FontFade_GetBack(void *);
extern FontLayer *FontFade_GetFront(void *);
extern u8 FontFade_IsBusy(void *);
extern u8 FontFade_SetText(void *, void *);
extern void FontFade_Update(void *, f32, f32);
extern void *FontGlow_Create(u16, u8, u16, s16, s16, u8, f32);
extern u8 FontGlow_IsIdle(void *);
extern void FontGlow_Start(void *, s32, u8);
extern void FontGlow_StartErase(void *);
extern u8 FontGlow_Update(void *, f32);
extern void Font_AddLayersToPool(s32, s32);
extern f32 Font_CentreLayer(u16, u16, f32);
extern void Font_ClearTabStops(u32);
extern void Font_Detach(u32);
extern u16 Font_GetAlphaMaterial(s32, u8);
extern u8 *Font_GetCharMap(u8);
extern F5_RET_ABI(u8, s16) Font_GetCharWidth(s32, u8);
extern s16 Font_GetHeight(s32);
extern void *Font_GetLayer(u32, u16);
extern s16 Font_GetLineAdvance(s32);
extern u16 Font_GetSolidMaterial(s32, u8);
extern void Font_InitAll(void);
extern void Font_Layout(u16, void *, s32, const void *, s32, s32);
extern void Font_Load(void *, u16, u16, u16);
extern void Font_SetLayerAlpha(s32, u16, u8);
extern void Font_SetLayerColour(s32, s32, void *);
extern void Font_SetLayoutMode(s32, s32, s32);
extern void Font_SetLineOffsetFn(void *);
extern void Font_SetTabStops(u32, void *, u8);
extern void *Font_SetText(u16, void *, u16, s16, s16);
extern void Hud_SetupFace(void *, void *, u8);
extern void *LayerPool_BuildDrawList(void *);
extern void *LayerPool_Create(s32);
extern void LayerPool_SetPriority(void *, s32, u8);
extern void LayerPool_SetVisible(void *, void *, s8);
extern u8 Secondary_GetAmmo(void);
extern u8 Secondary_IsType4Active(void);
extern void Subtitles_Clear(void);
extern void Subtitles_Draw(void *);
extern void Subtitles_Init(void);
extern void Subtitles_SetPosition(s16, s16);
extern void Subtitles_Show(u16, s32);
extern void Subtitles_Shutdown(void);
extern void Subtitles_Update(f32);
extern void TextRes_DecodeSay(s32);
extern u8 *TextRes_GetSayString(u16);
extern s32 TextRes_LoadGame(void *);
extern s32 TextRes_LoadSay(void *);
extern void hud_craft_actor_create(void);
extern void hud_craft_actor_message(void);
extern void hud_craft_color_set(void *, f32);
extern void hud_craft_script_a(void);
extern void hud_craft_script_b(void *);
extern void hud_set_cockpit_face_tex(void *, u16, u8 *);
extern u8 hud_target_craft_state(s32);
extern void hud_target_emitter_cleanup(void);
extern u8 hud_target_entry_init(s32, s32, s32, s32);
extern void hud_target_entry_reset(void);
extern void hud_target_entry_update(void);
extern void hud_target_fire(s32, u16, void *, void *, s32, u16, u16);
extern void hud_target_reticle_update(s32, void *, void *);
extern u8 hud_target_update(s32, f32, void *, void *, u8, void *, u16);
extern void hud_target_visibility(void);
extern void string_table_free(void);
extern char *string_table_get(s32);
extern void terrain_tex_cache_init(s32);
extern void ui_layer_list_insert_sorted(void *, void *, u8);
extern u8 ui_layer_list_is_visible(void *, FontLayer *);
extern void ui_layer_list_remove(void *, void *);

#endif /* RS_UI_H */
