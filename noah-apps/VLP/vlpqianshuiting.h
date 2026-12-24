#ifndef VLPQIANSHUITING_H
#define VLPQIANSHUITING_H

/* vlpQianShuiTing: the settings of a VLPPigboat: a slider for the water in its
 * tanks, shown in a cut through the boat. 280 bytes. */

#include "nk2dialog.h"
#include "nk2pub.h"
#include <qpixmap.h>
#include <qimage.h>

class VLPPigboat;
class QLabel;
class QSlider;
class QPushButton;

class vlpQianShuiTing : public NK2Dialog
{
    Q_OBJECT
public:
    vlpQianShuiTing(VLPPigboat* boat, QWidget* parent = 0, const char* name = 0);
    ~vlpQianShuiTing();

public slots:
    void btnClickOk();

private slots:
    void procNewValue(int);

private:
    void drawCircle();
    void drawPic();

    VLPPigboat*  m_pBoat;          /* +236 */
    int          m_iWater;         /* +240 */
    QLabel*      m_pPicture;       /* +244 */
    QPushButton* m_pOk;            /* +248 */
    QPushButton* m_pCancel;        /* +252 */
    QPixmap      m_pixBoat;        /* +256 */
    QSlider*     m_pSlider;        /* +272 */
    QImage       m_imgWater;       /* +276 the full tank */
};

#endif /* VLPQIANSHUITING_H */
