#ifndef VLPTIEJIATAI_H
#define VLPTIEJIATAI_H

/* vlpTieJiaTai: 铁架台设置, whether a VLPHobDais has its ring and its stand. Nobody makes one, and
 * 确定 does nothing but close it: the vendor left it unfinished. */

#include "nk2dialog.h"
#include "nk2pub.h"

class QCheckBox;
class QGroupBox;
class QPushButton;

class vlpTieJiaTai : public NK2Dialog
{
    Q_OBJECT
public:
    vlpTieJiaTai(QWidget* parent = 0, const char* name = 0);
    ~vlpTieJiaTai();

public slots:
    void btnClickOk();

private:
    QCheckBox*   m_pRing;       /* +236 */
    QCheckBox*   m_pStand;      /* +240 */
    QGroupBox*   m_pGroup;      /* +244 */
    QPushButton* m_pOk;         /* +248 */
    QPushButton* m_pCancel;     /* +252 */
};

#endif /* VLPTIEJIATAI_H */
