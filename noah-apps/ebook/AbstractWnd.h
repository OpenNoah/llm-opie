/*
 * AbstractWnd.h: the base of ebook's windows, and Qt widgets with small changes that
 * the windows use. WndController creates one window for each E_WndFlag and shows one at
 * a time with Activate() and Unactivate().
 *
 * Reconstructed from the vendor binary; member names are ours.
 */
#ifndef ABSTRACTWND_H
#define ABSTRACTWND_H

#include <qlineedit.h>
#include <qlistview.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qscrollbar.h>
#include <nmqwidget.h>

#include "commonfuncs.h"

enum E_WndFlag {
    WND_READMODE = 0,
    WND_SPEED = 1,
    WND_FONT = 2,
    WND_BOOKMARK = 3,
    WND_BOOKMARKNAME = 4,
    WND_READ = 5,
    WND_FILESELECT = 6,
    WND_NONE = 7
};

/* Reports to procScrollBar(int) of its parent */
class NMScrollBar : public QScrollBar
{
public:
    NMScrollBar(QWidget *parent, const char *name = "NMScrollBar") : QScrollBar(parent, name)
    {
#line 189 "include/AbstractWnd.h"             /* the vendor's place, in the message */
        CHECK_PTR(parent);
#line 41 "AbstractWnd.h"
        m_parent = parent;
        connect(this, SIGNAL(valueChanged ( int )), parent, SLOT(procScrollBar(int)));
        setOrientation(Vertical);
        setGeometry(304, 0, 16, 194);
        setLineStep(1);
    }

private:
    QWidget *m_parent;
};

class NMQListView : public QListView
{
public:
    NMQListView(QWidget *parent = 0, const char *name = 0) : QListView(parent, name) {}
    void SetMode(int mode) { m_mode = mode; }

private:
    int m_unusedC4[2];
    int m_mode;                 /* set, never read */
    int m_unusedD0;
};

/* The two pictures are kept, but not drawn */
class NMQPushButton : public QPushButton
{
public:
    NMQPushButton(QWidget *parent = 0, const char *name = 0) : QPushButton(parent, name) {}
    void SetPixmap(const QPixmap &down, const QPixmap &gray)
    {
        m_down = down;
        m_gray = gray;
    }

private:
    QPixmap m_down;
    QPixmap m_gray;
    int m_unusedD0;
};

class NMLineEdit : public QLineEdit
{
public:
    NMLineEdit(QWidget *parent = 0, const char *name = 0) : QLineEdit(parent, name)
    {
        m_pos = 0;
        m_len = 0;
    }

private:
    int m_unusedCC[3];
    QString m_text;
    int m_unusedDC;
    int m_pos;
    int m_len;
};

class AbstractWnd : public NMQWidget
{
    Q_OBJECT
public:
    AbstractWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = false)
        : NMQWidget(parent, name, f, hasTaskBar)
    {
#ifndef NOAH_HOST_RESIZE
        setMaximumSize(320, 240);
#endif
        setFocusPolicy(StrongFocus);
    }
    virtual ~AbstractWnd() {}
    virtual E_WndFlag Flag() { return WND_NONE; }
    virtual int Activate() { return 0; }
    virtual int Unactivate() { return 0; }
#ifdef NOAH_HOST_RESIZE
    void showMaximized();       // at the place and size of the window before
#endif

protected:
    virtual int InitConstructData() { return 0; }
    virtual int FreeConstructData() { return 0; }
    virtual int InitActivateData() { return 0; }
    virtual int FreeActivateData() { return 0; }
};

#endif
