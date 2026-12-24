#ifndef VLPNOTEEDIT_H
#define VLPNOTEEDIT_H

/* vlpNoteEdit: 注释编辑, the text of a VLPNote; a copy of VLNoteEdit. 268 bytes. */

#include "nk2dialog.h"
#include "nk2pub.h"
#include <qstringlist.h>
#include <qcolor.h>

class QGroupBox;
class QMultiLineEdit;
class QPushButton;
class vlColorLabel;

class vlpNoteEdit : public NK2Dialog
{
    Q_OBJECT
public:
    vlpNoteEdit(const QStringList& lines, const QColor& color, QWidget* parent = 0, const char* name = 0);
    vlpNoteEdit(QWidget* parent = 0, const char* name = 0);
    ~vlpNoteEdit();

    /* Inline getters (names ours). */
    QStringList getLines() const { return m_lines; }
    QColor      getColor() const { return m_color; }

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

#endif /* VLPNOTEEDIT_H */
