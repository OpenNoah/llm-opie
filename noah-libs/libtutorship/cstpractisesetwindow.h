// Asks for the difficulty and the number of the exercises (libtutorship.so).
#ifndef CSTPRACTISESETWINDOW_H
#define CSTPRACTISESETWINDOW_H

#include <nmqdialog.h>

class QComboBox;
class QSpinBox;

class CSTPractiseSetWindow : public NMQDialog
{
    Q_OBJECT
public:
    CSTPractiseSetWindow(QString &z, QString &k, QWidget *parent = 0, const char *name = 0);

public slots:
    void slot_ok();

private:
    void initUI();

    QComboBox *difficulty;      // 212
    QSpinBox *number;           // 216
    QString zip;                // 220
    QString keyword;            // 224
};

#endif
