#ifndef DMSPANELPUSHBUTTON_H
#define DMSPANELPUSHBUTTON_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qstring.h>
#include <qwidget.h>

class QMouseEvent;
class QPushButton;
class QObject;

class DMSPanelPushbutton : public QWidget
{
public:
    DMSPanelPushbutton(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    virtual ~DMSPanelPushbutton();
    virtual void mousePressEvent(QMouseEvent *);
    virtual void mouseMoveEvent(QMouseEvent *);
    void setButtonText(QString);
    void initUI();

public:
    QPushButton *           m_156;
    int                     m_160;
    int                     m_164;
    bool                    m_168;
};

#endif
