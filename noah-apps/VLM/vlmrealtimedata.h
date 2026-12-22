#ifndef VLMREALTIMEDATA_H
#define VLMREALTIMEDATA_H

#include <qwidget.h>

/* VLMRealTimeData: the floating window that shows a selected object's
 * live values while the experiment runs (vendor unit @0x60eb10..0x615000,
 * vlmrealtimedata.cpp; one window at a time, s_pWindow). Skeleton: only
 * the static window management is written so far; the class (Q_OBJECT,
 * its own moc unit) and its layout come with the rest of the unit. */
class VLMRealTimeData : public QWidget
{
public:
    static void showWindow(QWidget*);   /* pending @0x614a20 */
    static void hideWindow();
    static void destroyWindow();
    static void updateWindow();
    void updateData();                   /* pending */

    static VLMRealTimeData* s_pWindow;   /* 0x6deb30 */
};

#endif /* VLMREALTIMEDATA_H */
