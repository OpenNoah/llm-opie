// libdesktopsearch.so (np1501): the files of a type, and the files without one. np1501/notes/60-system-programs.md
#ifndef DSFILEMANAGER_H
#define DSFILEMANAGER_H

#include <qcheckbox.h>
#include <qframe.h>
#include <qheader.h>
#include <qlabel.h>
#include <qlistview.h>
#include <qstringlist.h>
#include <nmqdialog.h>
#include "nk2skinbutton.h"

class DSChangeType;

#define DS_FILE_ROWS 6              // files on a page

class DSFileManager : public NMQDialog
{
    Q_OBJECT
public:
    DSFileManager(const QString &type, QWidget *parent = 0, const char *name = 0);
    ~DSFileManager();
    void createWidget();
    void init();
    void readTypeListFile();
    void readNoTypeFile();
    void clickSomeType();
    void changeType();
    void remove();
    void showListType();
    void showCheckBoxVisible();
    void resetStatusButton();
    void sortColumnFirst();
    void sortColumnSecond();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int state) const;
    virtual int GetButtonWidth(WindowDecorationInterface::Button);
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button);

public slots:
    void showListFileWidget();
    void showListNoTypeWidget();
    void pageUp();
    void pageDown();
    void sortFileName(int column);
    void checkStatus();
    void saveCheckBoxStatus();
    void openSomeType(QListViewItem *item);
    void setExitChangeFlag();
    void ChangeFlagOK();
    void showListFile();
    void showListNoFile();
    void ListFileWidget();
    void ListNoTypeWidget();
    void ListFile();
    void ListSomeFile();

protected:
    bool eventFilter(QObject *, QEvent *);
    void closeEvent(QCloseEvent *);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *);
#endif

private:
    QFrame *m_tabs;
    QFrame *m_status;
    QCheckBox *m_all;
    QHeader *m_header;
    QCheckBox *m_check[2 * DS_FILE_ROWS];   // beside m_typeList, then beside m_noTypeList
    QListView *m_typeList;
    QListView *m_noTypeList;
    QWidget *m_typeWidget;
    QWidget *m_noTypeWidget;
    QLabel *m_label;
    NK2SkinButton *m_typeTab;
    NK2SkinButton *m_noTypeTab;
    NK2SkinButton *m_up;
    NK2SkinButton *m_down;
    QString m_type;             // empty: the files without a type
    int m_pages;
    int m_total;
    int m_page;
    bool m_ascending;           // the last order
    char *m_marked;             // TRUE or FALSE for each file of the list
    DSChangeType *m_changeType;
    QStringList m_files;        // the marked files
    bool m_typeShown;           // m_typeWidget is in front
    QString m_name;             // of the type in the title
    QString m_firstName;        // from the constructor
    bool m_changed;             // marked files have moved to another type
    bool m_fromNoType;          // the type was opened in m_noTypeList
};

#endif
