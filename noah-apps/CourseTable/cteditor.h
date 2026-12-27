/*
 * cteditor.h: ctEditor, the line for a course name of the user.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef CTEDITOR_H
#define CTEDITOR_H

#include <qstring.h>
#include <nmqdialog.h>
#include "ctpublic.h"

class QLabel;
class QLineEdit;
class NMPushButton;

class ctEditor : public NMQDialog
{
    Q_OBJECT
public:
    ctEditor(const QString &text, QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0);
    ~ctEditor();

    void setText(const QString &text);
    void selectAll();

signals:
    void editOK(const QString &);           /* "" if cancelled */

private slots:
    void procLineEditReturn();
    void procLineEditEsc();

private:
    QLabel *m_pLabel;                       /* +212 */
    QLineEdit *m_pEdit;                     /* +216 */
    NMPushButton *m_pOk;                    /* +220 */
    NMPushButton *m_pCancel;                /* +224 */
    int m_unused;                           /* +228 */
    QString m_text;                         /* +232 */
};

#endif
