// desktopsearch (np1501): the main window. np1501/notes/60-system-programs.md
#ifndef DSMAINWINDOW_H
#define DSMAINWINDOW_H

#include <qstring.h>
#include <qstringlist.h>
#include <nmqwidget.h>

class DSInputCombo;
class DSPictureBtn;
class DSCharactorBtn;
class DSTypeSelector;

extern QString SETTINGPATH;             // the directory of the lists that are kept
extern int FULLPERCENT;

class DSMainWindow : public NMQWidget
{
    Q_OBJECT
public:
    DSMainWindow(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = false);
    ~DSMainWindow();
    QImage GetButtonImage(WindowDecorationInterface::Button, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button);

protected slots:
    void openEngine();
    void startSearch();
    void changeWindowType();
    void viewHistoryRecord();
    void manageType();
    void viewType();

protected:
    void closeEvent(QCloseEvent *);
    void keyPressEvent(QKeyEvent *);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *);
#endif

private:
    void initHistoryKeys();
    void saveHistoryKeys();
    bool judgeStringValid(QString &s);

    bool m_small;                       // a small window without the buttons; never set
    int m_indexState;                   // NSLD_THREAD_*: what the window did with the index
    DSInputCombo *m_input;
    DSPictureBtn *m_search;
    DSPictureBtn *m_clear;
    DSCharactorBtn *m_typeManage;
    DSCharactorBtn *m_typeView;
    DSCharactorBtn *m_lately;
    DSTypeSelector *m_types;
};

#endif
