#ifndef VFACEICON_H
#define VFACEICON_H

#include <qwidget.h>
#include <qstring.h>

class VFaceIconPrivate;

// A number shown as that many faces, or as face x number
class VFaceIcon : public QWidget
{
    Q_OBJECT
public:
    VFaceIcon(QString face, QString times, QString digits, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    VFaceIcon(QString face, bool green, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~VFaceIcon();
    void setNum(int num);
    int getNum();

protected:
    void paintEvent(QPaintEvent *e);

private:
    VFaceIconPrivate *d;
    int m_num;
};

#endif
