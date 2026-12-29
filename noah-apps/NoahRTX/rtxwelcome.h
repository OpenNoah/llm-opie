// What is shown at the place of the messages until one talks with somebody
#ifndef RTXWELCOME_H
#define RTXWELCOME_H

#include <qlabel.h>
#include <qwidget.h>

class RTXWelcome : public QWidget
{
    Q_OBJECT
public:
    RTXWelcome(QWidget *parent = 0, const char *name = 0);

    void setBackgroundPixmap(const QPixmap &pm);

private slots:
    void procOpenHome();

private:
    QLabel *m_title;
    QLabel *m_home;
};

#endif
