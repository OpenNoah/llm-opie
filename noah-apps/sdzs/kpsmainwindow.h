// KPSMainWindow: the search page of one package: keyword with history, the menu of the
// package, the wrong answers and the favourites (both in libqview.so).

#ifndef KPSMAINWINDOW_H
#define KPSMAINWINDOW_H

#include <nmqdialog.h>
#include <qstringlist.h>
#include "kpspublic.h"

class NK2LineEdit;
class NK2SkinButton;
class QListBox;

class KPSMainWindow : public NMQDialog
{
    Q_OBJECT
public:
    KPSMainWindow(const QString &path, const QString &title, QWidget *parent = 0, const char *name = 0);
    ~KPSMainWindow();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button button, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button button);
    virtual int GetButtonWidth(WindowDecorationInterface::Button button);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button button);

private slots:
    void slotInputBoxFocusIn();
    void procBtnSearchClicked();
    void procListClicked();
    void showLemmaList();
    void hideLemmaList();
    void procViewByMenu();
    void lineEditKeyPressed(QKeyEvent *e);
    void procBtnDownClicked();
    void procHelp();
    void procFavoriteClicked();
    void procErrViewClicked();

protected:
    virtual void mousePressEvent(QMouseEvent *e);
    virtual void keyPressEvent(QKeyEvent *e);
    virtual void resizeEvent(QResizeEvent *e);

private:
    void initUI();
    void readConfig();
    void saveConfig();
    bool checkInput();
#ifdef NOAH_HOST_RESIZE
    void placeAll();
#endif

    QWidget *m_unused1;             // RE: never used
    NK2LineEdit *m_input;
    NK2SkinButton *m_btnDown;       // opens the history
    QListBox *m_list;               // the history
    QStringList m_history;          // the last keywords (at most 10), the newest first
    QString m_path;                 // the package
    NK2SkinButton *m_btnSearch;
    NK2SkinButton *m_btnMenu;
    QWidget *m_unused2;             // RE: set to 0, never used
};

#endif
