#ifndef MAINWIDGET_H
#define MAINWIDGET_H
#include "nmqwidget.h"

class QPushButton;
class QButtonGroup;
class QGridLayout;
class QHBoxLayout;

class MainWidget : public NMQWidget
{
    Q_OBJECT
public:
    MainWidget(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = false);
    ~MainWidget();

protected:
    void keyPressEvent(QKeyEvent *e);
#ifdef NOAH_HOST_PORT
    void closeEvent(QCloseEvent *e);
#endif

protected slots:
    void respondButton(int id);

private:
    QPushButton *m_electric;
    QPushButton *m_frequency;
    QPushButton *m_edition;
    QPushButton *m_checkSum;
    QPushButton *m_key;
    QPushButton *m_click;
    QPushButton *m_sdcard;
    QPushButton *m_lcd;
    QPushButton *m_wifi;
    QPushButton *m_sn;
    QButtonGroup *m_group;
    QGridLayout *m_grid;
    QHBoxLayout *m_layout;
};

#endif
