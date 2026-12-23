#ifndef VLODOTLAMPHOUSEWIDGET_H
#define VLODOTLAMPHOUSEWIDGET_H

/* VLODotLampHouseWidget: the floating "蜡烛" (candle) window showing the
 * point light source image (vendor TU 0x51DE20..0x51F940, moc unit
 * 0x55FE..). A cut-down VLOWhiteScreenWidget with a fixed 52x100 image
 * (PICS_PATH "1.png") and the same field offsets; the unused ones stay
 * as placeholders.
 *
 * Object layout (200 B; QWidget ends at +156):
 *   +156 QLabel*        m_title          title strip; event-filtered
 *   +160 int            m_iUnused0       never touched
 *   +164 NK2SkinButton* m_btnClose
 *   +168 QPoint         m_pressPos       title drag start
 *   +176 int            m_iUnused1, +180 m_iUnused2   never touched
 *   +184 QLabel*        m_imageLabel
 *   +192 double         m_dDotHeightRate image scale factor */

#include <qwidget.h>
#include <qpixmap.h>
#include "nk2pub.h"

class QLabel;
class NK2SkinButton;

class VLODotLampHouseWidget : public QWidget
{
    Q_OBJECT
public:
    void setDotHeightRate(double r);
    void initUI();
protected:
    void showEvent(QShowEvent* e);
public:
    ~VLODotLampHouseWidget();
    bool eventFilter(QObject* o, QEvent* e);
protected:
    void paintEvent(QPaintEvent* e);
public:
    QPixmap combinePixmap();
    void createWidget();
    VLODotLampHouseWidget(QWidget* parent = 0, const char* name = 0);

    QLabel*        m_title;          /* +156 */
    int            m_iUnused0;       /* +160 */
    NK2SkinButton* m_btnClose;       /* +164 */
    QPoint         m_pressPos;       /* +168 */
    int            m_iUnused1;       /* +176 */
    int            m_iUnused2;       /* +180 */
    QLabel*        m_imageLabel;     /* +184 */
    double         m_dDotHeightRate; /* +192 */
};

#endif /* VLODOTLAMPHOUSEWIDGET_H */
