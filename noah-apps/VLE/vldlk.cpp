/* vldlk.cpp: turns the placed components and wires into the circuit
 * equations and writes the answers back. Built without exception support,
 * as the vendor's (see the Makefile). */
#define NK2PUB_NO_PATH
#include <qpopupmenu.h>
#include <stdlib.h>   /* malloc/free */
#include "vleoutwin.h"
#include <qstringlist.h>  /* QStringList (saveToFile/openFromFile's lists) */
#include "vlenoteedit.h"
#include "vleyibiaopan.h"      /* the meter create* */
/* (the former <qpaintevent.h>/<qmouseevent.h> includes named headers that
 * Qt 2.3 does not have; gcc 4.1 -MMD skipped them silently. QPaintEvent and
 * QMouseEvent come from qevent.h via qwidget.h.) */
#include <stdio.h>    /* fopen/fread/fwrite/fclose/fseek/ftell/remove */
#include "vleqiegecilixian.h"
#include "vlecanvasview.h"
#include "vleprogramwnd.h"  /* VLEProgramWnd::error (doing) */
#include "vlejidianqi.h"
#include <qpixmap.h>
#include <qpen.h>         /* QPen (the wire pen) */
#include "vlebulbchoice.h"     /* createDengPao */
#include "vleyibiao.h"
#include "vlefadianji.h"
#include "vlallbl.h"
#include <string.h>   /* memset (initGlobalVar) */
#include "vleinputpassword.h" /* openHeiHeZi */
#include <qimage.h>       /* QImage (the blob load/save) */
#include "vledraw.h"
#include "vleheihezi.h"      /* toCreateHeiHeZi */
#include "vlecellset.h"      /* procObjectAttribute's dialogs */
#include "vlebaoxiansi.h"
#include "vlcanvasdata.h"
#include "vlpainter.h"    /* VLPainter : QPainter (do_found_lian1's wire) */
#include "vledianzu.h"
#include <qtimer.h>
#include "vlexianquancitie.h"
#include <qpaintdevice.h>   /* bitBlt */
#include <time.h>     /* clock (update_t) */
#include <math.h>

#include "nk2messagebox.h" /* NK2MessageBox::warning (createQuXian's full path) */


/* The record arrays, under the vendor names (defined below, in the
 * vendor's order). The other TUs declare most of them as int arrays
 * (vlcanvasdata.h); the code in this file reads them through int views
 * where the vendor's arithmetic is word-indexed. */
extern QString     now_file;


void deal_heihezi_data()
{
    for (int i = 0; i < 100; i++) {
        if (heihezi[i].w0 == 0) {
            for (int j = i; j < 99; j++)
                heihezi[j] = heihezi[j + 1];
            break;
        }
    }
}

void auto_make_dotxy()
{
    for (int i = 0; i < 200; i++) {
        /* type (+4) and flag (+8) read straight from the record array;
         * the FOBJ (cast) form gives a different induction variable. */
        if (fact_two_obj[i].flag == 0)
            break;                   /* the first free record ends the scan */
        if (fact_two_obj[i].type == 22 || fact_two_obj[i].type == 24) {
            fact_two_obj[i].pt1[2][0] = fact_two_obj[i].pt2[0][0];
            fact_two_obj[i].pt1[2][1] = fact_two_obj[i].pt1[0][1];
            fact_two_obj[i].pt2[2][0] = fact_two_obj[i].pt1[0][0];
            fact_two_obj[i].pt2[2][1] = fact_two_obj[i].pt2[0][1];
            fact_two_obj[i].pt1[3][0] = fact_two_obj[i].pt2[1][0];
            fact_two_obj[i].pt1[3][1] = fact_two_obj[i].pt1[1][1];
            fact_two_obj[i].pt2[3][0] = fact_two_obj[i].pt1[1][0];
            fact_two_obj[i].pt2[3][1] = fact_two_obj[i].pt2[1][1];
            continue;
        }
        if (fact_two_obj[i].type == 4 || fact_two_obj[i].type == 5 || fact_two_obj[i].type == 52)
            continue;                /* the skipped types */
        /* Points j and j+1 (x, y pairs in both 16-int arrays) are points
         * j-2 and j-1 rotated by 90 degrees: (x, y) -> (y, -x). */
        for (int j = 2; j < 8; j += 2) {
            fact_two_obj[i].pt1[j][0]      =  fact_two_obj[i].pt1[j - 2][1];
            fact_two_obj[i].pt1[j][1]  = -fact_two_obj[i].pt1[j - 2][0];
            fact_two_obj[i].pt2[j][0] =  fact_two_obj[i].pt2[j - 2][1];
            fact_two_obj[i].pt2[j][1] = -fact_two_obj[i].pt2[j - 2][0];
            fact_two_obj[i].pt1[j + 1][0]  =  fact_two_obj[i].pt1[j - 1][1];
            fact_two_obj[i].pt1[j + 1][1]  = -fact_two_obj[i].pt1[j - 1][0];
            fact_two_obj[i].pt2[j + 1][0] =  fact_two_obj[i].pt2[j - 1][1];
            fact_two_obj[i].pt2[j + 1][1] = -fact_two_obj[i].pt2[j - 1][0];
        }
    }
}

void deal_dianxian_data();
/* fact_to_obj - 0x5C5DA4. Rebuilds dianzu, the branch list the solver
 * works on, from the experiment records. A branch is a resistance r and a
 * source e between two terminals jd1/jd2; jd3 is the id of its current.
 * One pass per record array; n runs on over all of them. (The vendor has
 * no bounds check: a full experiment could exceed the 500 branches.) */
int fact_to_obj()
{
    int i;
    int n = 0;
    for (i = 0; i < 500; i++) {
        dianzu[i].used = 0;
        dianzu[i].visited = 0;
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
    /* the two-way switch: a branch per side, the closed one with r = 0 */
    for (i = 0; i < 50; i++) {
        if (fact_ddszkg[i].w12 == 0)
            break;
        dianzu[n].used = 1;
        if (fact_ddszkg[i].w20 == 1)
            dianzu[n].r = 0;
        else
            dianzu[n].r = 1e30;
        dianzu[n].e = 0;
        dianzu[n].jd1 = fact_ddszkg[i].w24;
        dianzu[n].jd2 = fact_ddszkg[i].w36;
        dianzu[n].jd3 = fact_ddszkg[i].w48;
        n++;
        dianzu[n].used = 1;
        if (fact_ddszkg[i].w20 == 2)
            dianzu[n].r = 0;
        else
            dianzu[n].r = 1e30;
        dianzu[n].e = 0;
        dianzu[n].jd1 = fact_ddszkg[i].w52;
        dianzu[n].jd2 = fact_ddszkg[i].w56;
        dianzu[n].jd3 = fact_ddszkg[i].w68;
        n++;
    }
    /* the two-terminal parts */
    for (i = 0; i < 200; i++) {
        if (fact_two_obj[i].flag == 0)
            break;
        if (fact_two_obj[i].type == 92)     /* a rod cutting field lines: -Bvl */
            fact_two_obj[i].d240 = -fact_two_obj[i].d264 * fact_two_obj[i].d272 * fact_two_obj[i].d280;
        if (fact_two_obj[i].type == 93)     /* AC generator */
            fact_two_obj[i].d240 = sin(fact_two_obj[i].d256 - M_PI / 2) * fact_two_obj[i].d264 * fact_two_obj[i].d272 / 10;
        if (fact_two_obj[i].type == 95)     /* DC generator */
            fact_two_obj[i].d240 = -fabs(sin(fact_two_obj[i].d256 - M_PI / 2)) * fact_two_obj[i].d264 * fact_two_obj[i].d272 / 10;
        if (fact_two_obj[i].type == 54) {   /* multimeter: the range's resistance and cell */
            fact_two_obj[i].w16 = 0;
            switch ((int)(fact_two_obj[i].d256 + 0.5)) {
            case 0:
                fact_two_obj[i].d232 = 148;
                fact_two_obj[i].d240 = 1;
                break;
            case 1:
                fact_two_obj[i].d232 = 14.8;
                fact_two_obj[i].d240 = 1;
                break;
            case 2:
                fact_two_obj[i].d232 = 1e-12;
                fact_two_obj[i].d240 = 0;
                break;
            case 3:
                fact_two_obj[i].d232 = 1e8;
                fact_two_obj[i].d240 = 0;
                break;
            case 4:
                fact_two_obj[i].d232 = 1e8;
                fact_two_obj[i].d240 = 0;
                break;
            case 5:
                fact_two_obj[i].d232 = 1e8;
                fact_two_obj[i].d240 = 0;
                break;
            case 6:
                fact_two_obj[i].w16 = 1;
                fact_two_obj[i].d240 = 0;
                break;
            case 7:
                fact_two_obj[i].d232 = 1480;
                fact_two_obj[i].d240 = 1;
                break;
            }
        }
        dianzu[n].used = 1;
        dianzu[n].r = fact_two_obj[i].d232;
        dianzu[n].e = -fact_two_obj[i].d240;
        dianzu[n].jd1 = fact_two_obj[i].jd[0];
        dianzu[n].jd2 = fact_two_obj[i].jd[1];
        dianzu[n].jd3 = fact_two_obj[i].jd[2];
        fact_two_obj[i].d304 = 0;
        if (fact_two_obj[i].w16 == 1)       /* burnt out or switched off */
            dianzu[n].r = 1e30;
        n++;
    }
    /* the relay: its coil and its contact */
    for (i = 0; i < 50; i++) {
        if (fact_dcjdq[i].w12 == 0)
            break;
        dianzu[n].used = 1;
        dianzu[n].r = fact_dcjdq[i].d24;
        dianzu[n].e = 0;
        dianzu[n].jd1 = fact_dcjdq[i].w40;
        dianzu[n].jd2 = fact_dcjdq[i].w52;
        dianzu[n].jd3 = fact_dcjdq[i].w64;
        n++;
        dianzu[n].used = 1;
        if (fact_dcjdq[i].w20 == 0)
            dianzu[n].r = 1e30;
        else
            dianzu[n].r = 0;
        dianzu[n].e = 0;
        dianzu[n].jd1 = fact_dcjdq[i].w68;
        dianzu[n].jd2 = fact_dcjdq[i].w80;
        dianzu[n].jd3 = fact_dcjdq[i].w92;
        n++;
    }
    /* the rheostat: two leads without resistance, the two parts of the
     * winding (d24 split at d40) */
    for (i = 0; i < 50; i++) {
        if (fact_hdbzq[i].w12 == 0)
            break;
        fact_hdbzq[i].d48 = 0;
        fact_hdbzq[i].d56 = 0;
        fact_hdbzq[i].d64 = fact_hdbzq[i].d24 * fact_hdbzq[i].d40;
        fact_hdbzq[i].d72 = fact_hdbzq[i].d24 - fact_hdbzq[i].d64;
        dianzu[n].used = 1;
        dianzu[n].r = fact_hdbzq[i].d48;
        dianzu[n].e = 0;
        dianzu[n].jd1 = fact_hdbzq[i].w96;
        dianzu[n].jd2 = fact_hdbzq[i].w108;
        dianzu[n].jd3 = fact_hdbzq[i].w80;
        n++;
        dianzu[n].used = 1;
        dianzu[n].r = fact_hdbzq[i].d56;
        dianzu[n].e = 0;
        dianzu[n].jd1 = fact_hdbzq[i].w112;
        dianzu[n].jd2 = fact_hdbzq[i].w124;
        dianzu[n].jd3 = fact_hdbzq[i].w84;
        n++;
        dianzu[n].used = 1;
        dianzu[n].r = fact_hdbzq[i].d64;
        dianzu[n].e = 0;
        dianzu[n].jd1 = fact_hdbzq[i].w128;
        dianzu[n].jd2 = fact_hdbzq[i].w140;
        dianzu[n].jd3 = fact_hdbzq[i].w88;
        n++;
        dianzu[n].used = 1;
        dianzu[n].r = fact_hdbzq[i].d72;
        dianzu[n].e = 0;
        dianzu[n].jd1 = fact_hdbzq[i].w144;
        dianzu[n].jd2 = fact_hdbzq[i].w156;
        dianzu[n].jd3 = fact_hdbzq[i].w92;
        n++;
    }
    /* the two-range meters: a branch per range */
    for (i = 0; i < 200; i++) {
        if (fact_3_15vbiao[i].w32 == 0)
            break;
        dianzu[n].used = 1;
        dianzu[n].r = fact_3_15vbiao[i].d16;
        dianzu[n].e = 0;
        dianzu[n].jd1 = fact_3_15vbiao[i].w40;
        dianzu[n].jd2 = fact_3_15vbiao[i].w52;
        dianzu[n].jd3 = fact_3_15vbiao[i].w120;
        n++;
        dianzu[n].used = 1;
        dianzu[n].r = fact_3_15vbiao[i].d24;
        dianzu[n].e = 0;
        dianzu[n].jd1 = fact_3_15vbiao[i].w64;
        dianzu[n].jd2 = fact_3_15vbiao[i].w76;
        dianzu[n].jd3 = fact_3_15vbiao[i].w124;
        n++;
    }
    for (i = 0; i < 200; i++) {
        if (fact_06_3abiao[i].w32 == 0)
            break;
        dianzu[n].used = 1;
        dianzu[n].r = fact_06_3abiao[i].d16;
        dianzu[n].e = 0;
        dianzu[n].jd1 = fact_06_3abiao[i].w40;
        dianzu[n].jd2 = fact_06_3abiao[i].w52;
        dianzu[n].jd3 = fact_06_3abiao[i].w120;
        n++;
        dianzu[n].used = 1;
        dianzu[n].r = fact_06_3abiao[i].d24;
        dianzu[n].e = 0;
        dianzu[n].jd1 = fact_06_3abiao[i].w64;
        dianzu[n].jd2 = fact_06_3abiao[i].w76;
        dianzu[n].jd3 = fact_06_3abiao[i].w124;
        n++;
    }
    return 0;
}

/* Nobody calls these three; the names are ours. An older solver of a * answer = b: Gauss-Jordan with full pivoting like NK2_HLS_fun, but it
 * divides the whole row and does not skip the zeros. */
void old_HLS_fun()
{
    int i, j, k, row, col;
    double max, piv, t;
    for (i = 0; i <= I; i++)
        over[i] = 0;
    if (I <= 0)
        return;
    while (1) {
        piv = 0;
        max = 0;
        for (i = 1; i <= I; i++) {
            for (k = 0; over[k] != 0; k++)
                if (over[k] == i)
                    break;
            if (over[k] != i) {
                for (j = 1; j <= J; j++) {
                    if (fabs(a[i][j]) >= max) {
                        max = fabs(a[i][j]);
                        piv = a[i][j];
                        row = i;
                        col = j;
                    }
                }
            }
        }
        if (max == 0)
            break;
        for (k = 0; k <= I; k++) {
            if (over[k] == 0) {
                over[k] = row;
                break;
            }
        }
        for (j = 1; j <= J; j++)
            a[row][j] = a[row][j] / piv;
        b[row] = b[row] / piv;
        for (i = 1; i <= I; i++) {
            if (i != row) {
                t = a[i][col];
                for (j = 1; j <= J; j++)
                    a[i][j] = a[i][j] - t * a[row][j];
                b[i] = b[i] - t * b[row];
            }
        }
    }
    for (i = 1; i <= I; i++) {
        for (j = 1; j <= J; j++) {
            if (a[i][j] != 0) {
                answer[j] = b[i] / a[i][j];
                break;
            }
        }
    }
}

/* Clears the equations. */
void clear_hls()
{
    for (int i = 0; i < 501; i++) {
        for (int j = 0; j < 501; j++)
            a[i][j] = 0;
        b[i] = 0;
        answer[i] = 0;
        bianliang_no[i].no = 0;
        bianliang_no[i].jd = 0;
    }
}

/* Is every equation solved for one unknown? 0: yes, 1: one is empty, 2: one has several. */
int check_hls()
{
    for (int i = 1; i <= I; i++) {
        int n = 0;
        for (int j = 1; j <= J; j++)
            if (a[i][j] != 0)
                n++;
        if (n != 1)
            return n == 0 ? 1 : 2;
    }
    return 0;
}

/* found_first_jie - 0x5C4774. Depth-first search over the wires: is
 * branch n connected to one of branch 0's terminals? visited stops the
 * recursion; make_dlk_link clears it first. For each wire end that sits on
 * one of n's terminals the other end is looked at. Only the first branch
 * found there is followed. */
int found_first_jie(int n)
{
    int i, j;
    if (dianzu[0].used == 0 || dianzu[n].visited == 1)
        return 0;
    dianzu[n].visited = 1;
    for (i = 0; i < 500; i++) {
        if (dianxian[i].mode == 0)
            return 0;
        if (dianxian[i].w8 == dianzu[n].jd1) {
            if (dianxian[i].w12 == dianzu[0].jd1 || dianxian[i].w12 == dianzu[0].jd2)
                return 1;
            for (j = 0; j < 500; j++) {
                if (dianzu[j].used == 0)
                    break;
                if (dianxian[i].w12 == dianzu[j].jd1 || dianxian[i].w12 == dianzu[j].jd2) {
                    if (found_first_jie(j))
                        return 1;
                    break;
                }
            }
        }
        if (dianxian[i].w12 == dianzu[n].jd1) {
            if (dianxian[i].w8 == dianzu[0].jd1 || dianxian[i].w8 == dianzu[0].jd2)
                return 1;
            for (j = 0; j < 500; j++) {
                if (dianzu[j].used == 0)
                    break;
                if (dianxian[i].w8 == dianzu[j].jd1 || dianxian[i].w8 == dianzu[j].jd2) {
                    if (found_first_jie(j))
                        return 1;
                    break;
                }
            }
        }
        if (dianxian[i].w8 == dianzu[n].jd2) {
            if (dianxian[i].w12 == dianzu[0].jd1 || dianxian[i].w12 == dianzu[0].jd2)
                return 1;
            for (j = 0; j < 500; j++) {
                if (dianzu[j].used == 0)
                    break;
                if (dianxian[i].w12 == dianzu[j].jd1 || dianxian[i].w12 == dianzu[j].jd2) {
                    if (found_first_jie(j))
                        return 1;
                    break;
                }
            }
        }
        if (dianxian[i].w12 == dianzu[n].jd2) {
            if (dianxian[i].w8 == dianzu[0].jd1 || dianxian[i].w8 == dianzu[0].jd2)
                return 1;
            for (j = 0; j < 500; j++) {
                if (dianzu[j].used == 0)
                    break;
                if (dianxian[i].w8 == dianzu[j].jd1 || dianxian[i].w8 == dianzu[j].jd2) {
                    if (found_first_jie(j))
                        return 1;
                    break;
                }
            }
        }
    }
    return 0;
}

/* make_dlk_link - 0x5C6? Joins every separate part of the circuit to
 * branch 0 with an invisible wire (mode 3), so the equations have one
 * solution; make_dlk_apart takes those wires out again. The vendor has an
 * unused QString local. */
int make_dlk_link()
{
    QString unused;
    if (dianzu[0].used != 0) {
        for (int k = 1; k < 500; k++) {
            if (dianzu[k].used == 0)
                break;
            for (int j = 0; j < 500; j++) {
                if (dianzu[j].used == 0)
                    break;
                dianzu[j].visited = 0;
            }
            if (found_first_jie(k) == 0) {
                int i;
                for (i = 0; i < 500; i++)
                    if (dianxian[i].mode == 0)
                        break;
                jie_dot_no = jie_dot_no + 1;
                dianxian[i].w824 = jie_dot_no;
                dianxian[i].w8 = dianzu[0].jd1;
                dianxian[i].w12 = dianzu[k].jd1;
                dianxian[i].mode = 3;
            }
        }
    }
    return 0;
}

/* write_hls - 0x5C4AD4. Sets up the equations a * answer = b (all indices
 * from 1) for NK2_HLS_fun. Every branch has three unknowns: the potentials
 * of its two terminals and its current; every wire has one, its current.
 * bianliang_no[k] says which terminal or current unknown k is.
 *   per branch:  v1 - v2 - r * i = e
 *   per wire:    v(end 1) - v(end 2) - 1e-8 * i = 0
 *   per terminal of a branch: the currents add up to 0
 * The last equation follows from the others; it is replaced by "the first
 * potential is 0". */
int write_hls()
{
    int n = 1;
    int i, j;
#ifdef NOAH_HOST_PORT
    int n1 = 0, n2 = 0;     /* a wire without terminals may come first */
#else
    int n1, n2;     /* the vendor leaves these uninitialised, too: a wire end
                       without a branch terminal keeps the previous value */
#ifndef __mips__
    n1 = n2 = 0;
#endif
#endif
    J = 0;
    I = 0;
    for (i = 0; i < 500; i++) {
        if (dianxian[i].mode == 0)
            break;
        dianxian[i].d832 = 0;
        dianxian[i].d840 = 0;
    }
    for (i = 0; i < 500; i++) {
        if (dianzu[i].used == 0)
            break;
        dianzu[i].v1 = 0;
        dianzu[i].v2 = 0;
        dianzu[i].i = 0;
        dianzu[i].v = 0;
        dianzu[i].no1 = 0;
        dianzu[i].no2 = 0;
    }
    n = 1;
    for (i = 0; i < 500; i++) {
        if (dianzu[i].used == 0)
            break;
        bianliang_no[n].no = n;
        bianliang_no[n].jd = dianzu[i].jd1;
        dianzu[i].no1 = n;
        n++;
        bianliang_no[n].no = n;
        bianliang_no[n].jd = dianzu[i].jd2;
        dianzu[i].no2 = n;
        n++;
        bianliang_no[n].no = n;
        bianliang_no[n].jd = dianzu[i].jd3;
        dianzu[i].no3 = n;
        n++;
    }
    for (i = 0; i < 500; i++) {
        if (dianxian[i].mode == 0)
            break;
        bianliang_no[n].no = n;
        bianliang_no[n].jd = dianxian[i].w824;
        dianxian[i].w828 = n;
        n++;
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++)
            a[i][j] = 0;
        b[i] = 0;
        answer[i] = 0;
    }
    for (i = 0; i < 500; i++) {
        if (dianzu[i].used == 0)
            break;
        I++;
        a[I][dianzu[i].no1] = 1;
        a[I][dianzu[i].no2] = -1;
        a[I][dianzu[i].no3] = -dianzu[i].r;
        b[I] = dianzu[i].e;
    }
    for (i = 0; i < 500; i++) {
        if (dianxian[i].mode == 0)
            break;
        I++;
        for (j = 1; j < 501; j++) {
            if (bianliang_no[j].jd == dianxian[i].w8) {
                n1 = bianliang_no[j].no;
                break;
            }
        }
        for (j = 1; j < 501; j++) {
            if (bianliang_no[j].jd == dianxian[i].w12) {
                n2 = bianliang_no[j].no;
                break;
            }
        }
        a[I][n1] = 1;
        a[I][n2] = -1;
        a[I][dianxian[i].w828] = -1e-8;
    }
    for (i = 0; i < 500; i++) {
        if (dianzu[i].used == 0)
            break;
        I++;
        for (j = 0; j < 500; j++) {
            if (dianxian[j].mode == 0)
                break;
            if (dianxian[j].w8 == dianzu[i].jd1)
                a[I][dianxian[j].w828] = 1;
            else if (dianxian[j].w12 == dianzu[i].jd1)
                a[I][dianxian[j].w828] = -1;
        }
        a[I][dianzu[i].no3] = 1;
    }
    for (i = 0; i < 500; i++) {
        if (dianzu[i].used == 0)
            break;
        I++;
        for (j = 0; j < 500; j++) {
            if (dianxian[j].mode == 0)
                break;
            if (dianxian[j].w8 == dianzu[i].jd2)
                a[I][dianxian[j].w828] = 1;
            else if (dianxian[j].w12 == dianzu[i].jd2)
                a[I][dianxian[j].w828] = -1;
        }
        a[I][dianzu[i].no3] = -1;
    }
    a[I][1] = 1;
    for (i = 2; i <= I; i++)
        a[I][i] = 0;
    return 0;
}

/* Empty, nobody calls it; name ours. */
void write_hls_end()
{
}

/* write_answer - 0x5C515C. The way back: the solution goes into the wires
 * and the branches, and from the branches into the records. The branches
 * are found again by their terminal ids. */
void write_answer()
{
    int i, j;
    for (i = 0; i < 500; i++) {
        if (dianxian[i].mode == 0)
            break;
        dianxian[i].d832 = answer[dianxian[i].w828];
    }
    for (i = 0; i < 500; i++) {
        if (dianzu[i].used == 0)
            break;
        dianzu[i].v1 = answer[dianzu[i].no1];
        dianzu[i].v2 = answer[dianzu[i].no2];
        dianzu[i].i = answer[dianzu[i].no3];
        dianzu[i].v = dianzu[i].v1 - dianzu[i].v2;
    }
    for (i = 0; i < 200; i++) {
        if (fact_two_obj[i].flag == 0)
            break;
        for (j = 0; j < 500; j++) {
            if (dianzu[j].used == 0)
                break;
            if (fact_two_obj[i].jd[2] == dianzu[j].jd3)
                fact_two_obj[i].d304 = dianzu[j].i;
            if (fact_two_obj[i].jd[0] == dianzu[j].jd1)
                fact_two_obj[i].d288 = dianzu[j].v1;
            if (fact_two_obj[i].jd[1] == dianzu[j].jd2)
                fact_two_obj[i].d296 = dianzu[j].v2;
        }
    }
    for (i = 0; i < 50; i++) {
        if (fact_ddszkg[i].w12 == 0)
            break;
        for (j = 0; j < 500; j++) {
            if (dianzu[j].used == 0)
                break;
            if (fact_ddszkg[i].w24 == dianzu[j].jd1)
                fact_ddszkg[i].d72 = dianzu[j].v1;
            if (fact_ddszkg[i].w36 == dianzu[j].jd2)
                fact_ddszkg[i].d80 = dianzu[j].v2;
            if (fact_ddszkg[i].w52 == dianzu[j].jd1)
                fact_ddszkg[i].d88 = dianzu[j].v1;
            if (fact_ddszkg[i].w56 == dianzu[j].jd2)
                fact_ddszkg[i].d96 = dianzu[j].v2;
        }
    }
    for (i = 0; i < 50; i++) {
        if (fact_dcjdq[i].w12 == 0)
            break;
        for (j = 0; j < 500; j++) {
            if (dianzu[j].used == 0)
                break;
            if (fact_dcjdq[i].w64 == dianzu[j].jd3)
                fact_dcjdq[i].d128 = dianzu[j].i;
            if (fact_dcjdq[i].w40 == dianzu[j].jd1)
                fact_dcjdq[i].d96 = dianzu[j].v1;
            if (fact_dcjdq[i].w52 == dianzu[j].jd2)
                fact_dcjdq[i].d104 = dianzu[j].v2;
            if (fact_dcjdq[i].w68 == dianzu[j].jd1)
                fact_dcjdq[i].d112 = dianzu[j].v1;
            if (fact_dcjdq[i].w80 == dianzu[j].jd2)
                fact_dcjdq[i].d120 = dianzu[j].v2;
        }
    }
    for (i = 0; i < 50; i++) {
        if (fact_hdbzq[i].w12 == 0)
            break;
        for (j = 0; j < 500; j++) {
            if (dianzu[j].used == 0)
                break;
            if (fact_hdbzq[i].w96 == dianzu[j].jd1)
                fact_hdbzq[i].d160 = dianzu[j].v1;
            if (fact_hdbzq[i].w108 == dianzu[j].jd2)
                fact_hdbzq[i].d168 = dianzu[j].v2;
            if (fact_hdbzq[i].w112 == dianzu[j].jd1)
                fact_hdbzq[i].d176 = dianzu[j].v1;
            if (fact_hdbzq[i].w124 == dianzu[j].jd2)
                fact_hdbzq[i].d184 = dianzu[j].v2;
            if (fact_hdbzq[i].w128 == dianzu[j].jd1)
                fact_hdbzq[i].d192 = dianzu[j].v1;
            if (fact_hdbzq[i].w140 == dianzu[j].jd2)
                fact_hdbzq[i].d200 = dianzu[j].v2;
            if (fact_hdbzq[i].w144 == dianzu[j].jd1)
                fact_hdbzq[i].d208 = dianzu[j].v1;
            if (fact_hdbzq[i].w156 == dianzu[j].jd2)
                fact_hdbzq[i].d216 = dianzu[j].v2;
        }
    }
    for (i = 0; i < 200; i++) {
        if (fact_3_15vbiao[i].w32 == 0)
            break;
        for (j = 0; j < 500; j++) {
            if (dianzu[j].used == 0)
                break;
            if (fact_3_15vbiao[i].w40 == dianzu[j].jd1)
                fact_3_15vbiao[i].d88 = dianzu[j].v1;
            if (fact_3_15vbiao[i].w52 == dianzu[j].jd2)
                fact_3_15vbiao[i].d96 = dianzu[j].v2;
            if (fact_3_15vbiao[i].w64 == dianzu[j].jd1)
                fact_3_15vbiao[i].d104 = dianzu[j].v1;
            if (fact_3_15vbiao[i].w76 == dianzu[j].jd2)
                fact_3_15vbiao[i].d112 = dianzu[j].v2;
        }
    }
    for (i = 0; i < 200; i++) {
        if (fact_06_3abiao[i].w32 == 0)
            break;
        for (j = 0; j < 500; j++) {
            if (dianzu[j].used == 0)
                break;
            if (fact_06_3abiao[i].w40 == dianzu[j].jd1)
                fact_06_3abiao[i].d88 = dianzu[j].v1;
            if (fact_06_3abiao[i].w52 == dianzu[j].jd2)
                fact_06_3abiao[i].d96 = dianzu[j].v2;
            if (fact_06_3abiao[i].w64 == dianzu[j].jd1)
                fact_06_3abiao[i].d104 = dianzu[j].v1;
            if (fact_06_3abiao[i].w76 == dianzu[j].jd2)
                fact_06_3abiao[i].d112 = dianzu[j].v2;
        }
    }
}

/* make_dlk_apart - 0x5C7228. Takes make_dlk_link's wires (mode 3) out
 * again. deal_dianxian_data moves the next wire into place i, which is
 * therefore looked at again. */
int make_dlk_apart()
{
    for (int i = 0; i < 500; i++) {
        if (dianxian[i].mode == 0)
            break;
        if (dianxian[i].mode == 3) {
            dianxian[i].mode = 0;
            deal_dianxian_data();
            i--;
        }
    }
    return 0;
}


QString     now_file;  /* unused vendor global */
int show_sign;
int creat_key;
int adjust_key;
int jie_dot_no;
int just_obj_no;
HhzRec      heihezi[100];
ZHU_SHI_S   zhu_shi_s[100];
FtoObj      fact_two_obj[200];
DdsRec      fact_ddszkg[50];
DcjRec      fact_dcjdq[50];
HdbRec      fact_hdbzq[50];
DxRec       dianxian[500];
DzRec       dianzu[500];
F3Rec       fact_3_15vbiao[200];
F3Rec       fact_06_3abiao[200];
FunGraphRec fun_graph[10];
BlRec bianliang_no[BIANLIANG_MAX];
int I;
int J;
/* 2008008 B = 501 x 501 doubles, the vendor's st_size and memset length
   (0x1EA3C8; corrected 2026-12-19 from 2000008, a misread of that hex). The
   solver addresses a as rows of 501 doubles, so the old size left the last
   rows, near I = 500, running into the next global. */
double a[501][501];
double b[501];
int over[501];
double answer[501];

void deal_dianxian_data()
{
    QString unused;
    for (int i = 0; i < 499; i++) {
        if (dianxian[i].mode == 0) {
            for (int j = i; j < 499; j++)
                dianxian[j] = dianxian[j + 1];
            break;
        }
    }
}

void deal_fact_dcjdq_data()
{
    for (int i = 0; i < 50; i++) {
        if (fact_dcjdq[i].w12 == 0) {
            for (int j = i; j < 49; j++)
                fact_dcjdq[j] = fact_dcjdq[j + 1];
            break;
        }
    }
}

void deal_fact_06_3abiao_data()
{
    for (int i = 0; i < 199; i++) {
        if (fact_06_3abiao[i].w32 == 0) {
            for (int k = 0; k < 500; k++) {
                if (dianxian[k].mode == 0)
                    break;
                if (dianxian[k].w8 == fact_06_3abiao[i].w52) {
                    dianxian[k].mode = 0;
                    deal_dianxian_data();
                    break;
                }
            }
            for (int j = i; j < 199; j++)
                fact_06_3abiao[j] = fact_06_3abiao[j + 1];
            return;
        }
    }
}

void deal_fact_3_15vbiao_data()
{
    for (int i = 0; i < 199; i++) {
        if (fact_3_15vbiao[i].w32 == 0) {
            for (int k = 0; k < 500; k++) {
                if (dianxian[k].mode == 0)
                    break;
                if (dianxian[k].w8 == fact_3_15vbiao[i].w52) {
                    dianxian[k].mode = 0;
                    deal_dianxian_data();
                    break;
                }
            }
            for (int j = i; j < 199; j++)
                fact_3_15vbiao[j] = fact_3_15vbiao[j + 1];
            return;
        }
    }
}

void deal_fact_hdbzq_data()
{
    for (int i = 0; i < 50; i++) {
        if (fact_hdbzq[i].w12 == 0) {
            for (int k = 0; k < 500; k++) {
                if (dianxian[k].mode == 0)
                    break;
                if (dianxian[k].w8 == fact_hdbzq[i].w108) {
                    dianxian[k].mode = 0;
                    deal_dianxian_data();
                    dianxian[k].mode = 0;
                    deal_dianxian_data();
                    dianxian[k].mode = 0;
                    deal_dianxian_data();
                    break;
                }
            }
            for (int j = i; j < 49; j++)
                fact_hdbzq[j] = fact_hdbzq[j + 1];
            return;
        }
    }
}

void deal_fact_ddszkg_data()
{
    for (int i = 0; i < 50; i++) {
        if (fact_ddszkg[i].w12 == 0) {
            for (int k = 0; k < 500; k++) {
                if (dianxian[k].mode == 0)
                    break;
                if (dianxian[k].w8 == fact_ddszkg[i].w36) {
                    dianxian[k].mode = 0;
                    deal_dianxian_data();
                    break;
                }
            }
            for (int j = i; j < 49; j++)
                fact_ddszkg[j] = fact_ddszkg[j + 1];
            return;
        }
    }
}

void deal_zhu_shi_s_data()
{
    for (int i = 0; i < 100; i++) {
        if (zhu_shi_s[i].flag == 0) {
            for (int j = i; j < 99; j++)
                zhu_shi_s[j] = zhu_shi_s[j + 1];
            break;
        }
    }
}
