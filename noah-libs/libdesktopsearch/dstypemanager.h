// libdesktopsearch.so (np1501): the list of the file types. np1501/notes/60-system-programs.md
#ifndef DSTYPEMANAGER_H
#define DSTYPEMANAGER_H

#include <qstringlist.h>
#include <nmqdialog.h>
#include "dslistview.h"

class DSFileManager;
class DSNewType;

extern QString DATAPATH;            // QPEApplication::qpeDir()
#define DS_PICS  DATAPATH + "pics/np1000/desktopsearch/"

class DSTypeManager : public NMQDialog
{
    Q_OBJECT
public:
    DSTypeManager(QWidget *parent = 0, const char *name = 0);
    ~DSTypeManager();
    void init();
    void createWidget();
    void readFileType();
    void showTypeList(const QStringList &list);
    static int fileNum(QString &type);
    void newType();
    void renameType();
    void deleteType();
    void open();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);

public slots:
    void OpenSomeType();

protected:
    void closeEvent(QCloseEvent *);
    void keyPressEvent(QKeyEvent *);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *);
#endif

private:
    DSListView *m_list;
    DSFileManager *m_fileManager;
    DSNewType *m_newType;
    DSNewType *m_renameType;
};

#endif
