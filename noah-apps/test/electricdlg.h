#ifndef ELECTRICDLG_H
#define ELECTRICDLG_H
#include "nmqdialog.h"

class QLabel;
class QGridLayout;
class QHBoxLayout;

class ElectricDlg : public NMQDialog
{
    Q_OBJECT
public:
    ElectricDlg(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = false);
    ~ElectricDlg();

protected:
    void timerEvent(QTimerEvent *);
    void readTestItems();

private:
    float m_voltage;
    bool m_charging;
    QLabel *m_voltageName;
    QLabel *m_voltageText;
    QLabel *m_stateName;
    QLabel *m_stateText;
    QGridLayout *m_grid;
    QHBoxLayout *m_layout;
};

#endif
