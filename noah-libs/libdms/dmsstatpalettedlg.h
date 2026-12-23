#ifndef DMSSTATPALETTEDLG_H
#define DMSSTATPALETTEDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmstypes.h"
#include "nmqdialog.h"

class QPaintEvent;
class QPainter;
class QTextBrowser;
class QWidget;

class DMSStatPalettedlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSStatPalettedlg(tag_StatPalette, QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatPalettedlg();
    virtual void paintEvent(QPaintEvent *);
    void initUI();
    tag_StatPalette getSetPalette();
    void coordinateToPels(QPainter *, double, double);
    int getPhysicsY(double);
    int getPhysicsX(double);

public:
    QTextBrowser *          m_212;
    tag_StatPalette         m_216;
};

#endif
