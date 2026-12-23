#ifndef VLODONGHUAPRO_H
#define VLODONGHUAPRO_H

/* VLODongHuaPro: the floating "动画" (animation properties) window
 * around a DHPWidget (vendor TU 0x50ED20..0x5107B0, moc unit
 * 0x55FE30..). A 26-pixel title strip (drag to move, close button)
 * above the DHPWidget; most members forward to the DHPWidget.
 *
 * Object layout (180 B; QWidget ends at +156):
 *   +156 QLabel*        m_title      title strip; event-filtered
 *   +160 NK2SkinButton* m_btnClose
 *   +164 QPoint         m_pressPos   title drag start
 *   +172 DHPWidget*     m_dhp
 *   +176 VLOUtensil*    m_utensil */

#include <qwidget.h>
#include <qstring.h>
#include <qpixmap.h>
#include "nk2pub.h"

class QLabel;
class NK2SkinButton;
class DHPWidget;
class VLOUtensil;

class VLODongHuaPro : public QWidget
{
    Q_OBJECT
public:
    VLOUtensil* getUtensil();
public slots:
    void closeWidget();
public:
    void initUI();
protected:
    void closeEvent(QCloseEvent* e);
public:
    void setTSText(QString& s);
    void setRotateQiJian(QString& s);
    void setAlongQiJian(QString& s);
    void setMovePartQiJian(QString& s);
    void setMoveQiJian(QString& s);
    int getTabIndex();
    void setPoint(QPoint pt);
    QString getTSText();
    int getSpeedRotate();
    double getEndAngle();
    double getStartAngle();
    int getWaytoRotate();
    QString getRotateQiJian();
    int getSpeedMove();
    int getWaytoMove();
    QString getAlongQiJian();
    QString getMovePartQiJian();
    QString getMoveQiJian();
    QString getWenZiText();
    ~VLODongHuaPro();
    bool eventFilter(QObject* o, QEvent* e);
    QPixmap combinePixmap();
    void createWidget();
    VLODongHuaPro(VLOUtensil* u, QWidget* parent = 0, const char* name = 0);

signals:
    void createButton();
    void adjustPro();
    void closeDHWidget();

public:
    QLabel*        m_title;     /* +156 */
    NK2SkinButton* m_btnClose;  /* +160 */
    QPoint         m_pressPos;  /* +164 */
    DHPWidget*     m_dhp;       /* +172 */
    VLOUtensil*    m_utensil;   /* +176 */
};

#endif /* VLODONGHUAPRO_H */
