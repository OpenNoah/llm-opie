#ifndef NK2FINACOUNT_H
#define NK2FINACOUNT_H

#include <nmqdialog.h>

class QLabel;
class PELineEditDate;

// The sums of a period.
class NK2FinaCount : public NMQDialog
{
    Q_OBJECT
public:
    NK2FinaCount(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = TRUE);
    ~NK2FinaCount();

    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    QString GetButtonTip(WindowDecorationInterface::Button b);

private slots:
    void to_CountRecord();

private:
    void creatChildWidget();
    int get_TotalCount(QString from, QString to);

    PELineEditDate *m_from;
    PELineEditDate *m_to;
    QLabel *m_fromLabel;
    QLabel *m_toLabel;
    QLabel *m_inLabel;
    QLabel *m_outLabel;
    QLabel *m_in;
    QLabel *m_out;
    QLabel *m_totalLabel;
    QLabel *m_total;
    double m_inSum;
    double m_outSum;
    double m_difference;
};

#endif
