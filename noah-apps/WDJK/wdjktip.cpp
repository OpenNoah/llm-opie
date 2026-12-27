#include <qapplication.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "wdjktip.h"
#include "wdjktextview.h"
#include "wdjkdictanalyze.h"
#include "clistmainview.h"
#include "clistviewopen.h"
#include "cmsgforwindow.h"
#include "wdjkglobal.h"

#define GBK(s) QTextCodec::codecForName("GBK")->toUnicode(s)

extern WDJKTextView *g_pTextView;       // main.cpp
extern int transferNum;

WDJKTip::WDJKTip(QWidget *parent, const char *name)
    : QDialog(parent, name, TRUE, WStyle_Customize)
{
    QPalette pal(palette());
    pal.setColor(QColorGroup::Foreground, Qt::white);
    setPalette(pal);
    setFixedSize(192, 56);
    setBackgroundPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "Infobackimage.png"));
    initParams();
    m_label = new QLabel("  " + tr("   搜索中,请稍候..."), this);
    m_label->setBackgroundOrigin(ParentOrigin);
    m_label->setBackgroundPixmap(*backgroundPixmap());
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->addWidget(m_label);
    m_timer = startTimer(100);
}

WDJKTip::~WDJKTip()
{
    if (m_label)
        delete m_label;
}

void WDJKTip::initParams()
{
    m_label = 0;
    m_timer = 0;
    m_keyword = "";
    m_path = "";
    m_chinese = FALSE;
}

void WDJKTip::setTipInfo(const QString &keyword, const QString &path)
{
    m_keyword = keyword;
    m_path = path;
    for (int i = 0; i < keyword.length(); i++) {
        QChar c = keyword.at(i);
        if (IsChinese(&c))
            m_chinese = TRUE;
    }
}

void WDJKTip::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == m_timer) {
        killTimers();
        bool latin = TRUE;
        int length = m_keyword.length();
        int i;
        for (i = 0; i < length; i++) {
            if (!isalnum(m_keyword[i].latin1()) && !isspace(m_keyword[i].latin1()))
                latin = FALSE;
        }
        WDJKDictAnalyze analyze(QTextCodec::codecForName("GBK")->fromUnicode(m_path));
        analyze.GetSentences(QTextCodec::codecForName("GBK")->fromUnicode(m_keyword));
        bool other = FALSE;
        for (i = 0; i < length; i++) {
            if (!isalnum(m_keyword[i].latin1()) && m_keyword[i].latin1() != ' ')
                other = TRUE;
        }
        bool wrong = FALSE;
        if (!m_chinese)
            wrong = other;
        if (resultNum == 0) {
            CMsgForWindow msg(1);
            msg.exec();
            exit(0);
        } else {
            if (wrong) {
                CMsgForWindow msg(1);
                msg.exec();
                exit(0);
            } else {
                if (latin) {
                    if (transferNum == 0) {
                        transferNum = 1;
                        g_pTextView = new WDJKTextView(GBK(m_keyword.latin1()).latin1(), qApp->mainWidget());
                        if (g_pTextView == 0)
                            printf("g_pTextView constructed Failed~~~\n");
                        g_pTextView->showMaximized();
                        close();
                        g_pTextView->exec(FALSE);
                        if (g_pTextView) {
                            delete g_pTextView;
                            g_pTextView = 0;
                        }
                    } else {
                        close();
                        if (g_pTextView->m_listMainView) {
#ifndef __mips__
                            if (g_pTextView->m_listMainView->m_listViewOpen)
#endif
                            g_pTextView->m_listMainView->m_listViewOpen->hide(); // vendor bug: may be 0
                            g_pTextView->m_listMainView->hide();
                        }
                        g_pTextView->m_page = 0;
                        g_pTextView->setKeyWord(GBK(m_keyword.latin1()).latin1());
                        QTimer::singleShot(0, this, SLOT(procShowAndFresh()));
                    }
                } else {
                    if (transferNum == 0) {
                        transferNum = 1;
                        g_pTextView = new WDJKTextView(QTextCodec::codecForName("GBK")->fromUnicode(m_keyword));
                        if (g_pTextView == 0)
                            printf("g_pTextView constructed Failed~~~\n");
                        g_pTextView->showMaximized();
                        close();
                        g_pTextView->exec(FALSE);
                        if (g_pTextView) {
                            delete g_pTextView;
                            g_pTextView = 0;
                        }
                    } else {
                        close();
                        if (g_pTextView->m_listMainView) {
#ifndef __mips__
                            if (g_pTextView->m_listMainView->m_listViewOpen)
#endif
                            g_pTextView->m_listMainView->m_listViewOpen->hide(); // vendor bug: may be 0
                            g_pTextView->m_listMainView->hide();
                        }
                        g_pTextView->m_page = 0;
                        g_pTextView->setKeyWord(QTextCodec::codecForName("GBK")->fromUnicode(m_keyword));
                        QTimer::singleShot(0, this, SLOT(procShowAndFresh()));
                    }
                }
            }
        }
    }
    QObject::timerEvent(e);
}

void WDJKTip::procShowAndFresh()
{
    g_pTextView->getShowText();
    g_pTextView->getFreshHeight();
    g_pTextView->getResetStatusButton();
}

// 。．？；］“”（）
static const unsigned short s_otherSymbols[] = {
    0xA1A3, 0xA3AE, 0xA3BF, 0xA3BB, 0xA3DD, 0xA1B0, 0xA1B1, 0xA3A8, 0xA3A9
};

bool WDJKTip::IsChineseComma(const unsigned char *s)
{
    return s[0] == 0xA3 && s[1] == 0xAC;        // ，
}

int WDJKTip::IsChineseOtherSymbol(const unsigned char *s)
{
    for (int i = 0; i < 9; i++) {
        if (((s[0] << 8) | s[1]) == s_otherSymbols[i])
            return -1;                          // vendor: -1 for yes
    }
    return 0;
}

bool WDJKTip::IsChineseAlpha(const unsigned char *s)
{
    return s[0] == 0xA3 && ((s[1] >= 0xC1 && s[1] <= 0xDA) || (s[1] >= 0xE1 && s[1] <= 0xFA));
}

bool WDJKTip::IsChineseNumeral(const unsigned char *s)
{
    return s[0] == 0xA3 && s[1] >= 0xB0 && s[1] <= 0xB9;
}

bool WDJKTip::IsChinese(const QChar *c)
{
    QString s(*c);
    char gbk[3] = "";
    strcpy(gbk, QTextCodec::codecForName("gbk")->fromUnicode(s));
    bool ret = false;
    if (!IsChineseComma((const unsigned char *)gbk) &&
        !IsChineseOtherSymbol((const unsigned char *)gbk) &&
    !IsChineseAlpha((const unsigned char *)gbk) &&
    !IsChineseNumeral((const unsigned char *)gbk)) {
        unsigned char b = gbk[0];
        if (b >= 0x81 && b <= 0xA0)
            ret = true;
        else
            ret = b >= 0xAA && b <= 0xFE;
    }
    return ret;
}
