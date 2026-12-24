#ifndef WORLDTIMEWIDGET_H
#define WORLDTIMEWIDGET_H

#include <qdatetime.h>
#include <nmqwidget.h>

class MainTimeWidget;
class MyList;
class QListBoxItem;

// The window of 世界时间.
class WorldTimeWidget : public NMQWidget
{
    Q_OBJECT
public:
    WorldTimeWidget(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = false);
    ~WorldTimeWidget();

protected:
    void closeEvent(QCloseEvent *e);
    void timerEvent(QTimerEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void mousePressEvent(QMouseEvent *e);

protected slots:
    void showCityNameList(int id);
    void readCurrentItem(QListBoxItem *item);
    void resizeCityNameList(int width);
    void receiveMousePress();
    void spinTimeRegion(int id, int region);

private:
    void initProperty();
    void saveProperty();
    QDateTime countDateTime(int region);

#ifdef NOAH_HOST_PORT
    void useUtc();
#endif
    int m_identity;             // the city whose list is open
    int m_localDiff;            // tenths of an hour, the user's own time zone
    int m_region[3];
    QDateTime m_dateTime;
    MyList *m_cityList;
    MainTimeWidget *m_first;
    MainTimeWidget *m_second;
    MainTimeWidget *m_third;
};

#endif
