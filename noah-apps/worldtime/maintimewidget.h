#ifndef MAINTIMEWIDGET_H
#define MAINTIMEWIDGET_H

#include <qdatetime.h>
#include <qwidget.h>

class MyComboBox;
class QLabel;
class QLCDNumber;

// One of the three cities: its name, the date and the time there.
class MainTimeWidget : public QWidget
{
    Q_OBJECT
public:
    MainTimeWidget(int id, int region, const QDateTime &dt, QString pic, QWidget *parent = 0, const char *name = 0);
    ~MainTimeWidget();

    void setTimeRegion(int region);
    void setDateTimeLab(const QDateTime &dt);
    void setSubFocus();

signals:
    void sigDispCityNameList(int id);
    void sigNewSize(int width);
    void sigMousePress();
    void sigKeyPress(int id, int region);

protected:
    void keyPressEvent(QKeyEvent *e);
    void mousePressEvent(QMouseEvent *e);
    bool eventFilter(QObject *o, QEvent *e);
    void resizeEvent(QResizeEvent *e);

protected slots:
    void dispCityNameList();

private:
    void initDateTimeLab(const QDateTime &dt);

    int m_id;
    int m_region;               // index into s_cityName
    QDateTime m_dateTime;
    MyComboBox *m_city;
    QLabel *m_dateLabel;
    QLCDNumber *m_timeLcd;
    QLabel *m_frame;
};

#endif
