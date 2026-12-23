/* vlmcoordscalesetupdlg.cpp: VLMCoordScaleSetupDlg: asks for the scale of a new experiment (vendor 0x5bfd20..0x5c2310). */

#include "vlmcoordscalesetupdlg.h"
#include "nk2messagebox.h"
#include "vllineedit.h"
#include <qfont.h>
#include <qfontmetrics.h>
#include <qpainter.h>
#include <qpen.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include "vlmkernel.h"
#include "vlmdraw.h"

static QString s_txtDistance = "\xcf\xe0\xb5\xb1\xd3\xda\xd5\xe6\xca\xb5\xbe\xe0\xc0\xeb:";   /* 相当于真实距离: */
static QString s_txtHint = "\xcc\xe1\xca\xbe\xa3\xba\xd4\xda\xd7\xf6\xc6\xbd\xc5\xd7\xd4\xcb\xb6\xaf\xca\xb1\xa3\xac\xc9\xe8\xd6\xc3\xb3\xc9""10\xb1\xc8\xbd\xcf\xba\xcf\xca\xca";   /* 提示：在做平抛运动时，设置成10比较合适 */
static QString s_txtLargeScale = "\xd4\xda\xb4\xf3\xb3\xdf\xb6\xc8\xa3\xac\xc8\xe7\xb5\xd8\xc7\xf2\xce\xc0\xd0\xc7\xd6\xd0\xa3\xac""1e7\xb1\xc8\xbd\xcf\xba\xcf\xca\xca";   /* 在大尺度，如地球卫星中，1e7比较合适 */
static QString s_txtSmallScale = "\xd4\xda\xd0\xa1\xb3\xdf\xb6\xc8\xa3\xac\xc8\xe7\xd4\xad\xd7\xd3\xc4\xa3\xd0\xcd\xd6\xd0\xa3\xac""1e-8\xb1\xc8\xbd\xcf\xba\xcf\xca\xca";   /* 在小尺度，如原子模型中，1e-8比较合适 */
static QString s_txtChoose = "\xc7\xeb\xb8\xf9\xbe\xdd\xbe\xdf\xcc\xe5\xca\xb5\xd1\xe9\xb3\xa1\xbe\xb0\xb5\xc4\xb4\xf3\xd0\xa1\xd1\xa1\xd4\xf1\xca\xca\xb5\xb1\xb5\xc4\xb1\xc8\xc0\xfd\xa1\xa3";   /* 请根据具体实验场景的大小选择适当的比例。 */

double VLMCoordScaleSetupDlg::scale()
{
    return m_d240;
}

void VLMCoordScaleSetupDlg::callInput()
{
}

VLMCoordScaleSetupDlg::~VLMCoordScaleSetupDlg()
{
    if (m_button268) {
        delete m_button268;
        m_button268 = 0;
    }
    if (m_edit264) {
        delete m_edit264;
        m_edit264 = 0;
    }
}

bool VLMCoordScaleSetupDlg::IsNumeric(QString& s)
{
    QString str = s;
    if (str.length() == 0)
        return false;
    for (int i = 0; i < (int)str.length(); i++) {
        if (!((str.at(i) >= '0' && str.at(i) <= '9') || str.at(i) == '.' || str.at(i) == 'e' || str.at(i) == 'E' || str.at(i) == '-'))
            return false;
        if (i == 0) {
            if (str.at(0) == '-' && str.length() == 1)
                return false;
            if (str.at(0) == 'e' || str.at(0) == 'E')
                return false;
        } else if (str.at(i) == 'e' || str.at(i) == 'E') {
            if (str.at(i + 1) == '-' && str.at(str.length() - 1) == '-')
                return false;
        }
    }
    return true;
}

void VLMCoordScaleSetupDlg::checkInput()
{
    QString s = m_edit264->text();
    bool num = IsNumeric(s);
    bool ok = false;
    double d;
    if (num)
        d = s.toDouble(&ok);
    if (!num || !ok) {
        NK2MessageBox::warning(this, "", tr("\xc7\xeb\xcc\xee\xc8\xeb\xd2\xbb\xb8\xf6\xd3\xd0\xd0\xa7\xb5\xc4\xca\xb5\xca\xfd\xa3\xa1"));   /* 请填入一个有效的实数！ */
        m_edit264->setFocus();
        return;
    }
    if (d <= 0) {
        NK2MessageBox::warning(this, "", tr("\xc7\xeb\xcc\xee\xc8\xeb\xd2\xbb\xb8\xf6\xb4\xf3\xd3\xda""0\xb5\xc4\xca\xb5\xca\xfd\xa3\xa1"));   /* 请填入一个大于0的实数！ */
        m_edit264->setFocus();
        return;
    }
    m_d240 = d;
    accept();
}

void VLMCoordScaleSetupDlg::akeyPressed(QKeyEvent* e)
{
    if (e != 0 && e->key() == Key_Enter)
        checkInput();
}

void VLMCoordScaleSetupDlg::initUI()
{
    setCaption(tr("\xd7\xf8\xb1\xea\xb1\xc8\xc0\xfd\xc9\xe8\xd6\xc3"));   /* 坐标比例设置 */
    setFixedSize(320, 214);
    move(0, 0);
    QPixmap pm(320, 240);
    pm.fill(this, 0, 0);
    QPainter p(&pm);
    QFont f = p.font();
    f.setPointSize(12);
    p.setFont(f);
    QPen pen = p.pen();
    QFontMetrics fm(f);
    int h = fm.height();
    int d = h / 3;
    int dy = h + d;
    int x = 12;
    int y = 20;
    p.drawText(x, y, tr("\xc7\xeb\xce\xaa\xd0\xc2\xb5\xc4\xca\xb5\xd1\xe9\xc9\xe8\xd6\xc3\xc7\xa1\xb5\xb1\xb5\xc4\xd7\xf8\xb1\xea\xb1\xc8\xc0\xfd:"));   /* 请为新的实验设置恰当的坐标比例: */
    y += h / 2;
    p.drawLine(0, y, 320, y);
    y += dy;
    p.drawText(x, y, tr("\xc6\xc1\xc4\xbb\xbe\xe0\xc0\xeb:"));   /* 屏幕距离: */
    int w = fm.width(tr(s_txtDistance.latin1()));
    p.setPen(red);
    p.drawLine(x + w, y - d, x + w + 30, y - d);
    p.drawLine(x + w, y - d, x + w, y - d - h / 2);
    p.drawLine(x + w + 30, y - d, x + w + 30, y - d - h / 2);
    p.setPen(pen);
    y += dy;
    QString s = "            ";
    p.drawText(x, y, tr(s_txtDistance.latin1()) + s + tr("(\xc3\xd7)"));   /* (米) */
    int y1 = y - dy;
    int w1 = fm.width(s);
    y += h / 2;
    p.drawLine(0, y, 320, y);
    y += dy;
    p.setPen(blue);
    p.drawText(x, y, tr(s_txtHint.latin1()));
    int w2 = fm.width("     ");
    y += dy;
    p.drawText(x + w2, y, tr(s_txtLargeScale.latin1()));
    y += dy;
    p.drawText(x + w2, y, tr(s_txtSmallScale.latin1()));
    y += dy;
    p.drawText(x, y, tr(s_txtChoose.latin1()));
    p.setPen(pen);
    y += h / 2;
    p.drawLine(0, y, 320, y);
    p.end();
    setBackgroundPixmap(pm);
    m_button268 = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);   /* 确定 */
    connect(m_button268, SIGNAL(clicked()), this, SLOT(checkInput()));
    m_button268->move(100, y + h / 2);
    m_edit264 = new VLLineEdit(QString::number(10), this);
    m_edit264->setGeometry(x + w, y1, w1, h + h / 2);
    m_edit264->setFocus();
    connect(m_edit264, SIGNAL(keyPressed(QKeyEvent *)), this, SLOT(akeyPressed(QKeyEvent *)));
}

VLMCoordScaleSetupDlg::VLMCoordScaleSetupDlg(QWidget* parent)
    : NK2Dialog(parent, "CoordScaleSetup", true, true)
{
    m_d240 = 10;
    initUI();
}
