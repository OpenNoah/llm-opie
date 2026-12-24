/* vlcexeset.h: the settings dialog (实验设置): white or shaded pictures of the apparatus. */
#ifndef VLCEXESET_H
#define VLCEXESET_H

#include "nk2dialog.h"
#include "vlcpub.h"
#include <qbuttongroup.h>

class QPushButton;
class QRadioButton;
class QGroupBox;
class vlcTabLabel;

class vlcExeSet : public NK2Dialog
{
    Q_OBJECT
public:
    vlcExeSet(QWidget* parent = 0, const char* name = 0);
    ~vlcExeSet();

    static void testEncrypt();

public slots:
    void btnClickOk();
    void choiceRadio(int no);

private:
    QPushButton*  m_ok;         /* +236 */
    QPushButton*  m_cancel;     /* +240 */
    QGroupBox*    m_box;        /* +244 */
    QRadioButton* m_white;      /* +248 */
    QRadioButton* m_shaded;     /* +252 */
    QButtonGroup  m_group;      /* +256 */
    vlcTabLabel*  m_whitePic;   /* +500 */
    vlcTabLabel*  m_shadedPic;  /* +504 */
};

#endif /* VLCEXESET_H */
