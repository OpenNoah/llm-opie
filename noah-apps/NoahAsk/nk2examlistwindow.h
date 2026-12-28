// NK2_ExamListWindow (经典试卷): the examination papers of a package. Without a registration only the first can be opened.

#ifndef NK2EXAMLISTWINDOW_H
#define NK2EXAMLISTWINDOW_H

#include <iostream>
#include <vector>

#include <qlistview.h>
#include "ekqdialog.h"
#include "readzip.h"

struct tagExam {
    QString name;
    long offset;                    // of the film in the package
    long size;
};

class NK2_ExamListItem : public QListViewItem
{
public:
    NK2_ExamListItem(const char *name, long offset, long size, QListView *parent);

    tagExam m_exam;
};

class NK2_ExamListWindow : public EKQDialog
{
    Q_OBJECT
public:
    NK2_ExamListWindow(const char *path, std::vector<tagFolderItem> *files, QWidget *parent = 0, const char *name = 0);

public slots:
    void procItemClicked(QListViewItem *item);
    void procItemClicked();

private:
    void initUI();
    void loadData();
    void openExam(tagExam *exam);

    QString m_path;
    std::vector<tagFolderItem> *m_files;
    QListView *m_list;
    bool m_registered;
};

#endif
