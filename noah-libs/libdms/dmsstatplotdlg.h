#ifndef DMSSTATPLOTDLG_H
#define DMSSTATPLOTDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qstring.h>

class DMS;
class DMathView;
class DMSAxesAndGridItem;
class DMSFunction;
class QGridLayout;
class QTextBrowser;
class QWidget;

class DMSStatPlotdlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSStatPlotdlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatPlotdlg();
    void initUI();
    void statConstruct(QString, QString, int, double);
    void zoomDms();
    int zoomTime(double);

public:
    QGridLayout *           m_212;
    DMS *                   m_216;
    DMathView *             m_220;
    DMSAxesAndGridItem *    m_224;
    DMSFunction *           m_228;
    QTextBrowser *          m_232;
    int                     m_236;
    int                     m_240;
    int                     m_244;
    int                     m_248;
    QString                 m_252;
    QString                 m_256;
    int                     m_260;
    int                     m_264;
    int                     m_268;
    int                     m_272;
    QString                 m_276;
    QString                 m_280;
    int                     m_284;
};

#endif
