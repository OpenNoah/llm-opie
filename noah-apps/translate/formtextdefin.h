/*
 * formtextdefin.h: formTextDefin, the texts of the windows of 双向翻译
 * (translate) in English (language 0) or Chinese. Every window makes one
 * with language 1.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 72); member names are ours.
 */
#ifndef FORMTEXTDEFIN_H
#define FORMTEXTDEFIN_H

#include <qstring.h>

class QTextCodec;

class formTextDefin
{
public:
    formTextDefin(int language);
    ~formTextDefin();

    QString title;              /* +0x00 双向翻译 */
    QString e2c;                /* +0x04 英译中 */
    QString c2e;                /* +0x08 中译英 */
    QString quit;               /* +0x0c 退出 */
    QString readResult;         /* +0x10 看译文 */
    QString cancel;             /* +0x14 取消 */
    QString wait;               /* +0x18 请等待..... */
    QString cannotRead;         /* +0x1c */
    QString tooBig;             /* +0x20 */
    QTextCodec *codec;          /* +0x24 GBK */
    QString resultTitle;        /* +0x28 文章翻译结果 */
    QString save;               /* +0x2c 保存 */
    QString exists;             /* +0x30 */
    QString cannotWrite;        /* +0x34 */
    QString saved;              /* +0x38 */
    QString noSpace;            /* +0x3c */
    QString original;           /* +0x40 原文 */
    QString translation;        /* +0x44 译文 */
};

#endif
