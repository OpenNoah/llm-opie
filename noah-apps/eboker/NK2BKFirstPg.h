#ifndef NK2BKFIRSTPG_H
#define NK2BKFIRSTPG_H

#include <qvaluelist.h>
#include <qwidget.h>
#include "NK2BKDefine.h"

class QHBoxLayout;
class QLabel;
class QListView;
class QListViewItem;
class QPushButton;
class QVBoxLayout;

// 首页: the writer and the last pages of the diary.
class NK2BKFirstPg : public QWidget
{
    Q_OBJECT
public:
    NK2BKFirstPg(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NK2BKFirstPg();

signals:
    void DataBaseChaged();
    void toBoKeAboutMe();

public slots:
    void listAllRecord();
    void toShowFAMInfo();

private slots:
    void toNK2BoKeEditMe();
    void toNK2BoKeNewRecord();
    void toNK2BoKeScanRecord(QListViewItem *item);

protected:
    void resizeEvent(QResizeEvent *e);

private:
    void creatChildWidget();
    void NK2BoKeListShow(const QValueList<int> &list);
    void showOneRecordTitle(unsigned long id);

    QLabel *m_aboutTitle;
    QLabel *m_diaryTitle;
    QLabel *m_editBack;
    QPushButton *m_editBtn;
    QLabel *m_picture;
    QLabel *m_nickname;
    QLabel *m_level;
    QVBoxLayout *m_aboutLayout;
    QLabel *m_addBack;
    QPushButton *m_addBtn;
    QListView *m_list;
    QVBoxLayout *m_diaryLayout;
    QLabel *m_reserved;
    QHBoxLayout *m_layout;
    QLabel *m_reserved2;
};

#endif
