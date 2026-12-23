#ifndef NK2WINDOW_H
#define NK2WINDOW_H

// NK2Window: the NK2 framework's top-level window (an NMQWidget with custom title-bar
// buttons, taken from a hidden MyToolBar of NK2SkinButtons) that can also run modal
// (exec). The search apps' revision (VLE: noah-apps/VLE/nk2window.h).

#include "nmqwidget.h"
#include "mytoolbar.h"

class QBoxLayout;
class QTimer;

class NK2Window : public NMQWidget
{
    Q_OBJECT
public:
    // flags: bit 0 no task bar, bit 2 minimise button (WStyle_Minimize), bit 6 quit the
    // application on Escape/Enter.
    NK2Window(QWidget *parent = 0, const char *name = 0, ulong flags = 0, uint f = 0);
    ~NK2Window();

    // Unreferenced in the vendor binary (not in its dynamic symbol table).
    void setCloseForAppQuit();
    void setChildNo(QWidget *w, long no);

    MyToolBar *customBar() const;
    void setCentralWidget(QWidget *w);
    int buttonNo(WindowDecorationInterface::Button b) const;
    int exec(bool maximized);
    void initUI();
    void resetCaption();

    virtual void setCaption(const QString &c);

    virtual QImage  GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual int     GetButtonIntervalWidth(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    virtual void    ButtonClicked(WindowDecorationInterface::Button);

public slots:
    void repaintTitleBar();

private slots:
    void titleBarChildInserted(QWidget *);
    void titleBarChildRemoved(QWidget *);
    void resetTitleBtnClicked();

protected:
    virtual void keyPressEvent(QKeyEvent *);
    virtual void resizeEvent(QResizeEvent *);
    virtual void closeEvent(QCloseEvent *);

    ulong       m_flags;
    int         m_btnBase;
    MyToolBar  *m_customBar;
    QBoxLayout *m_centralLayout;
#ifdef NOAH_HOST_RESIZE
    class NoahPage *m_page;         // host builds: windows of any size
#endif
    uint        m_inLoop : 1;
    QString     m_caption;
    bool        m_btnClicked;     // a title button was pressed in the last 5 s
    QTimer     *m_btnTimer;
};

#endif // NK2WINDOW_H
