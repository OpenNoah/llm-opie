// Selects the picture of the user
#ifndef RTXHEADSELECTOR_H
#define RTXHEADSELECTOR_H

#include <qpushbutton.h>

#include "nk2dialog.h"

class RTXFaceLabel;
class RTXIconView;

class RTXHeadSelector : public NK2Dialog
{
    Q_OBJECT
public:
    RTXHeadSelector(QWidget *parent = 0, const char *name = 0);
    ~RTXHeadSelector();

    void setCurrentItem(int head);
    int currentItem();

    static int select(int head, QWidget *parent = 0);   // -1: cancelled

private slots:
    void procSelected(int head);

private:
    void initUI();
    void loadHead();

    int m_current;
    RTXIconView *m_view;
    RTXFaceLabel *m_face;
    QPushButton *m_ok;
    QPushButton *m_cancel;
};

#endif
