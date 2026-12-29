#ifndef DMATHVIEW_H
#define DMATHVIEW_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsnames.h"

#include <qcanvas.h>
#include <qpoint.h>
#include <qstring.h>

class QCloseEvent;
class QCustomEvent;
class QMouseEvent;
class QPainter;
class QResizeEvent;
class QWidget;

class DMathView : public QCanvasView
{
    Q_OBJECT
public:
    DMathView(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    DMathView(QCanvas *, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    virtual ~DMathView();
    virtual void viewportResizeEvent(QResizeEvent *);
    virtual void drawContents(QPainter *, int, int, int, int);
    virtual void contentsMouseMoveEvent(QMouseEvent *);
    virtual void contentsMouseReleaseEvent(QMouseEvent *);
    virtual void contentsMousePressEvent(QMouseEvent *);
    virtual void closeEvent(QCloseEvent *);
    virtual void customEvent(QCustomEvent *);
    void LoadStatTable(QString);
    void pauseCartoonNeplayer();
    void stopCartoonNeplayer();
    void resumeCartoonNeplayer();
    void ErasureTrace();
    void playCartoonNeplayer();
    void ZoomDms(int, int);
    void ZoomRadio(double);
    int loadFromNeplayer(unsigned char *, int);

public slots:
    void setPolarCoodinates(bool);
    void setMyGrid(bool);
    void setMyAxes(bool);
    void drawDMSshape(int);
    void displayMoveDlg();
    void addMoveObject(QPoint, double, double);
    void updateMoving();
    int saveAllObject(QString &);
    int loadAllObject(QString &);
    void initialize();
    int saveAllObjectRecord(bool, QString);

public:
    int                     m_196[3];    // not seen in use
    int                     m_208;
    int                     m_212;
    bool                    m_216;
};

#endif
