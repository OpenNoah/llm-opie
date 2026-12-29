#include "rtxfacepanel.h"

#include <qapplication.h>
#include <qlayout.h>
#include <qpainter.h>

#include "rtxinformationwnd.h"

// The picture of a user; vendor: the state is not used
QImage rtxFaceImage(int head, int state)
{
    QString file = PICS_PATH + "CustomHead/%1.png";
    return rtxLoadImage(file.arg(head));
}

// Nothing calls it, the name is ours
QPixmap rtxFacePixmap(int head, int state)
{
    QString file = PICS_PATH + "CustomHead/%1.png";
    return rtxLoadPixmap(file.arg(head));
}

RTXFaceLabel::RTXFaceLabel(QWidget *parent, const char *name)
    : QLabel(parent, name)
{
    m_face = 0;
    m_normal = 0;
    m_click = 0;
    m_down = FALSE;
}

RTXFaceLabel::~RTXFaceLabel()
{
    if (m_face) {
        delete m_face;
        m_face = 0;
    }
    if (m_normal) {
        delete m_normal;
        m_normal = 0;
    }
    if (m_click) {
        delete m_click;
        m_click = 0;
    }
}

void RTXFaceLabel::setFace(QImage &img)
{
    if (m_face) {
        delete m_face;
        m_face = 0;
    }
    m_face = new QImage(img);
    repaint();
}

void RTXFaceLabel::setFace(QPixmap &pm)
{
    if (m_face) {
        delete m_face;
        m_face = 0;
    }
    m_face = new QImage(pm.convertToImage());
    repaint();
}

// Nothing calls it, the name is ours
QImage *RTXFaceLabel::face()
{
    return m_face;
}

void RTXFaceLabel::setBasemapNormal(QImage &img)
{
    if (m_normal) {
        delete m_normal;
        m_normal = 0;
    }
    m_normal = new QImage(img);
}

void RTXFaceLabel::setBasemapClick(QImage &img)
{
    if (m_click) {
        delete m_click;
        m_click = 0;
    }
    m_click = new QImage(img);
}

void RTXFaceLabel::setDown(bool on)
{
    m_down = on;
    update();
    qApp->processEvents();
}

void RTXFaceLabel::drawContents(QPainter *p)
{
    if (!p)
        return;
    QPixmap pm;
    if (m_down && m_click) {
        pm.convertFromImage(m_click->smoothScale(width(), height()));
        p->drawPixmap(QPoint(0, 0), pm);
    } else if (m_normal) {
        pm.convertFromImage(m_normal->smoothScale(width(), height()));
        p->drawPixmap(QPoint(0, 0), pm);
    }
    if (m_face) {
        if (m_down)
            p->drawImage(5, 5, m_face->smoothScale(width() - 10, height() - 10));
        else
            p->drawImage(4, 4, m_face->smoothScale(width() - 8, height() - 8));
    }
}

void RTXFaceLabel::mousePressEvent(QMouseEvent *e)
{
    QWidget::mousePressEvent(e);
    setDown(TRUE);
}

void RTXFaceLabel::mouseReleaseEvent(QMouseEvent *e)
{
    QWidget::mouseReleaseEvent(e);
    setDown(FALSE);
    emit clicked();
}

RTXFacePanel::RTXFacePanel(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    initUI();
}

// Nothing calls it
RTXFacePanel::RTXFacePanel(UI_UserInfo &info, QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    initUI();
    setUserInfo(info);
}

RTXFacePanel::~RTXFacePanel()
{
}

void RTXFacePanel::initUI()
{
    initUserInfo(m_info);
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setMargin(2);
    layout->setSpacing(4);
    m_face = new RTXFaceLabel(this);
    QImage normal = rtxLoadImage("facepanel_small");
    m_face->setBasemapNormal(normal);
    QImage click = rtxLoadImage("facepanel_small_clk");
    m_face->setBasemapClick(click);
    m_name = new QLabel(this);
    layout->addWidget(m_face);
    layout->addWidget(m_name);
    connect(m_face, SIGNAL(clicked()), this, SLOT(procEditUserInfo()));
}

void RTXFacePanel::setBackgroundPixmap(const QPixmap &pm)
{
    QWidget::setBackgroundPixmap(pm);
    m_face->setBackgroundOrigin(ParentOrigin);
    m_face->setBackgroundPixmap(pm);
    m_name->setBackgroundOrigin(ParentOrigin);
    m_name->setBackgroundPixmap(pm);
}

void RTXFacePanel::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    if (m_face) {
        int size = e->size().width();
        if (size > e->size().height())
            size = e->size().height();
        m_face->setFixedSize(size - 4, size - 4);
    }
}

void RTXFacePanel::setUserInfo(UI_UserInfo &info)
{
    m_info = info;
    updateUserInfo();
}

// Nothing calls it, the name is ours
UI_UserInfo &RTXFacePanel::userInfo()
{
    return m_info;
}

void RTXFacePanel::updateUserInfo()
{
    if (m_face) {
        if (m_info.state == UI_OffLine || m_info.state == UI_OnLine) {
            QImage img = rtxFaceImage(m_info.head, m_info.state);
            m_face->setFace(img);
        } else {
            QPixmap pm(30, 30);
            QImage img = rtxFaceImage(m_info.head, m_info.state);
            QPixmap state = rtxLoadPixmap(QString("state_%1").arg(m_info.state + 1));
            QPainter p(&pm);
            p.drawImage(0, 0, img.smoothScale(pm.width(), pm.height()));
            p.drawPixmap(pm.width() - state.width(), pm.height() - state.height(), state);
            p.end();
            m_face->setFace(pm);
        }
    }
    if (m_name)
        m_name->setText(GBK_QSTRING(m_info.name));
}

void RTXFacePanel::procEditUserInfo()
{
    qDebug("%s", __PRETTY_FUNCTION__);
    RTXInformationWnd wnd(this);
    if (wnd.exec(TRUE) == QDialog::Accepted) {
        setUserInfo(g_selfInfo);
        UI_UserInfoChange(&g_selfInfo);
    }
}
