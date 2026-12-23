/* vlcanvasdata.h — the experiment's data model: the arrays and the
 * selection state that vldlk.cpp defines. Notes 16 §86, §105. */
#ifndef VLCANVASDATA_H
#define VLCANVASDATA_H

#include "vlrecords.h"
#include "vlfungraph.h"

extern int show_sign;           /* 1: symbols instead of pictures */
extern int creat_key;           /* the component being created (sic) */
extern int adjust_key;          /* the selected component's type */
extern int jie_dot_no;          /* the last junction id given out */
extern int just_obj_no;         /* the selected component's index */
extern HhzRec heihezi[100];
extern ZHU_SHI_S zhu_shi_s[100];
extern FtoObj fact_two_obj[200];
extern DdsRec fact_ddszkg[50];
extern DcjRec fact_dcjdq[50];
extern HdbRec fact_hdbzq[50];
extern DxRec dianxian[500];
extern DzRec dianzu[500];
extern F3Rec fact_3_15vbiao[200];
extern F3Rec fact_06_3abiao[200];
/* NOAH_HOST_PORT: the vendor's table is too small for very large circuits. */
#ifdef NOAH_HOST_PORT
#define BIANLIANG_MAX 2001
#else
#define BIANLIANG_MAX 501
#endif
extern BlRec bianliang_no[BIANLIANG_MAX];
extern int I;                   /* the number of equations */
extern int J;                   /* the number of unknowns */
extern double a[501][501];      /* a * answer = b, from index 1 */
extern double b[501];
extern double answer[501];
extern int over[501];           /* NK2_HLS_fun: the rows used as pivots */

#endif /* VLCANVASDATA_H */
