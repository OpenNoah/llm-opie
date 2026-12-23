#ifndef NK2WINDOW_H
#define NK2WINDOW_H

#include "nmqwidget.h"
#include "mytoolbar.h"

class NK2SkinButton;
class QBoxLayout;

class NK2Window : public NMQWidget
{
    Q_OBJECT
public:
    NK2Window(QWidget *parent = 0, const char *name = 0,
              uint flags = 0, uint f = 0);

    ~NK2Window();

    bool taskbarIsVisible();

public slots:                  /* the vendor's six, in moc order */
    void repaintTitleBar();

protected slots:               /* vendor moc access 1 */
    virtual void done(int);
    virtual void accept();
    virtual void reject();

private slots:                 /* vendor moc access 0 */
    void titleBarChildInserted(QWidget *);
    void titleBarChildRemoved(QWidget *);

public:
    /* NMTitleButtonsInterface overrides (NK2Widget's set, byte-identical
     * vendor bodies). */
    virtual QImage  GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual int     GetButtonIntervalWidth(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    virtual int     GetButtonWidth(WindowDecorationInterface::Button);
    virtual void    ButtonClicked(WindowDecorationInterface::Button);

    virtual void setCaption(const QString &);
    virtual void hide();

    void initUI();
    void resetCaption();
    void setCentralWidget(QWidget *);
    MyToolBar *customBar() const;       /* vendor: unsymbolized */
    int  buttonNo(WindowDecorationInterface::Button) const;

protected:
    virtual void keyPressEvent(QKeyEvent *);
    virtual void resizeEvent(QResizeEvent *);
    virtual void closeEvent(QCloseEvent *);

    uint        m_flags;          /* +200 */
    int         m_btnBase;        /* +204 */
    MyToolBar  *m_customBar;      /* +208 */
    QBoxLayout *m_centralLayout;  /* +212 */
    uint        m_inLoop : 1;
    QString     m_caption;        /* +220 */
    int         m_execResult;     /* +224 */
};

#endif /* NK2WINDOW_H */