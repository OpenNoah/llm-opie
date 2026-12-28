// desktopsearch (np1501): chooses one of the file types, five at a time. np1501/notes/60-system-programs.md
#ifndef DSTYPESELECTOR_H
#define DSTYPESELECTOR_H

#include <qlabel.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qradiobutton.h>
#include <qstrlist.h>
#include "dspicturebtn.h"

#define DS_TYPE_ITEMS 5

class DSTypeSelector : public QLabel
{
    Q_OBJECT
public:
    DSTypeSelector(QWidget *parent = 0, const char *name = 0);
    ~DSTypeSelector();
    void setList();
    bool getType(QString &type);        // empty: all types
    void setPixmap(QPixmap pix);

protected:
    void resizeEvent(QResizeEvent *);
    bool eventFilter(QObject *, QEvent *);

protected slots:
    void leftBtnSlot();
    void rightBtnSlot();

private:
    void freshItem(int first);

    int m_first;                        // the type of the first button
    int m_current;
    int m_count;
    QStrList m_typeList;
    QLabel *m_label;
    DSPictureBtn *m_left;
    DSPictureBtn *m_right;
    QRadioButton *m_item[DS_TYPE_ITEMS];
    QHBoxLayout *m_layout;
};

#endif
