#ifndef NK2WINDOW_H
#define NK2WINDOW_H

// NK2Window: the first state of the NK2 framework's window. It is a QMainWindow here (an
// NMQWidget in ../early and ../src) and the dialog is built on it; its title-bar buttons
// are the NK2SkinButtons of a hidden MyToolBar. Used by WDJK (libdesktopsearch has the
// same state).

#include "nmqmainwindow.h"
#include "mytoolbar.h"

class NK2SkinButton;

class NK2Window : public NMQMainWindow
{
    Q_OBJECT
public:
    // flags: bit 0 no task bar, bit 1 an "up" button that closes, bit 2 minimise button
    // (WStyle_Minimize), bit 6 quit the application on Escape/Enter.
    NK2Window(QWidget *parent = 0, const char *name = 0, ulong flags = 0, uint f = 0);
    ~NK2Window();

    // Not referenced in the vendor's binary (not in its dynamic symbol table; the name of
    // backPixmap is ours).
    void setCloseForAppQuit();
    MyToolBar *customBar() const;
    void setChildNo(QWidget *w, long no);
    QPixmap backPixmap() const;

    int buttonNo(WindowDecorationInterface::Button b) const;
    void initUI();
    void initLastButtons();

    virtual QImage  GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual int     GetButtonIntervalWidth(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    virtual void    ButtonClicked(WindowDecorationInterface::Button);

public slots:
    void repaintTitleBar();
    void slotMinimized();
    void slotFullScreen();

private slots:
    void titleBarChildInserted(QWidget *);
    void titleBarChildRemoved(QWidget *);

protected:
    virtual bool event(QEvent *);
    virtual void keyPressEvent(QKeyEvent *);
    virtual void mousePressEvent(QMouseEvent *);
    virtual void mouseMoveEvent(QMouseEvent *);
    virtual void closeEvent(QCloseEvent *);

    ulong          m_flags;
    int            m_btnBase;       // number of buttons of the window itself
    NK2SkinButton *m_upButton;
    MyToolBar     *m_customBar;
    QPoint         m_lastPos;
    bool           m_fixed;         // set to FALSE by initUI() and never changed
};

#endif // NK2WINDOW_H
