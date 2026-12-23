#ifndef DMSCTRLBUTTON_H
#define DMSCTRLBUTTON_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include <qcanvas.h>
#include <qlist.h>
#include <qstring.h>
#include <vector>

class DMSPanelPushbutton;
class QCanvasItem;
class QDataStream;
class QWidget;

class DMSCtrlButton : public DMSBaseAttribute, public QCanvasRectangle
{
    Q_OBJECT
public:
    DMSCtrlButton(QCanvas *);
    virtual ~DMSCtrlButton();
    virtual int rtti() const { return 3232; }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual int getRTTI() { return rtti(); }
    virtual void load(QDataStream &);
    virtual void save(QDataStream &);
    virtual bool getModified();
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setDmsHide(bool);
    void Relate(DMSBaseAttribute *);
    void dispMoving();
    void updateButton();
    void setText(QString);
    void setCtrlType(int);
    void setSpeed(int);
    void checkState();
    void changeState();
    void setDirecent(int);
    QString getText();
    int ctrlType() const { return m_356; }
    void cartoonOnClick();
    void moveOnClick();
    void addRelateItem(DMSBaseAttribute *);
    void makeButton(QWidget *);

    static QTimer *m_pTimer;                    // moves the objects of all buttons
    static QList<DMSCtrlButton> m_ItemIdList;   // all buttons

public slots:
    void onClick();

private slots:
    void cartoon();

public:
    int                     m_356;    // 1 shows and hides, 2 moves the points, 3 moves one point to the other
    bool                    m_360;    // moving or shown
    DMSPanelPushbutton *    m_364;
    QList<DMSBaseAttribute> m_368;
    int                     m_400;
    int                     m_404;
    std::vector<int>        m_408;
    int                     m_420;    // not seen in use
};

#endif
