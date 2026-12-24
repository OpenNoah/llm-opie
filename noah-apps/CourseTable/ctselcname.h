/*
 * ctselcname.h: ctSelCName, the choice of a course name.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef CTSELCNAME_H
#define CTSELCNAME_H

#include <nmqdialog.h>
#include "ctpublic.h"

class QPushButton;
class QHBoxLayout;
class QVBoxLayout;
class ctSelCNameTbl;

class ctSelCName : public NMQDialog
{
    Q_OBJECT
public:
    ctSelCName(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0);
    ~ctSelCName();

    void setSelected(const QString &course);

signals:
    void ctSelCNameRet(const QString &);    /* "" if cancelled */

private slots:
    void procClickOK();
    void procClickEsc();
    void procTblKeyPress(INT32 key);

private:
    ctSelCNameTbl *m_pTable;                /* +212 */
    int m_unused;                           /* +216 */
    QPushButton *m_pOk;                     /* +220 */
    QPushButton *m_pCancel;                 /* +224 */
    QHBoxLayout *m_pButtonLayout;           /* +228 */
    QVBoxLayout *m_pLayout;                 /* +232 */
};

#endif
