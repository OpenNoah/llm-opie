#ifndef VLMPOSITIONSETWND_H
#define VLMPOSITIONSETWND_H

#include "nk2dialog.h"

class QPushButton;
class QButtonGroup;

/* VLMPositionSetWnd: 位置校正, asked when a ball is put down near a track:
 * leave it (0), put it on the track's surface (1) or on its middle (2).
 * Vendor unit @0x608d20..0x609de0, moc output @0x632780. 252 B. */
class VLMPositionSetWnd : public NK2Dialog
{
    Q_OBJECT
public:
    VLMPositionSetWnd(QWidget* parent, const char* name);
    ~VLMPositionSetWnd();
    int getPosID();
    static int set(QWidget* parent);

public slots:
    void procOkClicked();
    void procCancelClicked();

private:
    void initUI();

    QPushButton*  m_okButton;       /* +236 */
    QPushButton*  m_cancelButton;   /* +240 */
    QButtonGroup* m_group;          /* +244 */
    int           m_posID;          /* +248 */
};

#endif /* VLMPOSITIONSETWND_H */
