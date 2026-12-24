#ifndef NK2WIDGET_H
#define NK2WIDGET_H

#include "nmqwidget.h"
#include "mytoolbar.h"
#include "nk2pub.h"

class NK2SkinButton;
class QBoxLayout;

class NK2Widget : public NMQWidget
{
    Q_OBJECT
public:
    NK2Widget(QWidget *parent = 0, const char *name = 0,
              unsigned long flags = 0, uint f = 0);

    ~NK2Widget();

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
    /* NMTitleButtonsInterface overrides (NK2Dialog's set, byte-identical
     * vendor bodies except GetButtonImage/GetButtonIntervalWidth — see the
     * header notes). */

    virtual QImage  GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual int     GetButtonIntervalWidth(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    virtual int     GetButtonWidth(WindowDecorationInterface::Button);
    virtual void    ButtonClicked(WindowDecorationInterface::Button);

    /* the dialog protocol, re-implemented on the widget base (the vendor's
     * moc lists them as slots — declared so below) */

    virtual void setCaption(const QString &);
    virtual void hide();

    void initUI();
    void resetCaption();
    void setCentralWidget(QWidget *);
    MyToolBar *customBar() const;
    bool taskbarIsVisible();     /* uncalled in VLP; NK2Window and NK2Dialog have it too */
    void setQuitOnEsc();                /* uncalled; name ours */
    void setChildNo(QObject* o, int no); /* uncalled; name ours */
    int exec(bool maximized);          /* uncalled; name ours */
    int  buttonNo(WindowDecorationInterface::Button) const;

protected:
    virtual void keyPressEvent(QKeyEvent *);
    virtual void resizeEvent(QResizeEvent *);
    virtual void closeEvent(QCloseEvent *);

    uint        m_flags;          /* vendor +200: bit2 = WType_Popup-ish,
                                     bit3 = WType_Desktop-ish,
                                     bit6 (0x40) = quit-app on Esc-close */
    int         m_btnBase;        /* vendor +204: 0 in initUI; buttonNo base */
    MyToolBar  *m_customBar;      /* vendor +208 */
    QBoxLayout *m_centralLayout;  /* vendor +212: lazy QHBoxLayout */
    uint        m_inLoop : 1;     /* vendor +216 bit0 = inside the (absent)
                                     exec loop; a bitfield (see nk2window.h) */
    QString     m_caption;        /* vendor +220 */
    int         m_execResult;     /* vendor +224: done()'s result — written,
                                     never read in-class (no exec()) */
};

#endif /* NK2WIDGET_H */