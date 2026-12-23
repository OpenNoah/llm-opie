#ifndef VLCEXESET_H
#define VLCEXESET_H

#include "nk2dialog.h"
#include <qbuttongroup.h>

class QPushButton;
class QRadioButton;
class QGroupBox;
class NK2SkinButton;
class vlcTable;
class vlcTabLabel;

/* vlcExeSet */
class vlcExeSet : public NK2Dialog
{
    Q_OBJECT
public:
    void choiceRadio(int a1);
    void btnClickOk();
    ~vlcExeSet();
    vlcExeSet(QWidget* parent = 0, const char* name = 0);

private:
    QPushButton*     m236;          /* +236 */
    QPushButton*     m240;          /* +240 */
    QGroupBox*       m244;          /* +244 */
    QRadioButton*    m248;          /* +248 */
    QRadioButton*    m252;          /* +252 */
    QButtonGroup     m256;          /* +256 */
    vlcTabLabel*     m500;          /* +500 */
    vlcTabLabel*     m504;          /* +504 */
};

#endif /* VLCEXESET_H */
