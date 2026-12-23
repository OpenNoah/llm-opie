/* vlmcurvewnd.cpp -- VLMCurveWnd, the 变量曲线 window (vendor unit
 * 0x4f2240..0x4f4590); see vlmcurvewnd.h. */

#include "vlmcurvewnd.h"
#include "vlmvarbcurve.h"
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include "vldeps.h"        /* NMSaveFileDialog, vlmLoadPixmap */
#include "vlmmainwindow.h"
#include <qlabel.h>
#include <qfile.h>
#include <qapplication.h>
#include <stdlib.h>        /* getenv */

extern QString VLM_DEFAULT_DIR;

/* The unit's static initialiser: the NK2 picture directory every unit
 * gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

VLMCurveWnd::~VLMCurveWnd()
{
}

void VLMCurveWnd::resizeEvent(QResizeEvent* e)
{
    QWidget::resizeEvent(e);
    int w = e->size().width();
    if (m_title)
        m_title->setFixedWidth(w);
    if (m_closeButton)
        m_closeButton->move(w - 24, 1);
    if (m_saveButton)
        m_saveButton->move(w - 46, 1);
    if (m_curve)
        m_curve->setFixedSize(w, e->size().height() - 26);
}

/* Drags on the title label move the window. The fall-through for other
 * events on the label calls the label's own eventFilter with itself as
 * the watched object (vtable slot 12), as the vendor does. */
bool VLMCurveWnd::eventFilter(QObject* o, QEvent* e)
{
    if (m_title && o == m_title) {
        int t = e->type();
        if (t == QEvent::MouseButtonPress) {
            m_pressPos = ((QMouseEvent*)e)->pos();
            return true;
        } else if (t == QEvent::MouseButtonRelease) {
            if (y() < 0)
                move(x(), 0);
            return true;
        } else if (t == QEvent::MouseMove) {
            move(((QMouseEvent*)e)->x() + x() - m_pressPos.x(),
                 ((QMouseEvent*)e)->y() + y() - m_pressPos.y());
            return true;
        } else {
            return o->eventFilter(o, e);
        }
    }
    return QObject::eventFilter(o, e);
}

/* 保存: ask for a file name and save the curve's pixmap as PNG. The
 * overwrite question is only asked when ".png" had to be appended
 * (vendor quirk kept). */
void VLMCurveWnd::procSaveClicked()
{
    if (g_pMainWindow)
        g_pMainWindow->pause();
    createDefautDir();
    if (!m_pSaveFileDlg) {
        m_pSaveFileDlg = new NMSaveFileDialog(0, 0, true, 0);
        m_pSaveFileDlg->setDir(VLM_DEFAULT_DIR);
    }
    m_pSaveFileDlg->reparent(this, WType_Modal, QPoint(0, 0), false);
    m_pSaveFileDlg->setDir(m_pSaveFileDlg->cd());
    m_pSaveFileDlg->setNameFilter(QString("*.png"));
    m_pSaveFileDlg->changeCaption(tr("\xb1\xa3\xb4\xe6\xcd\xbc\xc6\xac"));   /* 保存图片 */
    m_pSaveFileDlg->setFixedSize(320, 214);
    m_pSaveFileDlg->move(0, 0);
    if (m_pSaveFileDlg->exec(false) == 1) {
        qApp->processEvents();
        QString name = m_pSaveFileDlg->GetSaveFileName();
        if (name.right(4) != ".png") {
            name += QString(".png");
            QFile f(name);
            if (f.exists()) {
                if (NK2MessageBox::information(this, QString(""),
                        tr("\xce\xc4\xbc\xfe\xd2\xd1\xb4\xe6\xd4\xda\xa3\xac\xca\xc7\xb7\xf1\xd2\xaa\xcc\xe6\xbb\xbb\xcf\xd6\xd3\xd0\xce\xc4\xbc\xfe?"),
                                                     /* 文件已存在，是否要替换现有文件? */
                        tr("\xca\xc7"), tr("\xb7\xf1"),   /* 是 / 否 */
                        QString::null, 0, -1)) {
                    m_pSaveFileDlg->reparent(0, WType_Modal, QPoint(0, 0), false);
                    if (g_pMainWindow)
                        g_pMainWindow->play();
                    return;
                }
            }
        }
        m_curve->pixmap().save(name, "PNG");
        NK2MessageBox::message(QString(""),
                               tr("\xb1\xa3\xb4\xe6\xcd\xbc\xc6\xac\xb3\xc9\xb9\xa6"),   /* 保存图片成功 */
                               QString::null);
    }
    m_pSaveFileDlg->reparent(0, WType_Modal, QPoint(0, 0), false);
    if (g_pMainWindow)
        g_pMainWindow->play();
}

void VLMCurveWnd::initTitleWidgets()
{
    m_title = new QLabel(this);
    m_title->setText(tr(" \xb1\xe4\xc1\xbf\xc7\xfa\xcf\xdf"));   /* " 变量曲线" */
    m_title->installEventFilter(this);
    m_title->setFixedHeight(26);
    m_title->move(0, 0);
    QString s("titlebar_bg");
    m_title->setBackgroundPixmap(vlmLoadPixmap(s));

    s = "save";
    m_saveButton = new NK2SkinButton(m_title, vlmLoadPixmap(s), vlmLoadPixmap(s + "_clk"),
                                     vlmLoadPixmap(s + "_gry"), tr("\xb1\xa3\xb4\xe6"));  /* 保存 */
    connect(m_saveButton, SIGNAL(clicked()), this, SLOT(procSaveClicked()));

    s = "close";
    m_closeButton = new NK2SkinButton(m_title, vlmLoadPixmap(s), vlmLoadPixmap(s + "_clk"),
                                      vlmLoadPixmap(s + "_gry"), tr("\xb9\xd8\xb1\xd5")); /* 关闭 */
    connect(m_closeButton, SIGNAL(clicked()), this, SLOT(close()));
}

void VLMCurveWnd::initUI()
{
    setFixedSize(160, 146);
    initTitleWidgets();
    m_curve = new VLMVarbCurve(this, 0);
    m_curve->move(0, 26);
}

VLMCurveWnd::VLMCurveWnd(QWidget* parent, const char* name)
    : QWidget(parent, name, 0)
{
    m_saveButton = 0;
    m_closeButton = 0;
    m_title = 0;
    m_curve = 0;
    initUI();
}
