#ifndef FREQUENCYDLG_H
#define FREQUENCYDLG_H
#include "nmqdialog.h"
#include <qstring.h>

class QLabel;
class QHBoxLayout;

class FrequencyDlg : public NMQDialog
{
    Q_OBJECT
public:
    FrequencyDlg(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = false);
    ~FrequencyDlg();

protected:
    void readTestItem();

private:
    QString m_frequency;
    QLabel *m_name;
    QLabel *m_text;
    QHBoxLayout *m_row;
    QHBoxLayout *m_layout;
};

#endif
