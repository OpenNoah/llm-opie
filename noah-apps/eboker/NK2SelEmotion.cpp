#include <stdlib.h>
#include <qdir.h>
#include <qheader.h>
#include <qpixmap.h>
#include "NK2SelEmotion.h"

#define FACE_PIC        QString(getenv("OPIEDIR")) + "/pics/np1000/bokepic/face/"

NK2SelEmotion::NK2SelEmotion(QWidget *parent, const char *name)
    : QTable(parent, name)
{
    horizontalHeader()->hide();
    verticalHeader()->hide();
    setTopMargin(0);
    setLeftMargin(0);
    setFocusPolicy(StrongFocus);
    setFrameShape(NoFrame);
    setVScrollBarMode(AlwaysOff);
    setHScrollBarMode(AlwaysOff);
    addCellInTable();
    verticalScrollBar()->setLineStep(168);
    for (int i = 0; i < m_rows; i++)
        setRowHeight(i, 28);
    for (int i = 0; i < 5; i++)
        setColumnWidth(i, 63);
    connect(this, SIGNAL(clicked(int, int, int, const QPoint &)),
            this, SLOT(procMousePressed(int, int, int, const QPoint &)));
}

void NK2SelEmotion::addCellInTable()
{
    QDir dir(FACE_PIC);
    QString filter("*.*");
    const QFileInfoList *list = dir.entryInfoList(filter, QDir::Files, QDir::Time);
    int n = list->count();
    if (n == 0) {
        qDebug("no file!");
        return;
    }
    m_rows = n / 5;
    if (n % 5 != 0)
        m_rows++;
    setNumCols(5);
    setNumRows(m_rows);
    QFileInfoListIterator it(*list);
    QPixmap pixmap;
    for (int i = 0; i < m_rows; i++) {
        for (int j = 0; j < 5 && n > 0; j++) {
            QFileInfo *info = it.current();
            m_file = FACE_PIC + info->fileName();
            m_name = info->baseName();
            pixmap.load(m_file);
            setItem(i, j, new QTableItem(this, QTableItem::Never, QString(m_name), pixmap));
            ++it;
            n--;
        }
    }
}

void NK2SelEmotion::procMousePressed(int row, int col, int, const QPoint &)
{
    int n = indexOf(row, col);
    QDir dir(FACE_PIC);
    QString filter("*.*");
    const QFileInfoList *list = dir.entryInfoList(filter, QDir::Files, QDir::Time);
    QFileInfoListIterator it(*list);
    for (int i = 0; i < n; i++)
        ++it;
    QFileInfo *info = it.current();
#ifndef __mips__
    if (!info)                          // vendor bug: an empty cell behind the last picture
        return;
#endif
    m_file = FACE_PIC + info->fileName();
    emit selected(m_file);
}

NK2SelEmotion::~NK2SelEmotion()
{
}
