#ifndef MSTABLE_H
#define MSTABLE_H

#include <qwidget.h>
#include <qpoint.h>
#include <qstring.h>
#include "cellpos.h"

class QMouseEvent;
class QPaintEvent;
class QPainter;

class MSTable : public QWidget
{
    Q_OBJECT
public:
    MSTable(QWidget *parent = 0, const char *name = 0);
    ~MSTable();
    CellPos enterCell(QPoint);
    virtual void mouseMoveEvent(QMouseEvent *);
    virtual void repaintCell(QPainter *, CellPos &);
    virtual void updateCell(CellPos, bool);
    void setText(int, int, QString);
    void setText(CellPos &, QString);
    QString getText(int, int);
    QString getText(CellPos);
    void setMargin(int);
    void setCellSize(int, int);
    void setSize(int, int);
    virtual void paintEvent(QPaintEvent *);
    virtual void mouseReleaseEvent(QMouseEvent *);
    virtual void mousePressEvent(QMouseEvent *);

signals:
    void cellClicked(CellPos);

public:
    int m_iRows;
    int m_iCols;
    int m_iCellWidth;
    int m_iCellHeight;
    int m_iMargin;
    QString *m_pText;
    int m_iAlign;
    CellPos m_curr;
    bool m_bAutoSize;
};

#endif
