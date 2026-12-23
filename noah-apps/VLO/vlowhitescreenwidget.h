#ifndef VLOWHITESCREENWIDGET_H
#define VLOWHITESCREENWIDGET_H

/* VLOWhiteScreenWidget: the floating "白屏" (white screen) window that
 * shows the image projected on a white screen utensil (vendor TU
 * 0x50D180..0x50ED20, moc unit 0x55F8B0..). A 26-pixel title strip
 * (drag to move, close button) above a QLabel holding the scaled image.
 *
 * Object layout (212 B; QWidget ends at +156):
 *   +156 QLabel*        m_title          title strip; event-filtered
 *   +160 long           m_iHeight        image area height (ctor arg)
 *   +164 NK2SkinButton* m_btnClose
 *   +168 QPoint         m_pressPos       title drag start
 *   +176 int            m_iWidth         2/3 of m_iHeight, at least 1
 *   +180 int            m_iUnused        zeroed in initUI, never read
 *   +184 QLabel*        m_imageLabel
 *   +192 double         m_dDotHeightRate image scale factor
 *   +200 QString        m_strImagePath
 *   +204 int            m_iImagePosY
 *   +208 QWidget*       m_imageArea      parent of m_imageLabel */

#include <qwidget.h>
#include <qstring.h>
#include <qpixmap.h>
#include "nk2pub.h"

class QLabel;
class NK2SkinButton;

class VLOWhiteScreenWidget : public QWidget
{
    Q_OBJECT
public:
    void setDotHeightRate(double r);
    void initUI();
protected:
    void paintEvent(QPaintEvent* e);
    void showEvent(QShowEvent* e);
public:
    void setImagePath(QString& path);
    void setImagePosY(int y);
    bool eventFilter(QObject* o, QEvent* e);
    ~VLOWhiteScreenWidget();
    QPixmap combinePixmap();
    void createWidget();
    VLOWhiteScreenWidget(long height, QWidget* parent = 0, const char* name = 0);

    QLabel*        m_title;          /* +156 */
    long           m_iHeight;        /* +160 */
    NK2SkinButton* m_btnClose;       /* +164 */
    QPoint         m_pressPos;       /* +168 */
    int            m_iWidth;         /* +176 */
    int            m_iUnused;        /* +180 */
    QLabel*        m_imageLabel;     /* +184 */
    double         m_dDotHeightRate; /* +192 */
    QString        m_strImagePath;   /* +200 */
    int            m_iImagePosY;     /* +204 */
    QWidget*       m_imageArea;      /* +208 */
};

#endif /* VLOWHITESCREENWIDGET_H */
