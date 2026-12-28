// Boxes for the letters of a choice (libtutorship.so).
#ifndef CSTSELECTGROUP_H
#define CSTSELECTGROUP_H

#include <qcheckbox.h>
#include <qframe.h>
#include <qlist.h>

class CSTSelectGroup : public QFrame
{
    Q_OBJECT
public:
    CSTSelectGroup(int n, QWidget *parent = 0, const char *name = 0);

    QString result();
    void setValue(QString &value);

private:
    int count;                  // 188
    QList<QCheckBox> boxes;     // 192
};

#endif
