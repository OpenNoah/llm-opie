#ifndef NK2DIALOG_H
#define NK2DIALOG_H

#include "nk2pub.h"
#include "nmqdialog.h"
#include "mytoolbar.h"

class NK2SkinButton;
class QBoxLayout;

class NK2Dialog : public NMQDialog
{
    Q_OBJECT
public:
    NK2Dialog(QWidget *parent = 0, const char *name = 0,
              uint flags = 0, bool modal = false, uint f = 0);
    ~NK2Dialog();

    /* NMTitleButtonsInterface overrides. (The vendor declared
     * GetButtonTip const — a non-override duplicate; we override the
     * interface's non-const virtual so interface dispatch reaches our
     * implementation, matching vendor behaviour.) */
    virtual QImage  GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual int     GetButtonIntervalWidth(WindowDecorationInterface::Button);
    virtual int     GetButtonWidth(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    virtual void    ButtonClicked(WindowDecorationInterface::Button);

    virtual void setCaption(const QString &);
    virtual void hide();

    int  exec();
    int  exec(bool);
    void initUI();
    void resetCaption();
    void setCentralWidget(QWidget *);
    bool taskbarIsVisible();
    MyToolBar *customBar() const;   /* vendor: const, 12 B (return type unencoded) */
    int  buttonNo(WindowDecorationInterface::Button) const;

    void setQuitOnEsc();                 /* nobody calls it; name ours */
    void setChildNo(QObject* o, int no); /* nobody calls it; name ours */

public slots:                  /* connect/singleShot targets (vendor moc) */
    void repaintTitleBar();

private slots:                 /* vendor moc access 0 */
    void titleBarChildInserted(QWidget *);
    void titleBarChildRemoved(QWidget *);

protected:
    virtual void keyPressEvent(QKeyEvent *);
    virtual void resizeEvent(QResizeEvent *);
    virtual void closeEvent(QCloseEvent *);

private:
    uint        m_flags;          /* +212: bit0 = !taskbar visible,
                                     bit2 = WType_Popup-ish, bit3 =
                                     WType_Desktop-ish, bit6 = quit-app
                                     on Esc-close */
    int         m_btnBase;        /* +216: 0 in initUI; buttonNo index base */
    MyToolBar  *m_customBar;      /* +220 */
    QBoxLayout *m_centralLayout;  /* +224: lazy QHBoxLayout in setCentralWidget */
    uint        m_inLoop : 1;     /* +228 bit0 = inside exec loop; a bitfield
                                     (see nk2window.h) */
    QString     m_caption;        /* +232 */
};

#endif /* NK2DIALOG_H */