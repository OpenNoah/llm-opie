#ifndef NK2WINDOW_H
#define NK2WINDOW_H

// NK2Window: the NK2 framework's top-level window, an NMQWidget with
// custom title-bar buttons, taken from a hidden MyToolBar of NK2SkinButtons, and QDialog's
// protocol (exec, done, accept, reject). The dms revision (np1501/notes/55-dms.md).

#include "nmqwidget.h"
#include "mytoolbar.h"
#include "nk2common.h"

class QBoxLayout;

class NK2Window : public NMQWidget
{
    Q_OBJECT
public:
    // flags: bit 0 no task bar, bit 2 minimise button (WStyle_Minimize), bit 6 quit the
    // application on Escape/Enter.
    NK2Window(QWidget *parent = 0, const char *name = 0, ulong flags = 0, uint f = 0);
    ~NK2Window();

public slots:
    void repaintTitleBar();

protected slots:
    virtual void done(int);
    virtual void accept();
    virtual void reject();

public:
    bool taskbarIsVisible();
    void setCloseForAppQuit();
    void setChildNo(QWidget *w, long no);

    MyToolBar *customBar() const;
    void setCentralWidget(QWidget *w);
    int buttonNo(WindowDecorationInterface::Button b) const;
    int exec(bool maximized);
    void initUI();
    void resetCaption();

    virtual void setCaption(const QString &c);
    virtual void hide();

    virtual QImage  GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual int     GetButtonIntervalWidth(WindowDecorationInterface::Button);
    virtual int     GetButtonWidth(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    virtual void    ButtonClicked(WindowDecorationInterface::Button);

private slots:
    void titleBarChildInserted(QWidget *);
    void titleBarChildRemoved(QWidget *);

protected:
    virtual void keyPressEvent(QKeyEvent *);
    virtual void resizeEvent(QResizeEvent *);
    virtual void closeEvent(QCloseEvent *);

    ulong       m_flags;
    int         m_btnBase;
    MyToolBar  *m_customBar;
    QBoxLayout *m_centralLayout;
    uint        m_inLoop : 1;
    QString     m_caption;
    int         m_result;
};

#endif // NK2WINDOW_H
