// DMVMainWindow: the start window (new drawing, open, demo, list of the examples).
#ifndef DMVMAINWINDOW_H
#define DMVMAINWINDOW_H

#include "nmqmainwindow.h"
#include <qstring.h>
#include <qpixmap.h>
#include <vector>
#include "dmspublic.h"

class NK2PushButton;
class QListView;
class QListViewItem;
class DMVShowPublisher;
class DMVShowWidget;
class MainWindow;
#include "noahresize.h"

class DMVMainWindow : public NMQMainWindow
{
    Q_OBJECT
public:
    DMVMainWindow(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~DMVMainWindow();

public slots:
    void clickedNewCreateBtn();
    void clickedOpenBtn();
    void clickedDemoBtn();
    void clickedMyList(QListViewItem *item);
    void closeWidgetPublisher();
    void closeShowWidget();
    void closeDMSWindow();
    void NK2_NEPlayer(const char *fileName);

protected:
    bool eventFilter(QObject *o, QEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif

private:
    void initUI();
    void readRecordInitList();
    void deleteRecordFormFile(int index);
    QPixmap getPixmap(const char *name);

    NK2PushButton *m_newBtn;
    NK2PushButton *m_openBtn;
    NK2PushButton *m_demoBtn;
    QListView *m_list;
    DMVShowPublisher *m_publisher;
    MainWindow *m_dmsWindow;
    DMVShowWidget *m_showWidget;
    std::vector<QString> m_sourcePaths;    // the packages, directories and files of m_list
    std::vector<QString> m_dirPaths;
    std::vector<QString> m_fileNames;
#ifdef NOAH_HOST_RESIZE
    NoahStretch *m_layout;
#endif
};

#endif
