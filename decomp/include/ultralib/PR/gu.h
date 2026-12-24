#ifndef _GU_H_
#define _GU_H_

/* Clean-room N64 graphics utility (gu) prototypes. */

#include <PR/ultratypes.h>
#include <PR/mbi.h>

extern void guMtxIdent(Mtx *m);
extern void guMtxIdentF(float mf[4][4]);
extern void guMtxF2L(float mf[4][4], Mtx *m);
extern void guMtxL2F(float mf[4][4], Mtx *m);
extern void guMtxCatF(float mf[4][4], float nf[4][4], float res[4][4]);
extern void guMtxCatL(Mtx *m, Mtx *n, Mtx *res);
extern void guMtxXFMF(float mf[4][4], float x, float y, float z, float *ox, float *oy, float *oz);
extern void guMtxXFML(Mtx *m, float x, float y, float z, float *ox, float *oy, float *oz);
extern void guScale(Mtx *m, float x, float y, float z);
extern void guScaleF(float mf[4][4], float x, float y, float z);
extern void guPerspective(Mtx *m, u16 *perspNorm, float fovy, float aspect, float near, float far, float scale);
extern void guPerspectiveF(float mf[4][4], u16 *perspNorm, float fovy, float aspect, float near, float far, float scale);
extern float sinf(float angle);
extern float cosf(float angle);
extern float __sinf(float angle);
extern float __cosf(float angle);

#endif /* _GU_H_ */
