#ifndef VLMTABLABELITEM_H
#define VLMTABLABELITEM_H

#include <qlabel.h>

class QMouseEvent;
class QWidget;

/* vlmTabLabelItem: one entry of a dialog's left-hand page list, a QLabel that emits its number when tapped
 * Vendor unit from 0x493350; 232 bytes. */
class vlmTabLabelItem : public QLabel
{
    Q_OBJECT
public:
    void mouseReleaseEvent(QMouseEvent* a1);
    ~vlmTabLabelItem();
    vlmTabLabelItem(QString text, int w, int h, int place, int size, QWidget* parent, char* name = 0);

signals:
    void labelPlace(int);

private:
    int              m_i228; /* +228 */
};

#endif /* VLMTABLABELITEM_H */
