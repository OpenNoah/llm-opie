/* vlfactdata.cpp — the vendor's free-function file for the experiment
 * data (0x58BE80..0x5A8DC0): the meters' terminals, the circuit solver,
 * the record compaction, the component pictures, new_all_data, and the
 * program variables (str_bl_to_str, dingyibl). */
#include <qstringlist.h>
#include "vlallbl.h"
#include <math.h>
#include <qiconview.h>
#include <qimage.h>
#include <qpen.h>
#include <stdlib.h>
#include "vlcanvasdata.h"
#include "vlfact.h"
#include <stdio.h>
#include <qobject.h>
#include <qstring.h>
#include <qregexp.h>
#include "vlmath.h"
#include <sys/time.h>
#include <string.h>
#include "vlpainter.h"
#include "nk2pub.h"

void write_hls();
void auto_make_dotxy();
int random(int);                /* vlmath.cpp */

void initPuTongFuTeBiaoJieXianZhu(int i)
{
    if (fact_3_15vbiao[i].w32 == 1) {           /* +32 — the type getType() wrote */
        fact_3_15vbiao[i].w44 = -18; fact_3_15vbiao[i].w48 = 25;              /* +44/+48 */
        fact_3_15vbiao[i].w68 = 3;    fact_3_15vbiao[i].w72 = 25;             /* +68/+72 */
        fact_3_15vbiao[i].w80 = 16;   fact_3_15vbiao[i].w84 = 25;             /* +80/+84 */
    } else {
        fact_3_15vbiao[i].w44 = 18;  fact_3_15vbiao[i].w48 = 25;              /* +44/+48 */
        fact_3_15vbiao[i].w68 = -3;   fact_3_15vbiao[i].w72 = 25;             /* +68/+72 */
        fact_3_15vbiao[i].w80 = -18;  fact_3_15vbiao[i].w84 = 25;             /* +80/+84 */
    }
}

void initPuTongAnPeiBiaoJieXianZhu(int i)
{
    if (fact_06_3abiao[i].w32 == 1) {           /* +32 — the type */
        fact_06_3abiao[i].w44 = -18; fact_06_3abiao[i].w48 = 25;              /* +44/+48 */
        fact_06_3abiao[i].w68 = 16;   fact_06_3abiao[i].w72 = 25;             /* +68/+72 */
        fact_06_3abiao[i].w80 = 3;    fact_06_3abiao[i].w84 = 25;             /* +80/+84 */
    } else {
        fact_06_3abiao[i].w44 = 18;  fact_06_3abiao[i].w48 = 25;              /* +44/+48 */
        fact_06_3abiao[i].w68 = -18; fact_06_3abiao[i].w72 = 25;              /* +68/+72 */
        fact_06_3abiao[i].w80 = -4;  fact_06_3abiao[i].w84 = 25;              /* +80/+84 */
    }
}

void initWeiAnBiaoJieXianZhu(int i)
{
    if (fact_two_obj[i].flag == 2) {
        fact_two_obj[i].pt1[0][0] = 17;  fact_two_obj[i].pt1[0][1] = 25;  fact_two_obj[i].pt2[0][0] = -18; fact_two_obj[i].pt2[0][1] = 25;   /* +40/44, +104/108 */
        fact_two_obj[i].pt1[1][0] = 17;  fact_two_obj[i].pt1[1][1] = 25;  fact_two_obj[i].pt2[1][0] = -18; fact_two_obj[i].pt2[1][1] = 25;   /* +48/52, +112/116 */
    } else {
        fact_two_obj[i].pt1[0][0] = -18; fact_two_obj[i].pt1[0][1] = 25;  fact_two_obj[i].pt2[0][0] = 17;  fact_two_obj[i].pt2[0][1] = 25;
        fact_two_obj[i].pt1[1][0] = -18; fact_two_obj[i].pt1[1][1] = 25;  fact_two_obj[i].pt2[1][0] = 17;  fact_two_obj[i].pt2[1][1] = 25;
    }
}

void make_fun_graph_bitmap(int i)
{
    /* @0x58C01C (8 B): a no-op in the vendor (`jr ra`); the parameter
     * is unused. */
    (void)i;
}

void NK2_Write_hls()
{
    /* @0x58C024 (28 B): a tail jump to write_hls. */
    write_hls();
}

/* @0x58C040 (1168 B): solve a[1..I][1..J] * answer = b by Gauss-Jordan
 * elimination with full pivoting. over[] lists the rows already used as
 * pivots (zero-terminated), xh[row] the column solved by that row. The
 * search for a new pivot row ends when every remaining element is 0;
 * columns without a pivot keep their old answer[]. */
void NK2_HLS_fun()
{
    int xh[501];
    int col, k, row, j, i;
    double max, piv, t;

    memset(xh, 0, sizeof(xh));
    memset(over, 0, (I + 1) * sizeof(int));
    while (1) {
        max = 0;
        piv = 0;
        for (i = 1; i <= I; i++) {
            for (j = 1; over[j] != 0; j++)
                if (over[j] == i)
                    break;
            if (over[j] != i) {
                for (j = 1; j <= J; j++) {
                    if (fabs(a[i][j]) >= max) {
                        max = fabs(a[i][j]);
                        row = i;
                        piv = a[i][j];
                        col = j;
                    }
                }
            }
        }
        if (max == 0) {
            for (i = 0; i < I; i++)
                answer[xh[i + 1]] = b[i + 1];
            return;
        }
        t = 1.0 / piv;
        for (i = 1; i <= I; i++) {
            if (over[i] == 0) {
                over[i] = row;
                break;
            }
        }
        for (j = 1; j <= J; j++) {
            if (j == col) {
                a[row][col] = 1.0;
                xh[row] = col;
            } else if (a[row][j] != 0) {
                a[row][j] = t * a[row][j];
            }
        }
        if (b[row] != 0)
            b[row] = t * b[row];
        for (i = 1; i <= I; i++) {
            if (i != row) {
                t = a[i][col];
                if (t != 0) {
                    for (j = 1; j <= J; j++) {
                        if (a[row][j] != 0) {
                            if (a[row][j] != 1.0)
                                a[i][j] = a[i][j] - t * a[row][j];
                            else
                                a[i][j] = a[i][j] - t;
                        }
                    }
                    if (b[row] != 0)
                        b[i] = b[i] - t * b[row];
                }
            }
        }
    }
}

/* Nobody calls these four; the names are ours. The first two write the solver's state to a file, the third prints a time. */
void write_hls_answer(const char* path)
{
    FILE* fp = fopen(path, "wb");
    if (fp) {
        fprintf(fp, "    %s\t%s\t%s\n", "b[]", "over[]", "answer[]");
        for (int i = 0; i < 501; i++)
            fprintf(fp, "%03d: %f\t%d\t%f\n", i, b[i], over[i], answer[i]);
        fclose(fp);
    }
}

void write_hls_a(const char* path)
{
    FILE* fp = fopen(path, "wb");
    if (fp) {
        for (int i = 0; i < 501; i++)
            for (int j = 0; j < 501; j++)
                if (a[i][j] != 0)
                    fprintf(fp, "(%d,%d):%f\n", i, j, a[i][j]);
        fclose(fp);
    }
}

void print_time(const char* name, timeval t1, timeval t2)
{
    float ms = ((float)(t2.tv_sec * 1000000 + t2.tv_usec) - (float)(t1.tv_sec * 1000000 + t1.tv_usec)) / 1000.0f;
    printf("........%s: %f ms\n", name, ms);
}

/* Gives all parts the terminals and the size of their type again (loadFactImage and create* set the same). */
#define SETPT(p, a, b)  fact_two_obj[i].p[0] = a, fact_two_obj[i].p[1] = b
void reset_dotxy()
{
    int i;
    for (i = 0; i < 200; i++) {
        if (fact_two_obj[i].flag == 0)
            break;
        switch (fact_two_obj[i].type) {
            case 1:
                SETPT(pt3[0], 29, 10); SETPT(pt3[1], 29, 10);
                SETPT(pt3[2], 10, 29); SETPT(pt3[3], 10, 29);
                SETPT(pt3[4], 29, 10); SETPT(pt3[5], 29, 10);
                SETPT(pt3[6], 10, 29); SETPT(pt3[7], 10, 29);
                SETPT(pt1[0], -30, 0); SETPT(pt2[0], 29, 0);
                SETPT(pt1[1], -30, 0); SETPT(pt2[1], 29, 0);
                break;
            case 2:
                SETPT(pt3[0], 41, 36); SETPT(pt3[1], 41, 36);
                SETPT(pt3[2], 36, 41); SETPT(pt3[3], 36, 41);
                SETPT(pt3[4], 41, 36); SETPT(pt3[5], 41, 36);
                SETPT(pt3[6], 36, 41); SETPT(pt3[7], 36, 41);
                SETPT(pt1[0], -31, -34); SETPT(pt2[0], 27, -34);
                SETPT(pt1[1], -25, 0); SETPT(pt2[1], 23, 0);
                break;
            case 4:
                SETPT(pt3[0], 36, 35);
                if (fact_two_obj[i].flag == 1) {
                    SETPT(pt1[0], -16, 30); SETPT(pt2[0], 18, 30);
                    SETPT(pt1[1], -16, 30); SETPT(pt2[1], 18, 30);
                } else if (fact_two_obj[i].flag == 2) {
                    SETPT(pt1[0], 18, 30); SETPT(pt2[0], -16, 30);
                    SETPT(pt1[1], 18, 30); SETPT(pt2[1], -16, 30);
                    SETPT(pt1[2], 18, 30); SETPT(pt2[2], -16, 30);
                }
                break;
            case 5:
                SETPT(pt3[0], 36, 35); SETPT(pt3[1], 36, 35);
                if (fact_two_obj[i].flag == 1) {
                    SETPT(pt1[0], -16, 30); SETPT(pt2[0], 18, 30);
                    SETPT(pt1[1], -16, 30); SETPT(pt2[1], 18, 30);
                } else if (fact_two_obj[i].flag == 2) {
                    SETPT(pt1[0], 18, 30); SETPT(pt2[0], -16, 30);
                    SETPT(pt1[1], 18, 30); SETPT(pt2[1], -16, 30);
                    SETPT(pt1[2], 18, 30); SETPT(pt2[2], -16, 30);
                }
                break;
            case 6:
                SETPT(pt3[0], 34, 30); SETPT(pt3[1], 34, 30);
                SETPT(pt3[2], 30, 34); SETPT(pt3[3], 30, 34);
                SETPT(pt3[4], 34, 30); SETPT(pt3[5], 34, 30);
                SETPT(pt3[6], 30, 34); SETPT(pt3[7], 30, 34);
                SETPT(pt1[0], -15, 9); SETPT(pt2[0], 19, 9);
                SETPT(pt1[1], -25, 0); SETPT(pt2[1], 25, 0);
                break;
            case 7:
                SETPT(pt3[0], 47, 28); SETPT(pt3[1], 47, 28);
                SETPT(pt3[2], 28, 47); SETPT(pt3[3], 28, 47);
                SETPT(pt3[4], 47, 28); SETPT(pt3[5], 47, 28);
                SETPT(pt3[6], 28, 47); SETPT(pt3[7], 28, 47);
                SETPT(pt1[0], -36, 16); SETPT(pt2[0], 33, 16);
                SETPT(pt1[1], -36, 16); SETPT(pt2[1], 33, 16);
                break;
            case 8:
                SETPT(pt3[0], 34, 7); SETPT(pt3[1], 34, 7);
                SETPT(pt3[2], 7, 34); SETPT(pt3[3], 7, 34);
                SETPT(pt3[4], 34, 7); SETPT(pt3[5], 34, 7);
                SETPT(pt3[6], 7, 34); SETPT(pt3[7], 7, 34);
                SETPT(pt1[0], -28, 0); SETPT(pt2[0], 28, 0);
                SETPT(pt1[1], -28, 0); SETPT(pt2[1], 28, 0);
                break;
            case 13:
                SETPT(pt3[0], 35, 11); SETPT(pt3[1], 35, 11);
                SETPT(pt3[2], 11, 35); SETPT(pt3[3], 11, 35);
                SETPT(pt3[4], 35, 11); SETPT(pt3[5], 35, 11);
                SETPT(pt3[6], 11, 35); SETPT(pt3[7], 11, 35);
                SETPT(pt1[0], -28, 1); SETPT(pt2[0], 27, 1);
                SETPT(pt1[1], -28, 1); SETPT(pt2[1], 27, 1);
                break;
            case 14:
                SETPT(pt3[0], 43, 32); SETPT(pt3[1], 43, 32);
                SETPT(pt3[2], 32, 43); SETPT(pt3[3], 32, 43);
                SETPT(pt3[4], 43, 32); SETPT(pt3[5], 43, 32);
                SETPT(pt3[6], 32, 43); SETPT(pt3[7], 32, 43);
                SETPT(pt1[0], -39, -14); SETPT(pt2[0], -39, 16);
                SETPT(pt1[1], 0, -30); SETPT(pt2[1], 0, 30);
                break;
            case 21:
                SETPT(pt3[0], 42, 13); SETPT(pt3[1], 42, 13);
                SETPT(pt3[2], 13, 42); SETPT(pt3[3], 13, 42);
                SETPT(pt3[4], 42, 13); SETPT(pt3[5], 42, 13);
                SETPT(pt3[6], 13, 42); SETPT(pt3[7], 13, 42);
                SETPT(pt1[0], -44, 0); SETPT(pt2[0], 43, 0);
                SETPT(pt1[1], -44, 0); SETPT(pt2[1], 43, 0);
                break;
            case 22:
                SETPT(pt3[0], 40, 38); SETPT(pt3[1], 40, 38);
                SETPT(pt3[2], 40, 38); SETPT(pt3[3], 40, 38);
                SETPT(pt1[0], -32, -37); SETPT(pt2[0], 24, -32);
                SETPT(pt1[1], -12, 0); SETPT(pt2[1], 12, 0);
                break;
            case 23:
                SETPT(pt3[0], 47, 18); SETPT(pt3[1], 47, 18);
                SETPT(pt3[2], 18, 47); SETPT(pt3[3], 18, 47);
                SETPT(pt3[4], 47, 18); SETPT(pt3[5], 47, 18);
                SETPT(pt3[6], 18, 47); SETPT(pt3[7], 18, 47);
                SETPT(pt1[0], -48, 0); SETPT(pt2[0], 48, 0);
                SETPT(pt1[1], -48, 0); SETPT(pt2[1], 48, 0);
                break;
            case 24:
                SETPT(pt3[0], 50, 49); SETPT(pt3[1], 50, 49);
                SETPT(pt3[2], 50, 49); SETPT(pt3[3], 50, 49);
                SETPT(pt1[0], -35, -27); SETPT(pt2[0], 30, -42);
                SETPT(pt1[1], -35, 0); SETPT(pt2[1], 35, 0);
                break;
            case 25:
                SETPT(pt3[0], 20, 40); SETPT(pt3[1], 20, 40);
                SETPT(pt3[2], 40, 20); SETPT(pt3[3], 40, 20);
                SETPT(pt3[4], 20, 40); SETPT(pt3[5], 20, 40);
                SETPT(pt3[6], 40, 20); SETPT(pt3[7], 40, 20);
                SETPT(pt1[0], -8, -34); SETPT(pt2[0], 8, -34);
                SETPT(pt1[1], -8, 0); SETPT(pt2[1], 8, 0);
                break;
            case 52:
                SETPT(pt3[0], 60, 54); SETPT(pt3[1], 60, 54);
                if (fact_two_obj[i].flag == 1) {
                    SETPT(pt1[0], -36, 50); SETPT(pt2[0], 34, 50);
                    SETPT(pt1[1], -36, 50); SETPT(pt2[1], 34, 50);
                } else if (fact_two_obj[i].flag == 2) {
                    SETPT(pt1[0], 34, 50); SETPT(pt2[0], -36, 50);
                    SETPT(pt1[1], 34, 50); SETPT(pt2[1], -36, 50);
                    SETPT(pt1[2], 34, 50); SETPT(pt2[2], -36, 50);
                }
                break;
            case 53:
                SETPT(pt3[0], 36, 35); SETPT(pt1[0], -16, 30);
                SETPT(pt2[0], 18, 30); SETPT(pt1[1], -16, 30);
                SETPT(pt2[1], 18, 30);
                break;
            case 54:
                SETPT(pt3[0], 156, 160); SETPT(pt3[1], 156, 160);
                SETPT(pt3[2], 156, 160); SETPT(pt3[3], 156, 160);
                SETPT(pt3[4], 156, 160); SETPT(pt3[5], 156, 160);
                SETPT(pt3[6], 156, 160); SETPT(pt3[7], 156, 160);
                SETPT(pt1[0], 148, 85); SETPT(pt2[0], 148, 120);
                SETPT(pt1[1], 148, 85); SETPT(pt2[1], 148, 120);
                break;
            case 61:
                SETPT(pt3[0], 41, 19); SETPT(pt3[1], 41, 19);
                SETPT(pt3[2], 19, 41); SETPT(pt3[3], 19, 41);
                SETPT(pt3[4], 41, 19); SETPT(pt3[5], 41, 19);
                SETPT(pt3[6], 19, 41); SETPT(pt3[7], 19, 41);
                SETPT(pt1[0], -41, 0); SETPT(pt2[0], 40, 0);
                SETPT(pt1[1], -24, 0); SETPT(pt2[1], 21, 0);
                break;
            case 62:
                SETPT(pt3[0], 43, 45); SETPT(pt3[1], 43, 45);
                SETPT(pt3[2], 45, 43); SETPT(pt3[3], 45, 43);
                SETPT(pt3[4], 43, 45); SETPT(pt3[5], 43, 45);
                SETPT(pt3[6], 45, 43); SETPT(pt3[7], 45, 43);
                SETPT(pt1[0], -28, -38); SETPT(pt2[0], 30, -38);
                SETPT(pt1[1], -18, 0); SETPT(pt2[1], 16, 0);
                break;
            case 82:
                SETPT(pt3[0], 33, 8); SETPT(pt3[1], 33, 8);
                SETPT(pt3[2], 8, 33); SETPT(pt3[3], 8, 33);
                SETPT(pt3[4], 33, 8); SETPT(pt3[5], 33, 8);
                SETPT(pt3[6], 8, 33); SETPT(pt3[7], 8, 33);
                SETPT(pt1[0], -26, 0); SETPT(pt2[0], 28, 0);
                SETPT(pt1[1], -26, 0); SETPT(pt2[1], 28, 0);
                break;
            case 83:
                SETPT(pt3[0], 42, 6); SETPT(pt3[1], 42, 6);
                SETPT(pt3[2], 6, 42); SETPT(pt3[3], 6, 42);
                SETPT(pt3[4], 42, 6); SETPT(pt3[5], 42, 6);
                SETPT(pt3[6], 6, 42); SETPT(pt3[7], 6, 42);
                SETPT(pt1[0], -36, 0); SETPT(pt2[0], 36, 0);
                SETPT(pt1[1], -36, 0); SETPT(pt2[1], 36, 0);
                break;
            case 84:
                SETPT(pt3[0], 52, 72); SETPT(pt3[1], 52, 72);
                SETPT(pt3[2], 72, 52); SETPT(pt3[3], 72, 52);
                SETPT(pt3[4], 52, 72); SETPT(pt3[5], 52, 72);
                SETPT(pt3[6], 72, 52); SETPT(pt3[7], 72, 52);
                SETPT(pt1[0], -23, -71); SETPT(pt2[0], 22, -71);
                SETPT(pt1[1], -23, -71); SETPT(pt2[1], 22, -71);
                break;
            case 85:
                SETPT(pt3[0], 53, 138); SETPT(pt3[1], 53, 138);
                SETPT(pt3[2], 138, 53); SETPT(pt3[3], 138, 53);
                SETPT(pt3[4], 53, 138); SETPT(pt3[5], 53, 138);
                SETPT(pt3[6], 138, 53); SETPT(pt3[7], 138, 53);
                SETPT(pt1[0], 52, -110); SETPT(pt2[0], 52, 114);
                SETPT(pt1[1], 52, -110); SETPT(pt2[1], 52, 114);
                break;
            case 91:
                SETPT(pt3[0], 45, 44); SETPT(pt3[1], 45, 44);
                SETPT(pt3[2], 45, 44); SETPT(pt3[3], 45, 44);
                SETPT(pt3[4], 45, 44); SETPT(pt3[5], 45, 44);
                SETPT(pt3[6], 45, 44); SETPT(pt3[7], 45, 44);
                SETPT(pt1[0], 40, -31); SETPT(pt2[0], 40, 22);
                SETPT(pt1[1], 40, -31); SETPT(pt2[1], 40, 22);
                break;
            case 92:
                SETPT(pt3[0], 135, 44); SETPT(pt3[1], 135, 44);
                SETPT(pt3[2], 135, 44); SETPT(pt3[3], 135, 44);
                SETPT(pt3[4], 135, 44); SETPT(pt3[5], 135, 44);
                SETPT(pt3[6], 135, 44); SETPT(pt3[7], 135, 44);
                SETPT(pt1[0], 126, -39); SETPT(pt2[0], 126, 40);
                SETPT(pt1[1], 126, -39); SETPT(pt2[1], 126, 40);
                break;
            case 93:
                SETPT(pt3[0], 83, 57); SETPT(pt3[1], 83, 57);
                SETPT(pt3[2], 83, 57); SETPT(pt3[3], 83, 57);
                SETPT(pt3[4], 83, 57); SETPT(pt3[5], 83, 57);
                SETPT(pt3[6], 83, 57); SETPT(pt3[7], 83, 57);
                SETPT(pt1[0], 6, 67); SETPT(pt2[0], -13, 94);
                SETPT(pt1[1], 6, 67); SETPT(pt2[1], -13, 94);
                break;
            case 94:
            case 95:
                SETPT(pt3[0], 83, 57); SETPT(pt3[1], 83, 57);
                SETPT(pt3[2], 83, 57); SETPT(pt3[3], 83, 57);
                SETPT(pt3[4], 83, 57); SETPT(pt3[5], 83, 57);
                SETPT(pt3[6], 83, 57); SETPT(pt3[7], 83, 57);
                SETPT(pt1[0], 3, 72); SETPT(pt2[0], -13, 94);
                SETPT(pt1[1], 3, 72); SETPT(pt2[1], -13, 94);
                break;
        }
    }
    for (i = 0; i < 200; i++) {
        if (fact_06_3abiao[i].w32 == 0)
            break;
        if (fact_06_3abiao[i].w32 == 1) {
            fact_06_3abiao[i].w44 = -37; fact_06_3abiao[i].w48 = 50;
            fact_06_3abiao[i].w68 = 33;  fact_06_3abiao[i].w72 = 50;
            fact_06_3abiao[i].w80 = 6;   fact_06_3abiao[i].w84 = 50;
        } else if (fact_06_3abiao[i].w32 == 2) {
            fact_06_3abiao[i].w44 = 33;  fact_06_3abiao[i].w48 = 50;
            fact_06_3abiao[i].w68 = -37; fact_06_3abiao[i].w72 = 50;
            fact_06_3abiao[i].w80 = -8;  fact_06_3abiao[i].w84 = 50;
        }
    }
    for (i = 0; i < 200; i++) {
        if (fact_3_15vbiao[i].w32 == 0)
            break;
        if (fact_3_15vbiao[i].w32 == 1) {
            fact_3_15vbiao[i].w44 = -37; fact_3_15vbiao[i].w48 = 50;
            fact_3_15vbiao[i].w68 = 6;   fact_3_15vbiao[i].w72 = 50;
            fact_3_15vbiao[i].w80 = 33;  fact_3_15vbiao[i].w84 = 50;
        } else if (fact_3_15vbiao[i].w32 == 2) {
            fact_3_15vbiao[i].w44 = 33;  fact_3_15vbiao[i].w48 = 50;
            fact_3_15vbiao[i].w68 = -7;  fact_3_15vbiao[i].w72 = 50;
            fact_3_15vbiao[i].w80 = -37; fact_3_15vbiao[i].w84 = 50;
        }
    }
    auto_make_dotxy();
}
#undef SETPT

void deal_pic_data()
{
    /* Find the first free record below 200, free its image, then shift
     * the following 16-B records down until a free one has been copied.
     * The vendor copies with lwl/lwr (alignment unknown), which is what
     * GCC emits for memcpy on char* addresses (2026-12-19). */
    for (int i = 0; i < 200; i++) {
        if (pic[i].flag == 0) {
            if (pic[i].img) {
                delete pic[i].img;
                pic[i].img = 0;
            }
            for (int k = i; k < 200; k++) {
                pic[k] = pic[k + 1];
                if (pic[k + 1].flag == 0)
                    break;
            }
            return;
        }
    }
}

void free_all_data()
{
    /* The arrays hold QImage pointers; reading them as pointers gives the
     * vendor's branch layout (2026-12-19). */
    QImage** fg = (QImage**)fun_graph_map;
    QImage** fo = bmp_fact_two_obj;
    for (int i = 0; i < 10; i++) {
        if (fg[i]) {
            delete fg[i];
            fg[i] = 0;
        }
    }
    for (int i = 0; i < 200; i++) {
        if (fo[i]) {
            delete fo[i];
            fo[i] = 0;
        }
        if (pic[i].img) {      /* the 16-B entry's +0 field */
            delete pic[i].img;
            pic[i].img = 0;
        }
    }
}

/* Nobody calls it; name ours. Closes the gap in the curves: the first free one is overwritten by those after it. */
void deal_fun_graph_data()
{
    for (int i = 0; i < 9; i++) {
        if (fun_graph[i].inUse == 0) {
            if (fun_graph_map[i]) {
                delete fun_graph_map[i];
                fun_graph_map[i] = 0;
            }
            for (int k = i; k < 9; k++) {
                fun_graph[k] = fun_graph[k + 1];
                fun_graph_map[k] = fun_graph_map[k + 1];
            }
            return;
        }
    }
}

void deal_fact_two_obj_data()
{
    /* Find the first free record below 199, free its image, then shift
       the following records (and their images) down one slot until a
       free record has been copied. */
    for (int i = 0; i < 199; i++) {
        if (fact_two_obj[i].flag == 0) {
            if (bmp_fact_two_obj[i]) {
                delete bmp_fact_two_obj[i];
                bmp_fact_two_obj[i] = 0;
            }
            for (int k = i; k < 199; k++) {
                fact_two_obj[k] = fact_two_obj[k + 1];
                bmp_fact_two_obj[k] = bmp_fact_two_obj[k + 1];
                if (fact_two_obj[k + 1].flag == 0)
                    break;
            }
            return;
        }
    }
}

void loadFactImage(int i)
{
    switch (fact_two_obj[i].type) {     /* +4 the type */
    case 1:
        *bmp_fact_two_obj[i] = bmp_dianzu.copy();
        break;
    case 13:
        *bmp_fact_two_obj[i] = bmp_dianzusi.copy();
        break;
    case 14:
        *bmp_fact_two_obj[i] = bmp_bianzuxiang.copy();
        break;
    case 2:
        *bmp_fact_two_obj[i] = bmp_dianyuan.copy();
        break;
    case 21:
        *bmp_fact_two_obj[i] = bmp_gandianchi.copy();
        break;
    case 22:
        *bmp_fact_two_obj[i] = bmp_xudianchi.copy();
        break;
    case 23:
        *bmp_fact_two_obj[i] = bmp_gandianchizu.copy();
        break;
    case 24:
        *bmp_fact_two_obj[i] = bmp_xudianchizu.copy();
        break;
    case 25:
        *bmp_fact_two_obj[i] = bmp_9vdianchi.copy();
        break;
    case 4:
        if (fact_two_obj[i].flag == 1)          /* +8 the terminal direction */
            *bmp_fact_two_obj[i] = bmp_dianyabiao.copy();
        else if (fact_two_obj[i].flag == 2)
            *bmp_fact_two_obj[i] = bmp_dianyabiao2.copy();
        break;
    case 5:
        if (fact_two_obj[i].flag == 1)          /* +8 the terminal direction */
            *bmp_fact_two_obj[i] = bmp_dianliubiao.copy();
        else if (fact_two_obj[i].flag == 2)
            *bmp_fact_two_obj[i] = bmp_dianliubiao2.copy();
        break;
    case 53:
        *bmp_fact_two_obj[i] = bmp_oumubiao.copy();
        break;
    case 54:
        *bmp_fact_two_obj[i] = bmp_wanyongbiao.copy();
        break;
    case 55:
        if (fact_two_obj[i].flag == 1)          /* +8 the terminal direction */
            *bmp_fact_two_obj[i] = bmp_haoanbiao.copy();
        else if (fact_two_obj[i].flag == 2)
            *bmp_fact_two_obj[i] = bmp_haoanbiao2.copy();
        break;
    case 61:
        *bmp_fact_two_obj[i] = bmp_xinhaodeng.copy();
        break;
    case 62:
        *bmp_fact_two_obj[i] = bmp_dianling.copy();
        break;
    case 82:
        *bmp_fact_two_obj[i] = bmp_erjiguan.copy();
        break;
    case 83:
        *bmp_fact_two_obj[i] = bmp_yinchuxian.copy();
        break;
    case 84:
        *bmp_fact_two_obj[i] = bmp_shuiweiji.copy();
        break;
    case 85:
        *bmp_fact_two_obj[i] = bmp_wenduji.copy();
        break;
    }
}

void makeFactImageSymbol(int i)
{
    QPixmap pm(bmp_fact_two_obj[i]->size(), -1, QPixmap::DefaultOptim);
    VLPainter p(&pm);
    p.setPen(QPen(Qt::black, 1, Qt::SolidLine));
    p.setBrush(Qt::NoBrush);
    switch (fact_two_obj[i].type) {
    case 62:     /* 电铃 bell */
        p.moveTo(fact_two_obj[i].pt3[1][0] - 5, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 5, fact_two_obj[i].pt3[1][1] - 3);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 5, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 5, fact_two_obj[i].pt3[1][1] - 3);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 7, fact_two_obj[i].pt3[1][1] - 3);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 7, fact_two_obj[i].pt3[1][1] - 3);
        p.Arc(fact_two_obj[i].pt3[1][0] - 7, fact_two_obj[i].pt3[1][1] - 8, fact_two_obj[i].pt3[1][0] + 7, fact_two_obj[i].pt3[1][1] + 1,
              fact_two_obj[i].pt3[1][0] + 7, fact_two_obj[i].pt3[1][1] - 3, fact_two_obj[i].pt3[1][0] - 7, fact_two_obj[i].pt3[1][1] - 3);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 5, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 12, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 5, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 12, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[1][0], fact_two_obj[i].pt3[1][1] - 1);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[1][0], fact_two_obj[i].pt3[1][1] + 1);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[1][0], fact_two_obj[i].pt3[1][1] - 1);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[1][0], fact_two_obj[i].pt3[1][1] + 1);
        break;
    case 1:     /* 电阻 resistor */
        p.Rectangle(fact_two_obj[i].pt3[1][0] - 11, fact_two_obj[i].pt3[1][1] - 4, fact_two_obj[i].pt3[1][0] + 11, fact_two_obj[i].pt3[1][1] + 4);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 11, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 20, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 11, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 20, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[0][0], fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[0][0], fact_two_obj[i].pt3[1][1] + 2);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[0][0], fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[0][0], fact_two_obj[i].pt3[1][1] + 2);
        break;
    case 2:     /* 电源 cell */
        p.moveTo(fact_two_obj[i].pt3[1][0] + 3, fact_two_obj[i].pt3[1][1] - 5);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 3, fact_two_obj[i].pt3[1][1] + 5);
        p.setPenWidth(2);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 3, fact_two_obj[i].pt3[1][1] - 3);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 3, fact_two_obj[i].pt3[1][1] + 4);
        p.setPenWidth(1);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 3, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 15, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 3, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 15, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[1][0], fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[1][0], fact_two_obj[i].pt3[1][1] + 2);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[1][0], fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[1][0], fact_two_obj[i].pt3[1][1] + 2);
        break;
    case 6:     /* 电灯 lamp */
        p.Ellipse(fact_two_obj[i].pt3[1][0] - 6, fact_two_obj[i].pt3[1][1] - 6, fact_two_obj[i].pt3[1][0] + 6, fact_two_obj[i].pt3[1][1] + 6);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 4, fact_two_obj[i].pt3[1][1] - 4);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 4, fact_two_obj[i].pt3[1][1] + 4);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 4, fact_two_obj[i].pt3[1][1] + 4);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 4, fact_two_obj[i].pt3[1][1] - 4);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 6, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 14, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 6, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 14, fact_two_obj[i].pt3[1][1]);
        p.moveTo(0, fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(0, fact_two_obj[i].pt3[1][1] + 2);
        p.moveTo(bmp_fact_two_obj[i]->width() - 1, fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(bmp_fact_two_obj[i]->width() - 1, fact_two_obj[i].pt3[1][1] + 2);
        break;
    case 13:     /* 电阻丝 resistance wire */
        p.moveTo(fact_two_obj[i].pt3[1][0] - 11, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 8, fact_two_obj[i].pt3[1][1] - 4);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 4, fact_two_obj[i].pt3[1][1] + 4);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 1, fact_two_obj[i].pt3[1][1] - 4);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 2, fact_two_obj[i].pt3[1][1] + 4);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 6, fact_two_obj[i].pt3[1][1] - 4);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 8, fact_two_obj[i].pt3[1][1] + 4);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 11, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 11, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 19, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 11, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 19, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[0][0], fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[0][0], fact_two_obj[i].pt3[1][1] + 2);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[0][0], fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[0][0], fact_two_obj[i].pt3[1][1] + 2);
        break;
    case 14:     /* 变阻箱 */
        p.Rectangle(fact_two_obj[i].pt3[1][0] - 4, fact_two_obj[i].pt3[1][1] - 11, fact_two_obj[i].pt3[1][0] + 4, fact_two_obj[i].pt3[1][1] + 11);
        p.moveTo(fact_two_obj[i].pt3[1][0], fact_two_obj[i].pt3[1][1] - 11);
        p.lineTo(fact_two_obj[i].pt3[1][0], fact_two_obj[i].pt3[1][1] - 17);
        p.moveTo(fact_two_obj[i].pt3[1][0], fact_two_obj[i].pt3[1][1] + 11);
        p.lineTo(fact_two_obj[i].pt3[1][0], fact_two_obj[i].pt3[1][1] + 17);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 1, fact_two_obj[i].pt3[1][1] - 15);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 1, fact_two_obj[i].pt3[1][1] - 15);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 1, fact_two_obj[i].pt3[1][1] + 15);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 1, fact_two_obj[i].pt3[1][1] + 15);
        break;
    case 21:     /* 干电池 */
        p.moveTo(fact_two_obj[i].pt3[1][0] + 3, fact_two_obj[i].pt3[1][1] - 10);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 3, fact_two_obj[i].pt3[1][1] + 10);
        p.setPenWidth(2);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 3, fact_two_obj[i].pt3[1][1] - 5);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 3, fact_two_obj[i].pt3[1][1] + 5);
        p.setPenWidth(1);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 3, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 45, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 3, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 45, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[0][0], fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[0][0], fact_two_obj[i].pt3[1][1] + 2);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[0][0], fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[0][0], fact_two_obj[i].pt3[1][1] + 2);
        break;
    case 22:     /* 蓄电池 */
        p.moveTo(fact_two_obj[i].pt3[1][0] + 3, fact_two_obj[i].pt3[1][1] - 13);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 3, fact_two_obj[i].pt3[1][1] + 7);
        p.setPenWidth(2);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 3, fact_two_obj[i].pt3[1][1] - 8);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 3, fact_two_obj[i].pt3[1][1] + 2);
        p.setPenWidth(1);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 3, fact_two_obj[i].pt3[1][1] - 3);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 20, fact_two_obj[i].pt3[1][1] - 3);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 3, fact_two_obj[i].pt3[1][1] - 3);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 20, fact_two_obj[i].pt3[1][1] - 3);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[1][0], fact_two_obj[i].pt3[1][1] - 5);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[1][0], fact_two_obj[i].pt3[1][1] - 1);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[1][0], fact_two_obj[i].pt3[1][1] - 5);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[1][0], fact_two_obj[i].pt3[1][1] - 1);
        break;
    case 23:     /* 干电池组 */
        p.moveTo(fact_two_obj[i].pt3[1][0] + 13, fact_two_obj[i].pt3[1][1] - 5);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 13, fact_two_obj[i].pt3[1][1] + 5);
        p.setPenWidth(2);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 7, fact_two_obj[i].pt3[1][1] - 3);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 7, fact_two_obj[i].pt3[1][1] + 4);
        p.setPenWidth(1);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 7, fact_two_obj[i].pt3[1][1] - 5);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 7, fact_two_obj[i].pt3[1][1] + 5);
        p.setPenWidth(2);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 13, fact_two_obj[i].pt3[1][1] - 3);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 13, fact_two_obj[i].pt3[1][1] + 4);
        p.setPenWidth(1);
        p.setPen(Qt::DotLine);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 7, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 7, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 7, fact_two_obj[i].pt3[1][1] + 1);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 7, fact_two_obj[i].pt3[1][1] + 1);
        p.setPen(Qt::SolidLine);
        p.setPenWidth(1);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 13, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 25, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 13, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 25, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[0][0], fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[0][0], fact_two_obj[i].pt3[1][1] + 2);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[0][0], fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[0][0], fact_two_obj[i].pt3[1][1] + 2);
        break;
    case 24:     /* 蓄电池组 */
        p.moveTo(fact_two_obj[i].pt3[1][0] + 13, fact_two_obj[i].pt3[1][1] - 5);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 13, fact_two_obj[i].pt3[1][1] + 5);
        p.setPenWidth(2);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 7, fact_two_obj[i].pt3[1][1] - 3);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 7, fact_two_obj[i].pt3[1][1] + 4);
        p.setPenWidth(1);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 7, fact_two_obj[i].pt3[1][1] - 5);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 7, fact_two_obj[i].pt3[1][1] + 5);
        p.setPenWidth(2);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 13, fact_two_obj[i].pt3[1][1] - 3);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 13, fact_two_obj[i].pt3[1][1] + 4);
        p.setPenWidth(1);
        p.setPen(Qt::DotLine);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 7, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 7, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 7, fact_two_obj[i].pt3[1][1] + 1);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 7, fact_two_obj[i].pt3[1][1] + 1);
        p.setPen(Qt::SolidLine);
        p.setPenWidth(1);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 13, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 20, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 13, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 20, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[3][0], fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[3][0], fact_two_obj[i].pt3[1][1] + 2);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[3][0], fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[3][0], fact_two_obj[i].pt3[1][1] + 2);
        break;
    case 25:     /* 9V 电池 */
        p.moveTo(fact_two_obj[i].pt3[1][0] + 1, fact_two_obj[i].pt3[1][1] - 5);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 1, fact_two_obj[i].pt3[1][1] + 5);
        p.setPenWidth(2);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 1, fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 1, fact_two_obj[i].pt3[1][1] + 2);
        p.setPenWidth(1);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 1, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 9, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 1, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 9, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[0][0], fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[0][0], fact_two_obj[i].pt3[1][1] + 2);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[0][0], fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[0][0], fact_two_obj[i].pt3[1][1] + 2);
        break;
    case 61:     /* 信号灯 */
        p.Ellipse(fact_two_obj[i].pt3[1][0] - 6, fact_two_obj[i].pt3[1][1] - 6, fact_two_obj[i].pt3[1][0] + 6, fact_two_obj[i].pt3[1][1] + 6);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 4, fact_two_obj[i].pt3[1][1] - 4);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 4, fact_two_obj[i].pt3[1][1] + 4);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 4, fact_two_obj[i].pt3[1][1] + 4);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 4, fact_two_obj[i].pt3[1][1] - 4);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 6, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 15, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 6, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 15, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[1][0], fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[1][0], fact_two_obj[i].pt3[1][1] + 2);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[1][0], fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[1][0], fact_two_obj[i].pt3[1][1] + 2);
        break;
    case 82:     /* 二极管 */
        p.moveTo(fact_two_obj[i].pt3[1][0] + 5, fact_two_obj[i].pt3[1][1] - 3);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 5, fact_two_obj[i].pt3[1][1] + 3);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 5, fact_two_obj[i].pt3[1][1] - 1);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 5, fact_two_obj[i].pt3[1][1] + 1);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 4, fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 4, fact_two_obj[i].pt3[1][1] + 2);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 3, fact_two_obj[i].pt3[1][1] - 1);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 3, fact_two_obj[i].pt3[1][1] + 1);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 2, fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 2, fact_two_obj[i].pt3[1][1] + 2);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 1, fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 1, fact_two_obj[i].pt3[1][1] + 2);
        p.moveTo(fact_two_obj[i].pt3[1][0], fact_two_obj[i].pt3[1][1] - 3);
        p.lineTo(fact_two_obj[i].pt3[1][0], fact_two_obj[i].pt3[1][1] + 3);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 1, fact_two_obj[i].pt3[1][1] - 3);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 1, fact_two_obj[i].pt3[1][1] + 3);
        p.moveTo(fact_two_obj[i].pt3[1][0] - 1, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] - 16, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] + 6, fact_two_obj[i].pt3[1][1]);
        p.lineTo(fact_two_obj[i].pt3[1][0] + 16, fact_two_obj[i].pt3[1][1]);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[0][0], fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt1[0][0], fact_two_obj[i].pt3[1][1] + 2);
        p.moveTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[0][0], fact_two_obj[i].pt3[1][1] - 2);
        p.lineTo(fact_two_obj[i].pt3[1][0] + fact_two_obj[i].pt2[0][0], fact_two_obj[i].pt3[1][1] + 2);
        break;
    }
    p.end();
    *bmp_fact_two_obj[i] = pm;
    bmp_fact_two_obj[i]->setAlphaBuffer(TRUE);
}

void makeImageTransparent(QImage& img, int color)
{
    int w = img.width();
    int h = img.height();
    QColor c(color, 0xffffffff);
    uchar r = c.red();
    uchar g = c.green();
    uchar b = c.blue();
    img.setAlphaBuffer(TRUE);
    img = img.convertDepth(32);
    uchar* p = img.bits();             /* 32 bpp: B, G, R, A per pixel */
    for (int y = 0; y < h; y++) {
        uchar* line = p + y * w * 4;
        for (int x = 0; x < w; x++) {
            if (b == line[x * 4] && g == line[x * 4 + 1] && r == line[x * 4 + 2])
                line[x * 4 + 3] = 0;
        }
    }
}

int judge_name(const QString& name)
{
    /* @0x5900d0 (588 B), 2026-12-18 (Ghidra + objdump). Six scans in
     * this order; each stops at the FIRST entry whose in-use flag is 0
     * and returns 1 if an in-use entry's name (QString at +0) equals
     * name. The old form tested only entry 0's flag and then compared
     * every entry, including stale names in freed slots.
     * Array (count, stride in ints, flag index): fact_two_obj (200, 78,
     * 2), fact_ddszkg (50, 26, 3), fact_dcjdq (50, 34, 3), fact_hdbzq
     * (50, 56, 3), fact_3_15vbiao (200, 36, 8), fact_06_3abiao (200,
     * 36, 8). */
#define JUDGE_SCAN(arr, count, flag) \
    for (int i = 0; i < (count); i++) { \
        if (arr[i].flag == 0) \
            break; \
        if (arr[i].name == name) \
            return 1; \
    }
    JUDGE_SCAN(fact_two_obj, 200, flag)
    JUDGE_SCAN(fact_ddszkg, 50, w12)
    JUDGE_SCAN(fact_dcjdq, 50, w12)
    JUDGE_SCAN(fact_hdbzq, 50, w12)
    JUDGE_SCAN(fact_3_15vbiao, 200, w32)
    JUDGE_SCAN(fact_06_3abiao, 200, w32)
#undef JUDGE_SCAN
    return 0;
}

/* A 32-bit pixel. The vendor's code reads them as unsigned long, which
 * decides what gcc may move out of the loops. */
#ifdef __LP64__
typedef unsigned int VLPixel;
#else
typedef unsigned long VLPixel;
#endif

void makeFactImageTurn_180(int i)
{
    QImage q1;
    q1 = bmp_fact_two_obj[i]->copy();
    for (int r = 0; r < bmp_fact_two_obj[i]->height(); r++) {
        VLPixel* src = (VLPixel*)q1.scanLine(r);
        VLPixel* d = (VLPixel*)bmp_fact_two_obj[i]->scanLine(q1.height() - r - 1);
        for (int c = 0; c < q1.width(); c++)
            d[c] = src[c];
    }
    bmp_fact_two_obj[i]->setAlphaBuffer(true);
}

void makeFactImageTurn_90(int i)
{
    QImage q1;
    q1 = bmp_fact_two_obj[i]->copy();
    /* no width guard: create() runs (and resets the image) even for an
     * empty source (until 2026-12-19 ours skipped it) */
    bmp_fact_two_obj[i]->create(q1.height(), q1.width(), 32, 0, QImage::IgnoreEndian);
    for (int r = 0; r < q1.width(); r++) {
        VLPixel* d = (VLPixel*)bmp_fact_two_obj[i]->scanLine(r);
        for (int c = 0; c < q1.height(); c++) {
            VLPixel* s = (VLPixel*)q1.scanLine(c);
            d[c] = s[r];
        }
    }
    bmp_fact_two_obj[i]->setAlphaBuffer(true);
}

void makeFactImageTurn2(int i, bool b)
{
    if (b)
        *bmp_fact_two_obj[i] = objmap.copy();
    switch (fact_two_obj[i].flag) {
    case 3:
        makeFactImageTurn_90(i);
        makeFactImageTurn_180(i);
        break;
    case 5:
        makeFactImageTurn_90(i);
        makeFactImageTurn_180(i);
        makeFactImageTurn_90(i);
        makeFactImageTurn_180(i);
        break;
    case 7:
        makeFactImageTurn_180(i);
        makeFactImageTurn_90(i);
        break;
    }
}

void makeFactImageTurn(int i)
{
    if (fact_two_obj[i].type != 22 && fact_two_obj[i].type != 24) {
        makeFactImageTurn2(i, 0);
        return;
    }
    if (fact_two_obj[i].flag == 3) {
        makeFactImageTurn_90(i);
        makeFactImageTurn_180(i);
        makeFactImageTurn_90(i);
    }
}

void make_fact_two_obj_pic(int i)
{
    if (bmp_fact_two_obj[i] == 0)
        bmp_fact_two_obj[i] = new QImage;
    loadFactImage(i);
    switch (fact_two_obj[i].type) {
    case 1: case 2: case 6: case 13: case 14: case 21: case 22:
    case 23: case 24: case 25: case 61: case 62: case 82:
        if (show_sign == 1)            /* the types makeFactImageSymbol draws */
            makeFactImageSymbol(i);
        break;
    }
    makeFactImageTurn(i);
}

void prepar_fun_graph(int i)
{
    /* Record fields are re-addressed on each use, as in the vendor
     * (2026-12-19). NV is the GBK text "无变量" (no variable). */
#define R fun_graph[i]
#define NV QObject::tr("\xce\xde\xb1\xe4\xc1\xbf")
    R.t = 0;
    if (R.inUse != 0 && R.runState != 2) {
        for (int k = 0; k < 5; k++) {
            if (myallbl.nametoindex(R.xName[k]) == -1)
                R.xName[k] = NV;
            if (myallbl.nametoindex(R.yName[k]) == -1)
                R.yName[k] = NV;
            bool bothNone = R.xName[k] == NV && R.yName[k] == NV;
            if (!bothNone) {
                if (R.xName[k] == NV)
                    R.prevX[k] = 0;
                else
                    R.prevX[k] = myallbl.b[myallbl.nametoindex(R.xName[k])].value.toDouble(0);
                if (R.yName[k] == NV)
                    R.prevY[k] = 0;
                else
                    R.prevY[k] = myallbl.b[myallbl.nametoindex(R.yName[k])].value.toDouble(0);
            }
        }
    }
#undef NV
#undef R
}

void new_all_data()
{
    creat_key = 0;
    jie_dot_no = 0;
    for (int i = 0; i < 100; i++) {                 /* heihezi, 28 B */
        heihezi[i].w0 = 0;
        heihezi[i].s24 = "";
    }
    for (int i = 0; i < 100; i++) {                 /* notes, 56 B */
        zhu_shi_s[i].flag = 0;
        zhu_shi_s[i].lines.clear();
        zhu_shi_s[i].b52 = 0;
    }
    for (int i = 0; i < 200; i++) {                 /* two-object, 312 B */
        fact_two_obj[i].name = "";
        fact_two_obj[i].type = 0;
        fact_two_obj[i].flag = 0;
        fact_two_obj[i].show = 0;
        fact_two_obj[i].w16 = 0;
        fact_two_obj[i].jd[0] = 0;
        fact_two_obj[i].jd[1] = 0;
        fact_two_obj[i].jd[2] = 0;
        fact_two_obj[i].d232 = 0;
        fact_two_obj[i].d240 = 0;
        fact_two_obj[i].d248 = 0;
        fact_two_obj[i].d256 = 0;
        fact_two_obj[i].d264 = 0;
        fact_two_obj[i].d272 = 0;
        fact_two_obj[i].d280 = 0;
        fact_two_obj[i].d288 = 0;
        fact_two_obj[i].d296 = 0;
        fact_two_obj[i].d304 = 0;
    }
    for (int i = 0; i < 500; i++) {                 /* wires, 848 B */
        dianxian[i].name = "";
        dianxian[i].w4 = 0xFF323296;          /* the vendor's word, kept as-is */
        dianxian[i].w8 = 0;
        dianxian[i].w12 = 0;
        for (int k = 0; k < 100; k++) {
            dianxian[i].pt[k][0] = 0;
            dianxian[i].pt[k][1] = 0;
        }
        dianxian[i].w816 = 0;
        dianxian[i].mode = 0;
        dianxian[i].w824 = 0;
    }
    for (int i = 0; i < 50; i++) {                  /* relay switch, 104 B */
        fact_ddszkg[i].w12 = 0;
        fact_ddszkg[i].w20 = 0;
        fact_ddszkg[i].w16 = 0;
        fact_ddszkg[i].w24 = 0;
        fact_ddszkg[i].w36 = 0;
        fact_ddszkg[i].w52 = 0;
        fact_ddszkg[i].w56 = 0;
        fact_ddszkg[i].w48 = 0;
        fact_ddszkg[i].w68 = 0;
        fact_ddszkg[i].w28 = -24;
        fact_ddszkg[i].w32 = 4;
        fact_ddszkg[i].w40 = 0;
        fact_ddszkg[i].w44 = 13;
        fact_ddszkg[i].w60 = 23;
        fact_ddszkg[i].w64 = 4;
    }
    for (int i = 0; i < 50; i++) {                  /* relay, 136 B */
        fact_dcjdq[i].w12 = 0;
        fact_dcjdq[i].w20 = 0;
        fact_dcjdq[i].w16 = 0;
        fact_dcjdq[i].d24 = 0;
        fact_dcjdq[i].d32 = 0;
        fact_dcjdq[i].w40 = 0;
        fact_dcjdq[i].w52 = 0;
        fact_dcjdq[i].w68 = 0;
        fact_dcjdq[i].w80 = 0;
        fact_dcjdq[i].w64 = 0;
        fact_dcjdq[i].w92 = 0;
        fact_dcjdq[i].w44 = -17;
        fact_dcjdq[i].w48 = 12;
        fact_dcjdq[i].w56 = -5;
        fact_dcjdq[i].w60 = 12;
        fact_dcjdq[i].w72 = 19;
        fact_dcjdq[i].w76 = -2;
        fact_dcjdq[i].w84 = 19;
        fact_dcjdq[i].w88 = 6;
    }
    for (int i = 0; i < 50; i++) {                  /* rheostat, 224 B */
        fact_hdbzq[i].w12 = 0;
        fact_hdbzq[i].w16 = 0;
        fact_hdbzq[i].w96 = 0;
        fact_hdbzq[i].w108 = 0;
        fact_hdbzq[i].w112 = 0;
        fact_hdbzq[i].w124 = 0;
        fact_hdbzq[i].w128 = 0;
        fact_hdbzq[i].w140 = 0;
        fact_hdbzq[i].w144 = 0;
        fact_hdbzq[i].w156 = 0;
        if (show_sign == 0) {
            fact_hdbzq[i].w100 = -31;
            fact_hdbzq[i].w104 = -7;
            fact_hdbzq[i].w116 = 31;
            fact_hdbzq[i].w120 = -7;
            fact_hdbzq[i].w132 = -15;
            fact_hdbzq[i].w136 = 7;
            fact_hdbzq[i].w148 = 14;
            fact_hdbzq[i].w152 = 7;
        } else if (show_sign == 1) {
            fact_hdbzq[i].w100 = -31;
            fact_hdbzq[i].w104 = -7;
            fact_hdbzq[i].w116 = 31;
            fact_hdbzq[i].w120 = -7;
            fact_hdbzq[i].w132 = -31;
            fact_hdbzq[i].w136 = 3;
            fact_hdbzq[i].w148 = 31;
            fact_hdbzq[i].w152 = 3;
        }
    }
    for (int i = 0; i < 200; i++) {                 /* voltmeter, 144 B */
        fact_3_15vbiao[i].name = "";
        fact_3_15vbiao[i].w36 = 0;
        fact_3_15vbiao[i].w4 = 0;
        fact_3_15vbiao[i].w8 = 0;
        fact_3_15vbiao[i].d16 = 990.0;
        fact_3_15vbiao[i].d24 = 4000.0;
        fact_3_15vbiao[i].w32 = 0;
        fact_3_15vbiao[i].w40 = 0;
        fact_3_15vbiao[i].w52 = 0;
        fact_3_15vbiao[i].w64 = 0;
        fact_3_15vbiao[i].w76 = 0;
        fact_3_15vbiao[i].w120 = 0;
        fact_3_15vbiao[i].w124 = 0;
        fact_3_15vbiao[i].d88 = 0;
        fact_3_15vbiao[i].d96 = 0;
        fact_3_15vbiao[i].d104 = 0;
        fact_3_15vbiao[i].d112 = 0;
        initPuTongFuTeBiaoJieXianZhu(i);
    }
    for (int i = 0; i < 200; i++) {                 /* ammeter, 144 B */
        fact_06_3abiao[i].name = "";
        fact_06_3abiao[i].w4 = 0;
        fact_06_3abiao[i].w8 = 0;
        fact_06_3abiao[i].d16 = 0.025;
        fact_06_3abiao[i].d24 = 0.1;   /* @0x5CD208 (fixed 2026-12-19; was -0.000189) */
        fact_06_3abiao[i].w32 = 0;
        fact_06_3abiao[i].w36 = 0;
        fact_06_3abiao[i].w40 = 0;
        fact_06_3abiao[i].w52 = 0;
        fact_06_3abiao[i].w64 = 0;
        fact_06_3abiao[i].w76 = 0;
        fact_06_3abiao[i].w120 = 0;
        fact_06_3abiao[i].w124 = 0;
        fact_06_3abiao[i].d88 = 0;
        fact_06_3abiao[i].d96 = 0;
        fact_06_3abiao[i].d104 = 0;
        fact_06_3abiao[i].d112 = 0;
        initPuTongAnPeiBiaoJieXianZhu(i);
    }
    for (int i = 0; i < 500; i++) {                 /* resistors, 80 B: +4 kept */
        dianzu[i].used = 0;
        dianzu[i].r = 0;
        dianzu[i].e = 0;
        dianzu[i].jd1 = 0;
        dianzu[i].jd2 = 0;
        dianzu[i].jd3 = 0;
        dianzu[i].no1 = 0;
        dianzu[i].no2 = 0;
        dianzu[i].no3 = 0;
        dianzu[i].v1 = 0;
        dianzu[i].v2 = 0;
        dianzu[i].i = 0;
        dianzu[i].v = 0;
    }
    myallbl.clear();
    for (int i = 0; i < 10; i++) {                  /* function graphs, 384 B */
        if (fun_graph[i].inUse == 1)
            fun_graph_map[i] = 0;
        fun_graph[i].inUse = 0;
        fun_graph[i].xScale = 1.0;
        fun_graph[i].yScale = 1.0;
        fun_graph[i].w16 = 30.0f;
        fun_graph[i].w20 = 30.0f;
        fun_graph[i].originX = -60.0f;
        fun_graph[i].originY = 60.0f;
        fun_graph[i].bgRgb = -1;
        fun_graph[i].lineRgb = 0;
        fun_graph[i].w40 = 0x00FF0000;
        fun_graph[i].b44 = 1;
        fun_graph[i].b45 = 1;
        fun_graph[i].b52 = 1;
        fun_graph[i].b60 = 1;
        fun_graph[i].w64 = 2;
        fun_graph[i].s48 =
            QObject::tr("\xcd\xf8\xb8\xf1");        /* GBK "网格" */
        fun_graph[i].s56 =
            QObject::tr("\xb1\xea\xb3\xdf");        /* GBK "标尺" */
        fun_graph[i].runState = 2;
        for (int k = 0; k < 5; k++) {
            fun_graph[i].color[k] = 0xFF000000;
            fun_graph[i].w108[k] = 1;
            fun_graph[i].w168[k] = 0;
            fun_graph[i].xName[k] =
                QObject::tr("\xce\xde\xb1\xe4\xc1\xbf");  /* GBK "无变量" */
            fun_graph[i].prevX[k] = 0;
            fun_graph[i].curX[k] = 0;
            fun_graph[i].w272[k] = 0;
            fun_graph[i].yName[k] =
                QObject::tr("\xce\xde\xb1\xe4\xc1\xbf");  /* GBK "无变量" */
            fun_graph[i].prevY[k] = 0;
            fun_graph[i].curY[k] = 0;
        }
        fun_graph[i].t = 0;
    }
    for (int i = 0; i < 200; i++) {
        bmp_fact_two_obj[i] = 0;
        pic[i].img = 0;
        pic[i].flag = 0;
        pic[i].x = 0;
        pic[i].y = 0;
    }
    myallcx.clearmyallcx();
}

QString str_bl_to_str(const QString& s)
{
    /* @0x592168 (1668 B): replace every "{name}" that names a variable
     * with its value. The note record's +52 byte
     * (zhu_shi_s[just_obj_no]) is set when anything was substituted.
     * Unknown names are left as is; each search restarts one past the
     * last '{'. */
    QString r = s;
    QString name;
    int a, b, from = 0;
    zhu_shi_s[just_obj_no].b52 = FALSE;
    while (from >= 0) {
        a = s.find(QChar('{'), from, TRUE);
        b = s.find(QChar('}'), a, TRUE);
        if (a < 0 || b < 0)
            break;
        from = a + 1;
        name = s.mid(a + 1, b - a - 1);
        int k = myallbl.nametoindex(name);
        if (k >= 0) {
            zhu_shi_s[just_obj_no].b52 = TRUE;
            r.replace(QRegExp("{" + name + "}", TRUE, FALSE), myallbl.b[k].value);
        }
    }
    return r;
}

void dingyibl(int i, int type)
{
    switch (type) {
    case 1: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".u";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".i";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".p";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 12: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_hdbzq[i].name + ".lu";
        myallbl.b[myallbl.num - 1].text = fact_hdbzq[i].name + QObject::tr("\x20\xd7\xf3\xb5\xe7\xd1\xb9");   /* " 左电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_hdbzq[i].name + QObject::tr("\x20\xd7\xf3\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_hdbzq[i].name + ".li";
        myallbl.b[myallbl.num - 1].text = fact_hdbzq[i].name + QObject::tr("\x20\xd7\xf3\xb5\xe7\xc1\xf7");   /* " 左电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_hdbzq[i].name + QObject::tr("\x20\xd7\xf3\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_hdbzq[i].name + ".lr";
        myallbl.b[myallbl.num - 1].text = fact_hdbzq[i].name + QObject::tr("\x20\xd7\xf3\xb5\xe7\xd7\xe8");   /* " 左电阻" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_hdbzq[i].name + QObject::tr("\x20\xd7\xf3\xb5\xe7\xd7\xe8");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_hdbzq[i].name + ".ru";
        myallbl.b[myallbl.num - 1].text = fact_hdbzq[i].name + QObject::tr("\x20\xd3\xd2\xb5\xe7\xd1\xb9");   /* " 右电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_hdbzq[i].name + QObject::tr("\x20\xd3\xd2\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_hdbzq[i].name + ".ri";
        myallbl.b[myallbl.num - 1].text = fact_hdbzq[i].name + QObject::tr("\x20\xd3\xd2\xb5\xe7\xc1\xf7");   /* " 右电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_hdbzq[i].name + QObject::tr("\x20\xd3\xd2\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_hdbzq[i].name + ".rr";
        myallbl.b[myallbl.num - 1].text = fact_hdbzq[i].name + QObject::tr("\x20\xd3\xd2\xb5\xe7\xd7\xe8");   /* " 右电阻" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_hdbzq[i].name + QObject::tr("\x20\xd3\xd2\xb5\xe7\xd7\xe8");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_hdbzq[i].name + ".p";
        myallbl.b[myallbl.num - 1].text = fact_hdbzq[i].name + QObject::tr("\x20\xd7\xdc\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 总消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_hdbzq[i].name + QObject::tr("\x20\xd7\xdc\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 13: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".u";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".i";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".p";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 14: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".u";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".i";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".p";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 2: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".u";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".i";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".p";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 21: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".u";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".i";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".p";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 22: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".u";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".i";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".p";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 23: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".u";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".i";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".p";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 24: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".u";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".i";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".p";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 25: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".u";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".i";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".p";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 4: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".u";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        break;
    }
    case 41: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_3_15vbiao[i].name + ".u";
        myallbl.b[myallbl.num - 1].text = fact_3_15vbiao[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_3_15vbiao[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_3_15vbiao[i].name + ".i";
        myallbl.b[myallbl.num - 1].text = fact_3_15vbiao[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_3_15vbiao[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_3_15vbiao[i].name + ".p";
        myallbl.b[myallbl.num - 1].text = fact_3_15vbiao[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_3_15vbiao[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 5: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".i";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        break;
    }
    case 51: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_06_3abiao[i].name + ".u";
        myallbl.b[myallbl.num - 1].text = fact_06_3abiao[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_06_3abiao[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_06_3abiao[i].name + ".i";
        myallbl.b[myallbl.num - 1].text = fact_06_3abiao[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_06_3abiao[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_06_3abiao[i].name + ".p";
        myallbl.b[myallbl.num - 1].text = fact_06_3abiao[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_06_3abiao[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 52: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".u";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".i";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".p";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 53: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".u";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".i";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".p";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 55: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".u";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".i";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".p";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 6: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".u";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".i";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".p";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 61: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".u";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".i";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".p";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 62: {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".u";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".i";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = fact_two_obj[i].name + ".p";
        myallbl.b[myallbl.num - 1].text = fact_two_obj[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = fact_two_obj[i].name + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    }
}
