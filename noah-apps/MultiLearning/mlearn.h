// MLearn: the window of one subject, a bar of categories and the list of the course files.

#ifndef MLEARN_H
#define MLEARN_H

#include <nmqdialog.h>
#include <qmap.h>
#include <qstring.h>
#include <qvaluelist.h>
#include "mlpublic.h"           // so the moc unit has its own copy of the lists, too

class QListViewItem;
class NMFileBrowser;
class Config;
class MyListView;
class EZListItem;
class EZItembtn;

class MLearn : public NMQDialog
{
    Q_OBJECT
public:
    MLearn(int subject, const QString &title, QWidget *parent = 0, const char *name = 0,
           WFlags f = 0, bool hasTaskBar = false);
    ~MLearn();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button button, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button button);

public slots:
    void updateFile();
    void clearFile();
    void deleteFile();
    void addFile();
    void browseFile(QListViewItem *item);
    void endOpenFile();
    void GetFilelist(EZItembtn *button);
    void GetAllFilelist();
    void initDirList();
    void readAll(const QString &dir);
    void readConfig(QString dir);
    void deleteItem(int index);
    void saveAddConfig(QString dir);
    void saveConfig(QString dir);
    void clearDirConfig(QString dir);
    int readAddConfig(QString dir);
    int section(QString text);
    void getAllFiles();
    bool isAll() const;
    void FirstEntryInit();
    void keyPressEvent(QKeyEvent *e);

#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent *e);
#endif

private:
    void initUI();
    bool isHistoryExist() const;
    QString getHistory();
    void saveHistory();
    bool isEmptyList() const;
    void closeConfig();
    void repaintTitle();

    QMap<long, QString> m_files;    // the path of each file
    QMap<long, QString> m_sizes;    // its size as text
    MyListView *m_view;             // columns: picture, name, size, number
    NMFileBrowser *m_browser;
    QString m_file;
    int m_count;
    int m_unused1;                  // RE: +0xec, never used
    EZListItem *m_bar;
    QString m_unused2;              // RE: +0xf4, never used
    QString m_name;
    QString m_sizeText;
    QListViewItem *m_item;
    EZItembtn *m_button;
    int m_unused3[2];               // RE: +0x108, never used
    QString m_path;
    QString m_subject;
    QString m_dir;                  // the category shown
    QString m_unused4;              // RE: +0x11c, never used
    Config *m_config;
    QString m_unused5;              // RE: +0x124, never used
    EZItembtn *m_allButton;
    QValueList<QString> m_addList;  // files added by hand: path, size, path, size
    int m_start;                    // the first file of the category in m_files
    int m_dirCount;
    int m_index;
    int m_unused6;                  // RE: set, never read
};

#endif
