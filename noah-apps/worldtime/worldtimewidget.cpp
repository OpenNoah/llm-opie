// The window of 世界时间 (worldtime). Reconstructed from the vendor's binary.
// The three cities are kept in /Settings/worldtime/citynum.ini: three ints of a QDataStream.
#include <time.h>
#include <unistd.h>
#include <qdatastream.h>
#include <qdir.h>
#include <qfile.h>
#include <qpixmap.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include "global.h"
#include "cityname.h"
#include "worldtimewidget.h"
#include "maintimewidget.h"
#include "mylist.h"

QString FILEPATH("/Settings/worldtime/");
QString PicPath("/pics/np1000/worldtime/");

WorldTimeWidget::WorldTimeWidget(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    clearWFlags(WStyle_Minimize);
    setCaption(tr("世界时间"));
    setName("wthelp");
    setWFlags(WStyle_ContextHelp);
    setBackgroundPixmap(QPixmap(g_Path + PicPath + "backgound.png"));
    startTimer(1000);
    initProperty();
    m_first = new MainTimeWidget(0, m_region[0], countDateTime(m_region[0]), g_Path + PicPath + "pix2.png", this);
    m_second = new MainTimeWidget(1, m_region[1], countDateTime(m_region[1]), g_Path + PicPath + "pix2.png", this);
    m_third = new MainTimeWidget(2, m_region[2], countDateTime(m_region[2]), g_Path + PicPath + "pix2.png", this);
    m_cityList = new MyList(this);
    m_cityList->setGeometry(0, 0, 320, 215);
    for (int i = 0; i < CITYNUM; i++)
        m_cityList->insertItem(tr(s_cityName[i].latin1()));
    m_first->setGeometry(13, 5, 290, 64);
    m_second->setGeometry(13, 70, 290, 64);
    m_third->setGeometry(13, 135, 290, 64);
    connect(m_first, SIGNAL(sigDispCityNameList(int)), this, SLOT(showCityNameList(int)));
    connect(m_second, SIGNAL(sigDispCityNameList(int)), this, SLOT(showCityNameList(int)));
    connect(m_third, SIGNAL(sigDispCityNameList(int)), this, SLOT(showCityNameList(int)));
    connect(m_cityList, SIGNAL(clicked(QListBoxItem *)), this, SLOT(readCurrentItem(QListBoxItem *)));
    connect(m_cityList, SIGNAL(returnPressed(QListBoxItem *)), this, SLOT(readCurrentItem(QListBoxItem *)));
    connect(m_first, SIGNAL(sigNewSize(int)), this, SLOT(resizeCityNameList(int)));
    connect(m_first, SIGNAL(sigMousePress()), this, SLOT(receiveMousePress()));
    connect(m_second, SIGNAL(sigMousePress()), this, SLOT(receiveMousePress()));
    connect(m_third, SIGNAL(sigMousePress()), this, SLOT(receiveMousePress()));
    connect(m_first, SIGNAL(sigKeyPress(int, int)), this, SLOT(spinTimeRegion(int, int)));
    connect(m_second, SIGNAL(sigKeyPress(int, int)), this, SLOT(spinTimeRegion(int, int)));
    connect(m_third, SIGNAL(sigKeyPress(int, int)), this, SLOT(spinTimeRegion(int, int)));
    showMaximized();
    setFixedSize(320, 214);
    setSizePolicy(QSizePolicy());
}

void WorldTimeWidget::initProperty()
{
    // the vendor's slip: timerEvent reads TimeSetting, which corrects the difference after a second
    Config cfg("myTimeSetting");
    cfg.setGroup("myZoneSetting");
    int diff = cfg.readNumEntry("timeDiff", 28800);
    m_localDiff = diff / 360;
    m_dateTime = QDateTime::currentDateTime();
#ifdef NOAH_HOST_PORT
    useUtc();
#endif
    QFile file(FILEPATH + "citynum.ini");
    if (file.exists()) {
        if (file.open(IO_ReadOnly)) {
            QDataStream s(&file);
            s >> m_region[0];
            s >> m_region[1];
            s >> m_region[2];
            file.close();
            return;
        }
        qDebug("read file fail");
        m_region[0] = 3;
        m_region[1] = 5;
        m_region[2] = 10;
    } else {
        m_region[0] = 3;
        m_region[1] = 5;
        m_region[2] = 10;
    }
}

#ifdef NOAH_HOST_PORT
// The computer's clock has its own time zone, not the one of the device's settings.
void WorldTimeWidget::useUtc()
{
    time_t now = time(0);
    const struct tm *t = gmtime(&now);
    m_dateTime = QDateTime(QDate(t->tm_year + 1900, t->tm_mon + 1, t->tm_mday),
                           QTime(t->tm_hour, t->tm_min, t->tm_sec));
    m_localDiff = 0;
}
#endif

void WorldTimeWidget::closeEvent(QCloseEvent *e)
{
    if (e) {
        if (m_cityList->isVisible()) {
            m_cityList->hide();
            receiveMousePress();
            e->ignore();
        } else {
            saveProperty();
            e->accept();
        }
    }
}

void WorldTimeWidget::saveProperty()
{
    QDir dir(FILEPATH);
    if (!dir.exists())
        dir.mkdir(FILEPATH);
    QFile file(FILEPATH + "citynum.ini");
    if (file.open(IO_WriteOnly)) {
        QDataStream s(&file);
        s << m_region[0];
        s << m_region[1];
        s << m_region[2];
        file.close();
        sync();
        return;
    }
    qDebug("write file fail");
}

void WorldTimeWidget::timerEvent(QTimerEvent *e)
{
    if (e) {
        m_dateTime = QDateTime::currentDateTime();
        Config cfg("TimeSetting");
        cfg.setGroup("myZoneSetting");
        int diff = cfg.readNumEntry("timeDiff", 28800);
        m_localDiff = diff / 360;
#ifdef NOAH_HOST_PORT
        useUtc();
#endif
        m_first->setDateTimeLab(countDateTime(m_region[0]));
        m_second->setDateTimeLab(countDateTime(m_region[1]));
        m_third->setDateTimeLab(countDateTime(m_region[2]));
    }
}

void WorldTimeWidget::keyPressEvent(QKeyEvent *e)
{
    if (e) {
        qDebug("receive key");
        if (e->key() == Key_Prior || e->key() == Key_Left)
            focusNextPrevChild(false);
        else if (e->key() == Key_Next || e->key() == Key_Right)
            focusNextPrevChild(true);
        else if (e->key() == Key_Escape) {
            if (m_cityList->hasFocus()) {
                qDebug("recive mousePressEvent");
                m_cityList->hide();
                receiveMousePress();
            } else {
                qDebug("citylist is not visible");
                qApp->quit();
            }
        } else
            QWidget::keyPressEvent(e);
    }
}

WorldTimeWidget::~WorldTimeWidget()
{
    if (m_third) {
        delete m_third;
        m_third = 0;
    }
    if (m_second) {
        delete m_second;
        m_second = 0;
    }
    if (m_first) {
        delete m_first;
        m_first = 0;
    }
    if (m_cityList) {
        delete m_cityList;
        m_cityList = 0;
    }
}

void WorldTimeWidget::readCurrentItem(QListBoxItem *item)
{
    if (item) {
        int index = m_cityList->index(item);
        switch (m_identity) {
        case 0:
            m_first->setSubFocus();
            m_cityList->hide();
            m_region[0] = index;
            m_first->setTimeRegion(index);
            m_first->setDateTimeLab(countDateTime(m_region[0]));
            break;
        case 1:
            m_second->setSubFocus();
            m_cityList->hide();
            m_region[1] = index;
            m_second->setTimeRegion(index);
            m_second->setDateTimeLab(countDateTime(m_region[1]));
            break;
        case 2:
            m_third->setSubFocus();
            m_cityList->hide();
            m_region[2] = index;
            m_third->setTimeRegion(index);
            m_third->setDateTimeLab(countDateTime(m_region[2]));
            break;
        default:
            qDebug("m_identity have error");
            break;
        }
    }
}

void WorldTimeWidget::spinTimeRegion(int id, int region)
{
    switch (id) {
    case 0:
        m_region[0] = region;
        m_first->setTimeRegion(region);
        m_first->setDateTimeLab(countDateTime(m_region[0]));
        break;
    case 1:
        m_region[1] = region;
        m_second->setTimeRegion(region);
        m_second->setDateTimeLab(countDateTime(m_region[1]));
        break;
    case 2:
        m_region[2] = region;
        m_third->setTimeRegion(region);
        m_third->setDateTimeLab(countDateTime(m_region[2]));
        break;
    default:
        qDebug("error time region id");
        break;
    }
}

QDateTime WorldTimeWidget::countDateTime(int region)
{
    return m_dateTime.addSecs((s_cityDiff[region] - m_localDiff) * 360);
}

void WorldTimeWidget::resizeCityNameList(int width)
{
    qDebug("access resize citynamelist");
    width += 8;
    m_cityList->setGeometry(width, 0, 320 - width, 215);
}

void WorldTimeWidget::showCityNameList(int id)
{
    m_identity = id;
    qDebug("show cityname list %d", id);
    m_cityList->show();
    m_cityList->setCurrentItem(m_region[m_identity]);
}

void WorldTimeWidget::mousePressEvent(QMouseEvent *e)
{
    if (e)
        receiveMousePress();
}

void WorldTimeWidget::receiveMousePress()
{
    if (m_cityList->hasFocus()) {
        switch (m_identity) {
        case 0:
            m_first->setSubFocus();
            break;
        case 1:
            m_second->setSubFocus();
            break;
        case 2:
            m_third->setSubFocus();
            break;
        default:
            qDebug("m_identity have error");
            break;
        }
    }
}
