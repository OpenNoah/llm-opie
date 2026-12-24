/* vlcbuttonset.h: the properties dialog of a button object (按钮对象设置), mybutton[adjust_no]. */
#ifndef VLCBUTTONSET_H
#define VLCBUTTONSET_H

#include "nk2dialog.h"
#include "vlcpub.h"

class QComboBox;
class QLineEdit;
class QPushButton;
class vlColorLabel;

class vlcButtonSet : public NK2Dialog
{
    Q_OBJECT
public:
    vlcButtonSet(QWidget* parent = 0, const char* name = 0);
    ~vlcButtonSet();

public slots:
    void clieckOk();
    void clieckProgramEdit();

private:
    QLineEdit*    m_text;           /* +236 */
    QComboBox*    m_style;          /* +240 */
    vlColorLabel* m_color;          /* +244 */
    vlColorLabel* m_pressedColor;   /* +248 */
    vlColorLabel* m_textColor;      /* +252 */
    QPushButton*  m_program;        /* +256 */
    QPushButton*  m_ok;             /* +260 */
    QPushButton*  m_cancel;         /* +264 */
};

#endif /* VLCBUTTONSET_H */
