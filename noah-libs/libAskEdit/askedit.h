// The window of the formula editor (libAskEdit.so).
#ifndef ASKEDIT_H
#define ASKEDIT_H

#include "aeqdialog.h"

#include <qstring.h>

class BBox;
class EditPane;
class InputHandle;
class NK2QTabBar;
class QCopChannel;
class QLabel;
class QPopupMenu;
class QVBoxLayout;

class AskEdit : public AEQDialog
{
    Q_OBJECT
    friend class ExtAskEdit;
public:
    enum { TAB_BARS = 3, TAB_KEYS = 53 };

    AskEdit(QWidget *parent = 0, const char *name = 0);
    ~AskEdit();

    void initUI();
    void initCaptionButtons();
    void tabBarAddTabs(long n);
    void resizeEditPane();
    void readConfigue();
    void writeConfigue();

    // From NMTitleButtonsInterface.
    QImage GetButtonImage(WindowDecorationInterface::Button button, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button button);
    int GetButtonWidth(WindowDecorationInterface::Button button);
    int GetButtonIntervalWidth(WindowDecorationInterface::Button button);
    QString GetButtonTip(WindowDecorationInterface::Button button);

public slots:
    void doOK();

private slots:
    void doClear();
    void doDelete();
    void procPopupMenuClicked(int id);
    void procTabBarClicked();
    void receive(const QCString &msg, const QByteArray &data);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);
    void resizeEvent(QResizeEvent *e);
    void timerEvent(QTimerEvent *e);

private:
    static const char *GraphKey[TAB_BARS][TAB_KEYS];

    QString mathml;             // 200
    QString image;              // 204: the PNG file
    QString path;               // 208: where it is written
    QString tabBarShow;         // 212: ",0,1,"
    BBox *root;                 // 216
    InputHandle *handle;        // 220
    int timer;                  // 224
    int unused;                 // 228
    QPopupMenu *menu;           // 232
    EditPane *editPane;         // 236
    QLabel *plblPane;           // 240: only its place is used
    QVBoxLayout *layout;        // 244
    NK2QTabBar *tabBars[TAB_BARS];      // 248
    int imeShown;               // 260
    QCopChannel *channel;       // 264
};

#endif
