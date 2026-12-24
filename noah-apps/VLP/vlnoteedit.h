#ifndef VLNOTEEDIT_H
#define VLNOTEEDIT_H

#include "nk2dialog.h"
#include <qstringlist.h>
#include <qcolor.h>

class QGroupBox;
class QMultiLineEdit;
class QPushButton;
class vlColorLabel;

class VLNoteEdit : public NK2Dialog
{
    Q_OBJECT
public:
    VLNoteEdit(const QStringList& lines, const QColor& color,
               QWidget* parent = 0, const char* name = 0);
    VLNoteEdit(QWidget* parent = 0, const char* name = 0);
    ~VLNoteEdit();

public slots:
    void saveData();

private:
    void initUI();

    QPushButton*    m_ok;          /* +236 */
    QPushButton*    m_cancel;      /* +240 */
    QMultiLineEdit* m_edit;        /* +244 */
    vlColorLabel*   m_colorLabel;  /* +248 */
    QGroupBox*      m_group;       /* +252 */
    QStringList     m_lines;       /* +256 */
    QColor          m_color;       /* +260 */
};

#endif /* VLNOTEEDIT_H */
