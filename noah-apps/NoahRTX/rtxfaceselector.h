// Selects a face for the message
#ifndef RTXFACESELECTOR_H
#define RTXFACESELECTOR_H

#include "nk2pub.h"
#include <qstring.h>
#include <qwidget.h>

class RTXIconView;

class RTXFaceSelector : public QWidget
{
    Q_OBJECT
public:
    RTXFaceSelector(QWidget *parent = 0, const char *name = 0);
    ~RTXFaceSelector();

    void setBackgroundPixmap(const QPixmap &pm);

signals:
    void selected(QString code);

protected:
    void resizeEvent(QResizeEvent *e);
    void focusOutEvent(QFocusEvent *e);

private slots:
    void procItemClicked(int index);

private:
    void initUI();
    void loadFace();

    RTXIconView *m_view;
};

#endif
