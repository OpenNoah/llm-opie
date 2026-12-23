#ifndef DMSSTATRESULTDLG_H
#define DMSSTATRESULTDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qstring.h>

class QGridLayout;
class QTextBrowser;
class QWidget;

class DMSStatResultdlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSStatResultdlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatResultdlg();
    void initUI();
    void showResult(int, QString);

public:
    QGridLayout *           m_212;
    QTextBrowser *          m_216;
    int                     m_220;
    int                     m_224;
    int                     m_228;
    int                     m_232;
    QString                 m_236;
    QString                 m_240;
    int                     m_244;
    int                     m_248;
    int                     m_252;
    int                     m_256;
    QString                 m_260;
    QString                 m_264;
    int                     m_268;
};

#endif
