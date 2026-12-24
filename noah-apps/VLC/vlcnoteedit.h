#ifndef VLCNOTEEDIT_H
#define VLCNOTEEDIT_H

/* vlcNoteEdit: the editor of a note (注释编辑), zhu_shi_s[adjust_no]: its lines and the colour. Twelve small
 * buttons insert the characters o ↑ ↓ = → △ ± ℃ α β γ and {} for a variable. */

#include "nk2dialog.h"
#include "vlcpub.h"

#include <qbuttongroup.h>

class NK2SkinButton;
class QGroupBox;
class QMultiLineEdit;
class QPushButton;
class vlColorLabel;

class vlcNoteEdit : public NK2Dialog
{
    Q_OBJECT
public:
    vlcNoteEdit(QWidget* parent = 0, const char* name = 0);
    ~vlcNoteEdit();

    void createData();    /* fill the editor from the note */

public slots:
    void saveData();
    void clickBut(int no);

private:
    QPushButton*    m_ok;           /* +236 */
    QPushButton*    m_cancel;       /* +240 */
    QButtonGroup    m_group;        /* +244 */
    NK2SkinButton*  m_buttons[12];  /* +488 */
    QMultiLineEdit* m_edit;         /* +536 */
    vlColorLabel*   m_color;        /* +540 */
    QGroupBox*      m_box;          /* +544 */
};

#endif /* VLCNOTEEDIT_H */
