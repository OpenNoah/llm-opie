#ifndef VLMSETITEMHELP_H
#define VLMSETITEMHELP_H

#include <qwidget.h>
#include "vlmthingtype.h"
#include "nk2pub.h"

class QLabel;
class QWidget;

/* vlmSetItemHelp: the 帮助信息 page of vlmSportObjectSet
 * Vendor unit from 0x4e36f8; 176 bytes. */
class vlmSetItemHelp : public QWidget
{
    Q_OBJECT
public:
    ~vlmSetItemHelp();
    void createHelpPub();
    void createHelpChiChang();
    void createHelpDianChang();
    void createHelpYinLi();
    void createHelpDianHe();
    vlmSetItemHelp(int w, int h, THINGTYPE type, QWidget* parent = 0, const char* name = 0);

private:
    int              m_i156; /* +156 */
    int              m_i160; /* +160 */
    QLabel*          m_label164; /* +164 */
    QLabel*          m_label168; /* +168 */
    int              m_i172; /* +172 */
};

#endif /* VLMSETITEMHELP_H */
