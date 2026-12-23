/* vlcmeteamend.cpp: vlcMeteAmend. See vlcmeteamend.h. */

#include "vlcmeteamend.h"
#include "vlcdata.h"
#include "vlcolorlabel.h"
#include "vlmnumlineedit.h"
#include <qlabel.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <stdlib.h>

/* The unit's static initialiser: the NK2 picture directory every unit gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

double vlcMeteAmend::getFZL()
{
    return m_fenziliang;
}

int vlcMeteAmend::getHHJ()
{
    return m_huahejia;
}

double vlcMeteAmend::getRJD()
{
    return m_rongjiedu;
}

QString vlcMeteAmend::getName()
{
    return m_name;
}

QColor vlcMeteAmend::getColor()
{
    return m_color;
}

vlcMeteAmend::~vlcMeteAmend()
{
}

/* The symbol must end with the mark of a state and must not be in the reagent file yet. */
void vlcMeteAmend::saveData()
{
    bool ok = true;
    QString name;
    QMessageBox box(0);
    box.setCaption(tr("\xb4\xed\xce\xf3\xcc\xe1\xca\xbe"));   /* 错误提示 */
    box.setIcon(QMessageBox::Warning);
    box.setTextFormat(RichText);
    name = m_nameEdit->text();
    if (name.isNull() || name.isEmpty()) {
        box.setText(tr("\xc3\xfb\xb3\xc6\xb2\xbb\xc4\xdc\xce\xaa\xbf\xd5!"));   /* 名称不能为空! */
        box.exec();
        m_nameEdit->setFocus();
        return;
    }
    if (vlc_yp_biao_shi(name) != tr("(\xb9\xcc\xcc\xe5)") &&   /* (固体) */
        vlc_yp_biao_shi(name) != tr("(\xd2\xba\xcc\xe5)") &&   /* (液体) */
        vlc_yp_biao_shi(name) != tr("(\xc6\xf8\xcc\xe5)") &&   /* (气体) */
        vlc_yp_biao_shi(name) != tr("(\xc8\xdc\xbd\xe2)") &&   /* (溶解) */
        vlc_yp_biao_shi(name) != tr("(\xd6\xb8\xca\xbe\xbc\xc1)") &&   /* (指示剂) */
        vlc_yp_biao_shi(name) != tr("(\xc0\xeb\xd7\xd3)")) {   /* (离子) */
        box.setText(tr("\xc4\xfa\xca\xe4\xc8\xeb\xb5\xc4\xd2\xa9\xc6\xb7\xc3\xfb\xb3\xc6\xb2\xbb\xb7\xfb\xba\xcf\xb7\xc2\xd5\xe6\xbb\xaf\xd1\xa7\xca\xb5\xd1\xe9\xca\xd2\xb5\xc4\xc3\xfc\xc3\xfb\xb9\xe6\xb7\xb6\xa3\xac\xc7\xeb\xd6\xd8\xd0\xc2\xca\xe4\xc8\xeb!"));   /* 您输入的药品名称不符合仿真化学实验室的命名规范，请重新输入! */
        box.exec();
        m_nameEdit->setFocus();
        return;
    }
    if (m_name == QString::null) {
        if (allyp_name_to_index(name, false) != -1) {
            box.setText(tr("\xc4\xfa\xca\xe4\xc8\xeb\xb5\xc4\xd2\xa9\xc6\xb7\xc3\xfb\xb3\xc6\xd3\xeb\xd2\xa9\xc6\xb7\xbf\xe2\xd6\xd0\xb5\xc4\xd2\xa9\xc6\xb7\xc3\xfb\xb3\xc6\xd3\xd0\xd6\xd8\xb8\xb4\xa3\xac\xc7\xeb\xbc\xec\xb2\xe9\xca\xe4\xc8\xeb\xca\xc7\xb7\xf1\xd5\xfd\xc8\xb7\xa1\xa3"));   /* 您输入的药品名称与药品库中的药品名称有重复，请检查输入是否正确。 */
            box.exec();
            m_nameEdit->setFocus();
            return;
        }
    } else {
        if (name != m_name && allyp_name_to_index(name, false) != -1) {
            box.setText(tr("\xc4\xfa\xca\xe4\xc8\xeb\xb5\xc4\xd2\xa9\xc6\xb7\xc3\xfb\xb3\xc6\xd3\xeb\xd2\xa9\xc6\xb7\xbf\xe2\xd6\xd0\xb5\xc4\xd2\xa9\xc6\xb7\xc3\xfb\xb3\xc6\xd3\xd0\xd6\xd8\xb8\xb4\xa3\xac\xc7\xeb\xbc\xec\xb2\xe9\xca\xe4\xc8\xeb\xca\xc7\xb7\xf1\xd5\xfd\xc8\xb7\xa1\xa3"));   /* 您输入的药品名称与药品库中的药品名称有重复，请检查输入是否正确。 */
            box.exec();
            m_nameEdit->setFocus();
            return;
        }
    }
    m_fenziliang = m_fenziliangEdit->text().toDouble(&ok);
    if (!ok) {
        box.setText(tr("\xb7\xd6\xd7\xd3\xc1\xbf\xb1\xd8\xd0\xeb\xce\xaa\xca\xb5\xca\xfd!"));   /* 分子量必须为实数! */
        box.exec();
        m_fenziliangEdit->setFocus();
        return;
    }
    if (m_fenziliang <= 0) {
        box.setText(tr("\xb7\xd6\xd7\xd3\xc1\xbf\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda""0!"));   /* 分子量必须大于0! */
        box.exec();
        m_fenziliangEdit->setFocus();
        return;
    }
    m_huahejia = m_huahejiaEdit->text().toInt(&ok);
    if (!ok || m_huahejia < -7 || m_huahejia > 7) {
        box.setText(tr("\xbb\xaf\xba\xcf\xbc\xdb\xb1\xd8\xd0\xeb\xce\xaa-7\xb5\xbd+7\xd5\xfb\xca\xfd!"));   /* 化合价必须为-7到+7整数! */
        box.exec();
        m_huahejiaEdit->setFocus();
        return;
    }
    m_rongjiedu = m_rongjieduEdit->text().toDouble(&ok);
    if (!ok) {
        box.setText(tr("\xc7\xeb\xca\xe4\xc8\xeb\xb4\xcb\xd2\xa9\xc6\xb7\xd4\xda""20\xa1\xe6\xca\xb1\xb5\xc4\xc8\xdc\xbd\xe2\xb6\xc8\xa1\xa3\xc3\xbb\xd3\xd0\xc8\xdc\xbd\xe2\xb6\xc8\xb5\xc4\xd2\xa9\xc6\xb7\xc7\xeb\xca\xe4\xc8\xeb""0\xa1\xa3"));   /* 请输入此药品在20℃时的溶解度。没有溶解度的药品请输入0。 */
        box.exec();
        m_rongjieduEdit->setFocus();
        return;
    }
    m_color = m_colorLabel->getColor();
    m_name = name;
    accept();
}

vlcMeteAmend::vlcMeteAmend(QString title, QString symbol, double fenziliang, int huahejia, double rongjiedu,
                           QColor color, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0), m_fenziliang(fenziliang), m_color(color)
{
    m_name = symbol;
    m_huahejia = huahejia;
    m_rongjiedu = rongjiedu;
    setGeometry(40, 30, 240, 180);
    setCaption(title);
    QLabel* l = new QLabel(tr("\xd2\xa9\xc6\xb7\xc3\xfb\xb3\xc6:"), this);   /* 药品名称: */
    l->setAlignment(AlignRight);
    l->setGeometry(15, 5, 80, 21);
    m_nameEdit = new QLineEdit(this);
    m_nameEdit->setText(symbol);
    m_nameEdit->setGeometry(100, 5, width() - 115, 21);
    m_nameEdit->setDefInputMethods(31, 8);
    m_nameEdit->setMaxLength(32);
    QLabel* l2 = new QLabel(tr("\xcf\xe0\xb6\xd4\xb7\xd6\xd7\xd3\xd6\xca\xc1\xbf:"), this);   /* 相对分子质量: */
    l2->setAlignment(AlignRight);
    l2->setGeometry(15, 31, 80, 21);
    m_fenziliangEdit = new VLMNumLineEdit(fenziliang, this);
    m_fenziliangEdit->setGeometry(100, 31, width() - 115, 21);
    QLabel* l3 = new QLabel(tr("\xbb\xaf\xba\xcf\xbc\xdb:"), this);   /* 化合价: */
    l3->setAlignment(AlignRight);
    l3->setGeometry(15, 57, 80, 21);
    m_huahejiaEdit = new VLMNumLineEdit(huahejia, this);
    m_huahejiaEdit->setGeometry(100, 57, width() - 115, 21);
    QLabel* l4 = new QLabel(tr("20\xa1\xe6\xca\xb1\xc8\xdc\xbd\xe2\xb6\xc8:"), this);   /* 20℃时溶解度: */
    l4->setAlignment(AlignRight);
    l4->setGeometry(15, 83, 80, 21);
    m_rongjieduEdit = new VLMNumLineEdit(rongjiedu, this);
    m_rongjieduEdit->setGeometry(100, 83, width() - 115, 21);
    QLabel* l5 = new QLabel(tr("\xd1\xd5\xc9\xab\xd6\xb5:"), this);   /* 颜色值: */
    l5->setAlignment(AlignRight);
    l5->setGeometry(15, 109, 80, 21);
    m_colorLabel = new vlColorLabel(color, this);
    m_colorLabel->setGeometry(100, 109, (width() - 95) / 4, 21);
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);   /* 确定 */
    m_ok->setGeometry(width() / 4, 135, 30, 20);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(saveData()));
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);   /* 取消 */
    m_cancel->setGeometry(width() / 3 * 2, 135, 30, 20);
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject ()));
}
