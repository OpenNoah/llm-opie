#ifndef NK2DIALOG_H
#define NK2DIALOG_H

// NK2Dialog: the NK2 framework's dialog (an NMQDialog with custom title-bar buttons,
// taken from a hidden MyToolBar of NK2SkinButtons, like NK2Window). The search apps'
// revision; here so that the moc files of this folder do not get nkpublic's, which has GetButtonWidth().

#include "nmqdialog.h"
#include "nk2common.h"
#include "mytoolbar.h"

class QBoxLayout;

class NK2Dialog : public NMQDialog
{
    Q_OBJECT
public:
    // flags: bit 0 no task bar, bit 2 minimise button (WStyle_Minimize), bit 6 quit the
    // application on Escape/Enter.
    NK2Dialog(QWidget *parent = 0, const char *name = 0, uint flags = 0,
              bool modal = FALSE, uint f = 0);
    ~NK2Dialog();

    // Unreferenced in the vendor binary (not in its dynamic symbol table).
    void setCloseForAppQuit();
    MyToolBar *customBar() const;
    void setChildNo(QWidget *w, long no);

    void setCentralWidget(QWidget *w);
    int buttonNo(WindowDecorationInterface::Button b) const;
    int exec();
    int exec(bool maximized);
    void initUI();
    void resetCaption();

    virtual void setCaption(const QString &c);
    virtual void hide();

    virtual QImage  GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual int     GetButtonIntervalWidth(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    virtual void    ButtonClicked(WindowDecorationInterface::Button);

public slots:
    void repaintTitleBar();

private slots:
    void titleBarChildInserted(QWidget *);
    void titleBarChildRemoved(QWidget *);

protected:
    virtual void keyPressEvent(QKeyEvent *);
    virtual void resizeEvent(QResizeEvent *);
    virtual void closeEvent(QCloseEvent *);

    uint        m_flags;
    int         m_btnBase;
    MyToolBar  *m_customBar;
    QBoxLayout *m_centralLayout;
    uint        m_inLoop : 1;
    QString     m_caption;
};

#endif // NK2DIALOG_H
