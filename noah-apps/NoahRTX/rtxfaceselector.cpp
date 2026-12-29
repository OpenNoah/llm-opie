#include "rtxfaceselector.h"

#include "noahrtx.h"
#include "rtxiconview.h"

// The text of a face in a message and its picture in CustomFace/
static QString s_faces[][2] = {
    { GBK_QSTRING("(龇牙)"), "001.png" },
    { GBK_QSTRING("(憨笑)"), "003.png" },
    { GBK_QSTRING("(色)"), "004.png" },
    { GBK_QSTRING("(偷笑)"), "005.png" },
    { GBK_QSTRING("(微笑)"), "006.png" },
    { GBK_QSTRING("(拜拜)"), "007.png" },
    { GBK_QSTRING("(嘘)"), "008.png" },
    { GBK_QSTRING("(得意)"), "009.png" },
    { GBK_QSTRING("(酷)"), "010.png" },
    { GBK_QSTRING("(睡)"), "011.png" },
    { GBK_QSTRING("(流汗)"), "012.png" },
    { GBK_QSTRING("(晕)"), "013.png" },
    { GBK_QSTRING("(撇嘴)"), "014.png" },
    { GBK_QSTRING("(惊讶)"), "015.png" },
    { GBK_QSTRING("(大哭)"), "016.png" },
    { GBK_QSTRING("(惊恐)"), "017.png" },
    { GBK_QSTRING("(大兵)"), "018.png" },
    { GBK_QSTRING("(抓狂)"), "019.png" },
    { GBK_QSTRING("(咒骂)"), "020.png" },
    { GBK_QSTRING("(白眼)"), "021.png" },
    { GBK_QSTRING("(足球)"), "002.png" },
    { GBK_QSTRING("(咖啡)"), "022.png" },
    { GBK_QSTRING("(礼物)"), "023.png" },
    { GBK_QSTRING("(蛋糕)"), "024.png" },
    { GBK_QSTRING("(玫瑰)"), "025.png" },
    { GBK_QSTRING("(拥抱)"), "026.png" },
    { GBK_QSTRING("(握手)"), "027.png" },
    { GBK_QSTRING("(强)"), "028.png" },
    { GBK_QSTRING("(弱)"), "029.png" },
    { GBK_QSTRING("(胜利)"), "030.png" },
    { GBK_QSTRING("(闪电)"), "031.png" },
    { GBK_QSTRING("(太阳)"), "032.png" },
    { GBK_QSTRING("(下雨)"), "033.png" },
    { GBK_QSTRING("(月亮)"), "034.png" },
    { GBK_QSTRING("(雪人)"), "035.png" },
    { GBK_QSTRING("(刀)"), "036.png" },
    { GBK_QSTRING("(电话)"), "039.png" },
    { GBK_QSTRING("(凋谢)"), "046.png" },
    { GBK_QSTRING("(爱心)"), "047.png" },
    { GBK_QSTRING("(示爱)"), "050.png" },
    { "", "" }
};

RTXFaceSelector::RTXFaceSelector(QWidget *parent, const char *name)
    : QWidget(parent, name, WType_Popup)
{
    initUI();
}

RTXFaceSelector::~RTXFaceSelector()
{
}

void RTXFaceSelector::initUI()
{
    m_view = new RTXIconView(this);
    m_view->setIconWidth(25);
    m_view->setIconHeight(25);
    connect(m_view, SIGNAL(clicked(int)), this, SLOT(procItemClicked(int)));
    setFocusPolicy(StrongFocus);
    loadFace();
}

void RTXFaceSelector::loadFace()
{
    for (int i = 0; s_faces[i][0] != ""; i++) {
        QImage img = rtxLoadImage(FACE_PICS_PATH + s_faces[i][1]);
        m_view->addItem(img);
    }
}

void RTXFaceSelector::setBackgroundPixmap(const QPixmap &pm)
{
    QWidget::setBackgroundPixmap(pm);
    PARENT_BACKGROUND(m_view, this)
}

void RTXFaceSelector::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    m_view->setGeometry(rect());
}

void RTXFaceSelector::focusOutEvent(QFocusEvent *e)
{
    QWidget::focusOutEvent(e);
}

void RTXFaceSelector::procItemClicked(int index)
{
    emit selected(s_faces[index][0]);
    close();
}

// "(微笑)" -> the path of its picture, "" when there is none
QString FaceCodeToFile(QString &code)
{
    QString file = "";
    for (int i = 0; s_faces[i][0] != ""; i++) {
        if (s_faces[i][0] == code) {
            file = FACE_PICS_PATH + s_faces[i][1];
            break;
        }
    }
    return file;
}
