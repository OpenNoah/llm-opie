#ifndef VLMREALTIMEDATA_H
#define VLMREALTIMEDATA_H

#include <qpoint.h>
#include <qwidget.h>
#include "nk2pub.h"

class NK2SkinButton;
class QLabel;
class QLineEdit;

/* VLMRealTimeData: 实时数据, the floating window that shows a selected
 * object's live values while the experiment runs (one window at a time,
 * s_pWindow). */
class VLMRealTimeData : public QWidget
{
    Q_OBJECT

public:
    VLMRealTimeData(QWidget* parent);
    ~VLMRealTimeData();

    static void showWindow(QWidget* parent);
    static void hideWindow();
    static void destroyWindow();
    static void updateWindow();

    static VLMRealTimeData* s_pWindow;   /* 0x6deb30 */

    void setCaption(QString& s);
    void updateData();

protected:
    virtual void resizeEvent(QResizeEvent* e);
    virtual void paintEvent(QPaintEvent* e);
    virtual bool eventFilter(QObject* o, QEvent* e);

private:
    void initTitleWidgets();
    void initBg();
    double calUnion(double x, double y);
    double calAngle(double x, double y);
    void calData();
    void showData();
    void drawDirection(const QRect& r, double angle);

    QLineEdit* m_edit[10];      /* +156 */
    double m_data[10];          /* +200: x, y, vx, vy, |v|, its angle, ax, ay, |a|, its angle */
    int m_speedDirty;           /* +280 */
    int m_accelDirty;           /* +284 */
    NK2SkinButton* m_closeButton;   /* +288 */
    QLabel* m_title;            /* +292 */
    QPoint m_pressPos;          /* +296 */
};

#endif /* VLMREALTIMEDATA_H */
