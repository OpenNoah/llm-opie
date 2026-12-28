// CTrunkWindow: a question with buttons for the next and the prior one and for the favourites (libqview.so).
#include "ctrunkwindow.h"

#include <stdio.h>
#include <unistd.h>

#include <qaccel.h>
#include <qapplication.h>
#include <sqlite3.h>

#include "../libprecise/precise.h"
#include "clistviewitem.h"
#include "cmsgwindow.h"
#include "crubriclistwindow.h"
#include "qview.h"
#include "qvreadzip.h"
#include "qvwaitdialog.h"
#include "vmqdate.h"

#define TITLE_NEXT      ((WindowDecorationInterface::Button)5)
#define TITLE_PRIOR     ((WindowDecorationInterface::Button)6)
#define TITLE_FAVORITE  ((WindowDecorationInterface::Button)7)

void CTrunkWindow::slot_favorite()
{
    if (index) {
        QVWaitDialog *wait = new QVWaitDialog("", this, "WaitDlg");
        wait->start();
        qApp->processEvents();
        save2db(rubric, "favorite", true);
        wait->stop();
        delete wait;
    }
}

void CTrunkWindow::save2db(CRubric *rubric, QString table, bool messages)
{
    QString zip = rubric->file;
    QString id = rubric->id;
    QString text = rubric->text;
    save2db(zip, id, text, table, messages);
}

void CTrunkWindow::initUI()
{
}

void CTrunkWindow::save2db(QString &zip, QString &id, QString &text, QString table, bool messages)
{
    unsigned long space = GetDiskFreeSize("/mnt/UsrDisk/");
    if (space < 1024 * 1024 || space == (unsigned long)-1) {
        if (messages) {
            CMsgWindow w(tr("磁盘剩余空间不足"), 2000);
            w.show();
            w.exec();
        }
        return;
    }
    CRubricListWindow::createDataBase();
    CReadZip pack(zip.latin1());
    if (pack.isValid()) {
        int offset = pack.m_info[0];
        int size = pack.m_info[1];
        FILE *f = fopen(zip.latin1(), "rb");
        if (f) {
            char buf[2048 + 1];
            fseek(f, offset, SEEK_SET);
            int n = fread(buf, 1, size > 2048 ? 2048 : size, f);
            buf[n] = 0;
            fclose(f);
            TPackageInfoCfg cfg;
            parseInfoCfg(&cfg, buf, n);
            sqlite3 *db;
            if (sqlite3_open((QV_DATAPATH + "favorite.dat").local8Bit(), &db) == 0) {
                char **result;
                int rows, cols;
                char *error;
                QString sql = QString("select * from %1 where pkgid = \"%2\" and qid = %3;").arg(table).arg(cfg.id).arg(id);
                if (sqlite3_get_table(db, sql.latin1(), &result, &rows, &cols, &error) != 0) {
                    if (messages) {
                        CMsgWindow w(tr("保存信息失败"), 2000);
                        w.show();
                        w.exec();
                    }
                    sqlite3_free(error);
                } else {
                    if (rows == 0) {
                        sqlite3_free_table(result);
                        QString date = VMQDate(QDate::currentDate()).toString("yyyy-mm-dd");
                        QString plain = CListViewItem::convertToPlainText(text, 30);
                        char *insert = sqlite3_mprintf("insert into %s(pkgid,qid,savedate,subname,grade,content) values('%s', %s ,'%s', '%s', '%s', '%s');",
                            table.latin1(), cfg.id.latin1(), id.latin1(), date.latin1(), cfg.subject.latin1(), cfg.grade.latin1(),
                            (const char *)plain.local8Bit());
                        int r = sqlite3_get_table(db, insert, &result, &rows, &cols, &error);
                        sqlite3_free(insert);
                        if (r != 0) {
                            if (messages) {
                                CMsgWindow w(tr("磁盘空间不足"), 2000);
                                w.show();
                                w.exec();
                            }
                            sqlite3_free(error);
                        } else {
#ifndef NOAH_NO_SYNC
                            sync();
#endif
                            if (messages) {
                                CMsgWindow w(tr("收藏试题成功"), 2000);
                                w.show();
                                w.exec();
                            }
                        }
                    } else {
                        if (messages) {
                            CMsgWindow w(tr("已收藏该试题"), 2000);
                            w.show();
                            w.exec();
                        }
                        sqlite3_free(error);
                    }
                    sqlite3_free_table(result);
                }
                sqlite3_close(db);
            } else if (messages) {
                CMsgWindow w(tr("无法打开数据库"), 2000);
                w.show();
                w.exec();
            }
        } else if (messages) {
            CMsgWindow w(tr("无法读取试题包信息"), 2000);
            w.show();
            w.exec();
        }
    } else if (messages) {
        CMsgWindow w(tr("非有效试题包"), 2000);
        w.show();
        w.exec();
    }
}

QImage CTrunkWindow::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    switch (b) {
    case TITLE_NEXT:
        if (hasNext) {
            if ((state & 1) && (state & 2))
                return QImage(nk2_qembed_findData("NEXT_CLK.png"));
            else
                return QImage(nk2_qembed_findData("NEXT_NOR.png"));
        } else
            return QImage(nk2_qembed_findData("NEXT_GRY.png"));
    case TITLE_PRIOR:
        if (hasPrior) {
            if ((state & 1) && (state & 2))
                return QImage(nk2_qembed_findData("PRIOR_CLK.png"));
            else
                return QImage(nk2_qembed_findData("PRIOR_NOR.png"));
        } else
            return QImage(nk2_qembed_findData("PRIOR_GRY.png"));
    case TITLE_FAVORITE:
        if ((state & 1) && (state & 2))
            return QImage(nk2_qembed_findData("FAVORITE_CLK.png"));
        else
            return QImage(nk2_qembed_findData("FAVORITE_NOR.png"));
    default:
        return CRubricWindow::GetButtonImage(b, state);
    }
}

CTrunkWindow::CTrunkWindow(int number, QWidget *parent, const char *name)
    : CRubricWindow(number, parent, name)
{
    index = NULL;
    QAccel *prior = new QAccel(this);
    prior->connectItem(prior->insertItem(Key_Prior), this, SLOT(slot_piror()));
    QAccel *next = new QAccel(this);
    next->connectItem(next->insertItem(Key_Next), this, SLOT(slot_next()));
    hasNext = true;
    hasPrior = true;
}

CTrunkWindow::~CTrunkWindow()
{
}

void CTrunkWindow::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_NEXT:
        if (hasNext)
            slot_next();
        break;
    case TITLE_PRIOR:
        if (hasPrior)
            slot_piror();
        break;
    case TITLE_FAVORITE:
        slot_favorite();
        break;
    default:
        CRubricWindow::ButtonClicked(b);
        break;
    }
}

QString CTrunkWindow::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_NEXT:
        return tr("下一题");
    case TITLE_PRIOR:
        return tr("上一题");
    case TITLE_FAVORITE:
        return tr("收藏试题");
    default:
        return CRubricWindow::GetButtonTip(b);
    }
}
