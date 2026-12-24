#ifndef CMATHPARSER_H
#define CMATHPARSER_H

// The formula parser (CMathParser, CLexer, CSymTable, CStrMap; see mathparser.h) and DMSPTreeDemo.

#include <qcanvas.h>

#include "mathparser.h"
#include "dmshostcanvas.h"

class PTree;
class QCanvasText;
class QKeyEvent;
class QMouseEvent;
class QPushButton;
class QTimer;
class QTimerEvent;
class QWidget;

class DMSPTreeDemo : public QCanvasView
{
    Q_OBJECT
public:
    DMSPTreeDemo(QCanvas *, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    virtual ~DMSPTreeDemo();
    virtual void viewportMouseMoveEvent(QMouseEvent *);
    virtual void timerEvent(QTimerEvent *);
    virtual void keyPressEvent(QKeyEvent *);
    void setPTree(PTree *);

public slots:
    void ShowDemo();
    void ShowDisk();
    void ShowInfo();
    void SwitchTimer();
    void Close();

public:
    int                     m_timerId;
    bool                    m_running;
    PTree *                 m_tree;
    QCanvas *               m_canvas;
    QPushButton *           m_switchButton;
    QPushButton *           m_closeButton;
    QCanvasText *           m_info;
    QCanvasText *           m_title;
    QTimer *                m_infoTimer;
};

#endif
