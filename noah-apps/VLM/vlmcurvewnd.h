#ifndef VLMCURVEWND_H
#define VLMCURVEWND_H

/* VLMCurveWnd: the floating 变量曲线 window (vendor unit
 * 0x4f2240..0x4f4590 plus its moc unit). A 160x146 widget with a 26-px
 * title label holding the 保存/关闭 skin buttons and a VLMVarbCurve below
 * it. Dragging the title moves the window; releasing it above the screen
 * top snaps it back to y = 0. 保存 writes the curve's pixmap as a PNG.
 * 180 B; QWidget ends at +156. */

#include <qwidget.h>
#include "nk2pub.h"

class NK2SkinButton;
class QLabel;
class VLMVarbCurve;

class VLMCurveWnd : public QWidget
{
    Q_OBJECT
public:
    VLMCurveWnd(QWidget* parent = 0, const char* name = 0);
    ~VLMCurveWnd();

public slots:
    void procSaveClicked();

protected:
    void resizeEvent(QResizeEvent*);
    bool eventFilter(QObject*, QEvent*);

private:
    friend class VLMMainWindow;   /* m_curve */
    void initUI();
    void initTitleWidgets();

    NK2SkinButton* m_saveButton;   /* +156 */
    NK2SkinButton* m_closeButton;  /* +160 */
    QLabel*        m_title;        /* +164 */
    VLMVarbCurve*  m_curve;        /* +168 */
    QPoint         m_pressPos;     /* +172 the title-bar press point */
};

#endif /* VLMCURVEWND_H */
