/* vlmsetitemhelp.cpp: vlmSetItemHelp: the 帮助信息 page of vlmSportObjectSet, see vlmsetitemhelp.h. */

#include "vlmsetitemhelp.h"
#include <qfont.h>
#include <qlabel.h>

/* @0x4e36f8 */
vlmSetItemHelp::~vlmSetItemHelp()
{
}

/* @0x4e3748 */
void vlmSetItemHelp::createHelpPub()
{
    QString s = tr("\xb0\xef\xd6\xfa");   /* 帮助 */
    m_label164->setGeometry(60, 10, 200, 120);
    switch (m_i172) {
    case 9:
        s = tr("&nbsp;&nbsp;&nbsp;&nbsp;\xb8\xf9\xbe\xdd\xc4\xfa\xd1\xa1\xd4\xf1\xb5\xc4\xbc\xc6\xcb\xe3\xb7\xbd\xb7\xa8\xa3\xac\xbc\xc6\xcb\xe3\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xd4\xda\xc6\xe4\xd6\xd0\xca\xdc\xb5\xbd\xb5\xc4\xd7\xe8\xc1\xa6\xa1\xa3\xbf\xc9\xd2\xd4\xd3\xc3\xc0\xb4\xc4\xa3\xc4\xe2\xbf\xd5\xc6\xf8\xa1\xa2\xcb\xae\xbb\xf2\xc6\xe4\xcb\xfc\xbd\xe9\xd6\xca\xb6\xd4\xd4\xcb\xb6\xaf\xce\xef\xcc\xe5\xb5\xc4\xd7\xe8\xc4\xe1\xd7\xf7\xd3\xc3\xa1\xa3\xc0\xfd\xc8\xe7\xa3\xba\xb5\xaf\xb5\xc0\xb9\xec\xbc\xa3\xa3\xac\xd7\xe8\xc4\xe1\xd5\xf1\xb5\xb4\xa1\xa3");   /* &nbsp;&nbsp;&nbsp;&nbsp;根据您选择的计算方法，计算运动对象在其中受到的阻力。可以用来模拟空气、水或其它介质对运动物体的阻尼作用。例如：弹道轨迹，阻尼振荡。 */
        break;
    case 10:
        s = tr("&nbsp;&nbsp;&nbsp;&nbsp;\xd2\xbb\xb6\xcb\xb9\xcc\xb6\xa8\xa3\xac\xc1\xed\xd2\xbb\xb6\xcb\xc1\xac\xbd\xd3\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xbb\xf2\xbb\xac\xbf\xe9\xa1\xa3\xd7\xf1\xd1\xad\xba\xfa\xbf\xcb\xb6\xa8\xc2\xc9:</br></br>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<font size=\"7\"><b>F = Kx</b></font>");   /* &nbsp;&nbsp;&nbsp;&nbsp;一端固定，另一端连接运动对象或滑块。遵循胡克定律:</br></br>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<font size=\"7\"><b>F = Kx</b></font> */
        break;
    case 11:
        s = tr("&nbsp;&nbsp;&nbsp;&nbsp;\xd3\xc3\xd3\xda\xc1\xac\xbd\xd3\xc1\xbd\xb8\xf6\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xbb\xf2\xbb\xac\xbf\xe9\xb5\xc4\xb5\xaf\xbb\xc9\xa1\xa3\xd7\xf1\xd1\xad\xba\xfa\xbf\xcb\xb6\xa8\xc2\xc9:</br></br>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<font size=\"7\"><b>F = Kx</b></font>");   /* &nbsp;&nbsp;&nbsp;&nbsp;用于连接两个运动对象或滑块的弹簧。遵循胡克定律:</br></br>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<font size=\"7\"><b>F = Kx</b></font> */
        break;
    case 12:
        s = tr("&nbsp;&nbsp;&nbsp;&nbsp;\xd3\xc3\xd3\xda\xd0\xfc\xb9\xd2\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xa3\xac\xc4\xa3\xc4\xe2\xd5\xe6\xca\xb5\xb5\xc4\xc9\xfe\xd7\xd3\xa1\xa3\xbf\xc9\xd2\xd4\xd3\xc3\xc0\xb4\xd6\xc6\xd7\xf7\xb5\xa5\xb0\xda\xa1\xa2\xc5\xa3\xb6\xd9\xb0\xda\xb5\xc8\xa1\xa3");   /* &nbsp;&nbsp;&nbsp;&nbsp;用于悬挂运动对象，模拟真实的绳子。可以用来制作单摆、牛顿摆等。 */
        break;
    case 13:
        s = tr("\xd3\xc3\xd3\xda\xc1\xac\xbd\xd3\xc1\xbd\xb8\xf6\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xa3\xac\xc4\xa3\xc4\xe2\xd5\xe6\xca\xb5\xb5\xc4\xc9\xfe\xd7\xd3\xa1\xa3");   /* 用于连接两个运动对象，模拟真实的绳子。 */
        break;
    case 14:
        s = tr("\xd3\xc3\xd3\xda\xd0\xfc\xb9\xd2\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xa3\xac\xc4\xa3\xc4\xe2\xd5\xe6\xca\xb5\xb5\xc4\xb8\xd5\xb8\xcb\xa1\xa3");   /* 用于悬挂运动对象，模拟真实的刚杆。 */
        break;
    case 15:
        s = tr("\xd3\xc3\xd3\xda\xc1\xac\xbd\xd3\xc1\xbd\xb8\xf6\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xa3\xac\xc4\xa3\xc4\xe2\xd5\xe6\xca\xb5\xb5\xc4\xb8\xd5\xb8\xcb\xa1\xa3");   /* 用于连接两个运动对象，模拟真实的刚杆。 */
        break;
    case 16: case 17:
        s = tr("&nbsp;&nbsp;&nbsp;&nbsp;\xcb\xfc\xbc\xc8\xbf\xc9\xd2\xd4\xca\xc7\xb9\xec\xb5\xc0\xa3\xac\xd2\xb2\xbf\xc9\xd2\xd4\xca\xc7\xbe\xdf\xd3\xd0\xb5\xaf\xd0\xd4\xb5\xc4\xb5\xb2\xb0\xe5\xa1\xa3\xb5\xb1\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xb4\xa9\xd4\xda\xc6\xe4\xd6\xd0\xca\xb1\xa3\xac\xcb\xfc\xbe\xcd\xca\xc7\xb9\xec\xb5\xc0\xa3\xac\xb2\xa2\xbf\xc9\xd2\xd4\xc9\xe8\xd6\xc3\xc4\xa6\xb2\xc1\xcf\xb5\xca\xfd\xa1\xa3\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xb4\xd3\xcd\xe2\xc3\xe6\xd7\xb2\xbb\xf7\xcb\xfc\xca\xb1\xa3\xac\xcb\xfc\xbe\xcd\xca\xc7\xd2\xbb\xb8\xf6\xb5\xaf\xd0\xd4\xb5\xc4\xb5\xb2\xb0\xe5\xa1\xa3");   /* &nbsp;&nbsp;&nbsp;&nbsp;它既可以是轨道，也可以是具有弹性的挡板。当运动对象穿在其中时，它就是轨道，并可以设置摩擦系数。运动对象从外面撞击它时，它就是一个弹性的挡板。 */
        break;
    }
    m_label164->setText(s);
}

/* @0x4e3c84 */
void vlmSetItemHelp::createHelpChiChang()
{
    QFont f;
    m_label164->setGeometry(60, 10, 200, 100);
    m_label164->setText(tr("\xd5\xe2\xca\xc7\xd2\xbb\xb8\xf6\xc7\xf8\xd3\xf2\xb5\xc4\xd4\xc8\xc7\xbf\xb4\xc5\xb3\xa1\xa1\xa3<br>\xb4\xf8\xd3\xd0\xb5\xe7\xc1\xbf\xb5\xc4\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xb8\xf9\xbe\xdd\xd7\xf3\xca\xd6\xb6\xa8\xd4\xf2\xd4\xda\xc6\xe4\xd6\xd0\xca\xdc\xb5\xbd\xc2\xe5\xc2\xd7\xd7\xc8\xc1\xa6\xb5\xc4\xd7\xf7\xd3\xc3\xa1\xa3                             <br>\xd4\xda\xb4\xf8\xb5\xe7\xc1\xa3\xd7\xd3\xd4\xda\xb4\xc5\xb3\xa1\xd6\xd0\xb5\xc4\xd4\xc8\xcb\xd9\xd4\xb2\xd6\xdc\xd4\xcb\xb6\xaf\xa1\xa2\xc1\xa3\xd7\xd3\xbc\xd3\xcb\xd9\xc6\xf7\xa1\xa2\xcb\xd9\xb6\xc8\xd1\xa1\xd4\xf1\xc6\xf7\xd6\xd0\xb6\xbc\xd2\xaa\xca\xb9\xd3\xc3\xb5\xbd\xb4\xc5\xb3\xa1\xa1\xa3"));   /* 这是一个区域的匀强磁场。<br>带有电量的运动对象根据左手定则在其中受到洛伦兹力的作用。                             <br>在带电粒子在磁场中的匀速圆周运动、粒子加速器、速度选择器中都要使用到磁场。 */
    m_label164 = new QLabel("F = qvB", this);
    f = m_label164->font();
    f.setPointSize(16);
    m_label164->setFont(f);
    m_label164->setGeometry(100, 110, 8 * m_i160, m_i156);
}

/* @0x4e402c */
void vlmSetItemHelp::createHelpDianChang()
{
    QFont f;
    m_label164->setGeometry(60, 10, 200, 100);
    m_label164->setText(tr("\xd5\xe2\xca\xc7\xd2\xbb\xb8\xf6\xbe\xd8\xd0\xce\xc7\xf8\xd3\xf2\xb5\xc4\xd4\xc8\xc7\xbf\xb5\xe7\xb3\xa1\xa1\xa3</br>\xb4\xf8\xd3\xd0\xb5\xe7\xc1\xbf\xb5\xc4\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xd4\xda\xc6\xe4\xd6\xd0\xbb\xe1\xca\xdc\xb5\xbd\xbf\xe2                             \xc2\xd8\xc1\xa6\xb5\xc4\xd7\xf7\xd3\xc3\xa1\xa3</br>\xcb\xfc\xbf\xc9\xd2\xd4\xca\xb9\xb4\xf8\xb5\xe7\xc1\xa3\xd7\xd3\xbc\xd3\xcb\xd9\xbb\xf2\xc6\xab\xd7\xaa\xa3\xac\xd4\xda\xc1\xa3\xd7\xd3\xbc\xd3\xcb\xd9\xc6\xf7\xa3\xac\xcb\xd9\xb6\xc8\xd1\xa1\xd4\xf1                             \xc6\xf7\xd6\xd0\xb6\xbc\xd2\xaa\xca\xb9\xd3\xc3\xb5\xbd\xb5\xe7\xb3\xa1\xa1\xa3"));   /* 这是一个矩形区域的匀强电场。</br>带有电量的运动对象在其中会受到库                             仑力的作用。</br>它可以使带电粒子加速或偏转，在粒子加速器，速度选择                             器中都要使用到电场。 */
    m_label164 = new QLabel("F = EQ", this);
    f = m_label164->font();
    f.setPointSize(16);
    m_label164->setFont(f);
    m_label164->setGeometry(100, 110, 6 * m_i160, m_i156);
}

/* @0x4e43dc */
void vlmSetItemHelp::createHelpYinLi()
{
    QFont f;
    QFont f2;
    m_label164->setGeometry(60, 10, 200, 60);
    m_label164->setText(tr("\xd7\xf1\xd1\xad\xcd\xf2\xd3\xd0\xd2\xfd\xc1\xa6\xb6\xa8\xc2\xc9\xa3\xac\xb6\xd4\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xd3\xd0\xd2\xfd\xc1\xa6\xd7\xf7\xd3\xc3\xa1\xa3\xbf\xc9\xd2\xd4\xc4\xa3\xc4\xe2\xb5\xd8\xc7\xf2\xa1\xa2\xcc\xab\xd1\xf4\xb5\xc8\xa1\xa3"));   /* 遵循万有引力定律，对运动对象有引力作用。可以模拟地球、太阳等。 */
    m_label164 = new QLabel("F = G", this);
    f2 = m_label164->font();
    f2.setPointSize(16);
    m_label164->setFont(f2);
    m_label164->setGeometry(100, 90, 5 * m_i160, m_i156);
    m_label164 = new QLabel("M * m", this);
    m_label164->setFont(f2);
    m_label164->setGeometry(7 * m_i160 + 100, 75, 5 * m_i160, m_i156);
    m_label164 = new QLabel(this);
    m_label164->setGeometry(5 * m_i160 + 100, 96, 10 * m_i160, 1);
    m_label164->setBackgroundColor(m_label164->foregroundColor());
    m_label164 = new QLabel("r", this);
    m_label164->setFont(f2);
    m_label164->setGeometry(9 * m_i160 + 100, 105, m_i160, m_i156);
    m_label168 = new QLabel("2", this);
    f = m_label168->font();
    f.setPointSize(6);
    m_label168->setFont(f);
    m_label168->setGeometry(m_label164->x() + m_label164->width() + 2, 98, m_i160, m_i156);
}

/* @0x4e4cdc */
void vlmSetItemHelp::createHelpDianHe()
{
    QFont f;
    QFont f2;
    m_label164->setGeometry(60, 10, 200, 60);
    m_label164->setText(tr("\xd7\xf1\xd1\xad\xbf\xe2\xc2\xd8\xb6\xa8\xc2\xc9\xa3\xac\xb6\xd4\xb4\xf8\xb5\xe7\xb5\xc4\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xd3\xd0\xce\xfc\xd2\xfd\xbb\xf2\xc5\xc5\xb3\xe2\xb5\xc4\xd7\xf7\xd3\xc3\xa1\xa3"));   /* 遵循库仑定律，对带电的运动对象有吸引或排斥的作用。 */
    m_label164 = new QLabel("F = K", this);
    f2 = m_label164->font();
    f2.setPointSize(16);
    m_label164->setFont(f2);
    m_label164->setGeometry(100, 90, 5 * m_i160, m_i156);
    m_label164 = new QLabel("Q", this);
    m_label164->setFont(f2);
    m_label164->setGeometry(7 * m_i160 + 100, 75, m_i160, m_i156);
    m_label168 = new QLabel("1", this);
    f = m_label168->font();
    f.setPointSize(6);
    m_label168->setFont(f);
    m_label168->setGeometry(m_label164->x() + m_label164->width() + 2, 80, m_i160, m_i156);
    m_label164 = new QLabel("* Q", this);
    m_label164->setFont(f2);
    m_label164->setGeometry(m_label168->x() + m_label168->width(), 75, 3 * m_i160, m_i156);
    m_label168 = new QLabel("2", this);
    m_label168->setFont(f);
    m_label168->setGeometry(m_label164->x() + m_label164->width() + 2, 80, m_i160, m_i156);
    m_label164 = new QLabel(this);
    m_label164->setGeometry(5 * m_i160 + 100, 96, 10 * m_i160, 1);
    m_label164->setBackgroundColor(m_label164->foregroundColor());
    m_label164 = new QLabel("r", this);
    m_label164->setFont(f2);
    m_label164->setGeometry(9 * m_i160 + 100, 105, m_i160, m_i156);
    m_label168 = new QLabel("2", this);
    m_label168->setFont(f);
    m_label168->setGeometry(m_label164->x() + m_label164->width() + 2, 98, m_i160, m_i156);
}

/* @0x4e59cc */
vlmSetItemHelp::vlmSetItemHelp(int w, int h, THINGTYPE type, QWidget* parent, const char* name)
    : QWidget(parent, name), m_i156(h), m_i160(w)
{
    m_i172 = type;
    QFont f;
    f = font();
    f.setPointSize(12);
    setFont(f);
    m_label164 = new QLabel(this);
    m_label164->setTextFormat(RichText);
    switch (m_i172) {
    case THING_EE:
        createHelpDianHe();
        break;
    case THING_MM:
        createHelpYinLi();
        break;
    case THING_EA:
        createHelpDianChang();
        break;
    case THING_BA:
        createHelpChiChang();
        break;
    default:
        createHelpPub();
        break;
    }
}
