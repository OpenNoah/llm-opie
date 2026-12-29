#ifndef DMSSTATPLOTDLG_H
#define DMSSTATPLOTDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsnames.h"
#include "dmstypes.h"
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
    tag_StatShow            m_236;
};

#endif
