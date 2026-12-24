/*
 * ctselcnametbl.h: ctSelCNameTbl, the table of the course names.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef CTSELCNAMETBL_H
#define CTSELCNAMETBL_H

#include <qtable.h>
#include <qpixmap.h>
#include "ctpublic.h"

class ctSelCNameTbl : public QTable
{
    Q_OBJECT
public:
    ctSelCNameTbl(QWidget *parent = 0, const char *name = 0);
    ~ctSelCNameTbl();

    void setSelected(const QString &course);

signals:
    void tblKeyPress(INT32);
    void tableclicked();                    /* not used (vendor) */

public slots:
    void setSelect();

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    void addCellInTable();

    QPixmap m_off;                          /* +328 */
    QPixmap m_on;                           /* +344 */
    int m_row;                              /* +360 the marked cell */
    int m_column;                           /* +364 */
};

#endif
