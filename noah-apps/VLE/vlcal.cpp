/*
 * vlcal.cpp — VLE's program interpreter translation unit.
 *
 * The vendor TU at 0x592168..0x5AD000 holds str_bl_to_str, dingyibl,
 * pantrim, sheadhave, stotree, allstotree, alltreecal, pancal, sto01,
 * nowzx, jdpd, pd and runcx (np1501 notes 16 §49). Only dingyibl is
 * reconstructed so far. Keeping it in its own small TU matters: GCC
 * 4.1's unit inline-growth budget decides which of its 60
 * name + "suffix" sites stay out-of-line calls, as in the vendor.
 */
#include <qobject.h>
#include <qstring.h>
#include "vlallbl.h"

extern int fact_two_obj[];     /* vlecanvasview.cpp */
extern int fact_hdbzq[];
extern int fact_3_15vbiao[];
extern int fact_06_3abiao[];

void dingyibl(int i, int type)
{
    /* @0x5927EC (91592 B): define object i's simulation variables in
     * myallbl by its type: "<name>.u/.i/.p" (and the rheostat's
     * left/right set), each with i4 = 1, i8 = 0 and the description
     * "<name> <tr(...)>" in both +56 and +40 (np1501 notes 16 §49).
     * Types without a case define nothing. */
    switch (type) {
    case 1: {
        QString& nm = *(QString*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 4: {
        QString& nm = *(QString*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        break;
    }
    case 6: {
        QString& nm = *(QString*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 12: {
        QString& nm = *(QString*)(void*)(fact_hdbzq + i * 56);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".lu";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xd7\xf3\xb5\xe7\xd1\xb9");   /* " 左电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xd7\xf3\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".li";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xd7\xf3\xb5\xe7\xc1\xf7");   /* " 左电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xd7\xf3\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".lr";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xd7\xf3\xb5\xe7\xd7\xe8");   /* " 左电阻" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xd7\xf3\xb5\xe7\xd7\xe8");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".ru";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xd3\xd2\xb5\xe7\xd1\xb9");   /* " 右电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xd3\xd2\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".ri";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xd3\xd2\xb5\xe7\xc1\xf7");   /* " 右电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xd3\xd2\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".rr";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xd3\xd2\xb5\xe7\xd7\xe8");   /* " 右电阻" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xd3\xd2\xb5\xe7\xd7\xe8");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xd7\xdc\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 总消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xd7\xdc\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 13: {
        QString& nm = *(QString*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 14: {
        QString& nm = *(QString*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 21: {
        QString& nm = *(QString*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 22: {
        QString& nm = *(QString*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 23: {
        QString& nm = *(QString*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 24: {
        QString& nm = *(QString*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 25: {
        QString& nm = *(QString*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 53: {
        QString& nm = *(QString*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 55: {
        QString& nm = *(QString*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 61: {
        QString& nm = *(QString*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 51: {
        QString& nm = *(QString*)(void*)(fact_06_3abiao + i * 36);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 52: {
        QString& nm = *(QString*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 62: {
        QString& nm = *(QString*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 41: {
        QString& nm = *(QString*)(void*)(fact_3_15vbiao + i * 36);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");   /* " 消耗功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xcf\xfb\xba\xc4\xb9\xa6\xc2\xca");
        break;
    }
    case 2: {
        QString& nm = *(QString*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".u";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");   /* " 电压" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xd1\xb9");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".p";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");   /* " 输出功率" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xca\xe4\xb3\xf6\xb9\xa6\xc2\xca");
        break;
    }
    case 5: {
        QString& nm = *(QString*)(void*)(fact_two_obj + i * 78);
        myallbl.num++;
        myallbl.b[myallbl.num - 1].name = nm + ".i";
        myallbl.b[myallbl.num - 1].text = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");   /* " 电流" */
        myallbl.b[myallbl.num - 1].i4 = 1;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s40 = nm + QObject::tr("\x20\xb5\xe7\xc1\xf7");
        break;
    }
    }
}
