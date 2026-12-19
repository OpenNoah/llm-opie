/*
 * qpetfightanswerdata.h: the description of one fight/quiz encounter, filled
 * from the fight .ini files by the random_trigger_* code (unit u26), which
 * also holds the implicit (weak) operator=. Vendor TU 0x62f220..0x62f8f8.
 *
 * Member names are by offset; their meaning follows u26's readers.
 */
#ifndef QPETFIGHTANSWERDATA_H
#define QPETFIGHTANSWERDATA_H

#include <qstring.h>
#include <qstringlist.h>

/* size 92 */
class QPetFightAnswerData
{
public:
    QPetFightAnswerData();
    ~QPetFightAnswerData();

    int v00;                        /* +0x00 */
    int v04;                        /* +0x04 */
    QString s08;                    /* +0x08 */
    int v0c;                        /* +0x0c */
    int v10;                        /* +0x10 */
    int v14;                        /* +0x14 */
    int v18;                        /* +0x18 */
    int v1c;                        /* +0x1c */
    QString s20;                    /* +0x20 */
    QString s24;                    /* +0x24 */
    int v28;                        /* +0x28 */
    int v2c;                        /* +0x2c */
    int v30;                        /* +0x30 */
    int v34;                        /* +0x34 */
    QString s38;                    /* +0x38 */
    int v3c;                        /* +0x3c */
    int v40;                        /* +0x40 */
    QString s44;                    /* +0x44 */
    QString s48;                    /* +0x48 */
    QStringList l4c;                /* +0x4c */
    QStringList l50;                /* +0x50 */
    int v54;                        /* +0x54 */
    int v58;                        /* +0x58 */
};

#endif
