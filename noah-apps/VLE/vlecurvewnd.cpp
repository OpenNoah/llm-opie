/* VLECurveWnd. Reconstructed from the vendor VLE (TU
 * 0x4B99A0..0x4BC978); see vlecurvewnd.h and np1501 notes 16 §56.
 * Checked against the disassembly only; nothing in the gate run opens
 * it. */

#include "vlecurvewnd.h"
#include "vlevarbcurve.h"
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include "vldeps.h"        /* NMSaveFileDialog, vleLoadPixmap */
#include "vlemainwindow.h"
#include <qlabel.h>
#include <qfile.h>
#include <qapplication.h>
#include <stdlib.h>        /* getenv */

extern QString VLE_DEFAULT_DIR;

/* The TU's static initialiser: the nk2public picture directory, unused
 * here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLECurveWnd::procStopClicked()
{
    m_recButton->setEnabled(true);
    m_stopButton->setEnabled(false);
    m_recording = false;
    m_curve->procStopClicked();
}

void VLECurveWnd::procRecClicked()
{
    m_recButton->setEnabled(false);
    m_stopButton->setEnabled(true);
    m_recording = true;
    m_curve->procRecClicked();
}

VLECurveWnd::~VLECurveWnd()
{
}

void VLECurveWnd::resizeEvent(QResizeEvent* e)
{
    QWidget::resizeEvent(e);
    int w = e->size().width();
    if (m_title)
        m_title->setFixedWidth(w);
    if (m_closeButton)
        m_closeButton->move(w - 24, 1);
    if (m_saveButton)
        m_saveButton->move(w - 46, 1);
    if (m_stopButton)
        m_stopButton->move(w - 68, 1);
    if (m_recButton)
        m_recButton->move(w - 90, 1);
    if (m_curve)
        m_curve->setFixedSize(w, e->size().height() - 26);
}

/* Drags on the title label move the window. The fall-through for other
 * events on the label calls the label's own eventFilter with itself as
 * the watched object (vtable slot 12), as the vendor does. */
bool VLECurveWnd::eventFilter(QObject* o, QEvent* e)
{
    if (m_title && o == m_title) {
        int t = e->type();
        if (t == QEvent::MouseButtonPress) {
            QPoint p = ((QMouseEvent*)e)->pos();
            m_pressX = p.x();
            m_pressY = p.y();
            return true;
        } else if (t == QEvent::MouseButtonRelease) {
            if (y() < 0)
                move(x(), 0);
            return true;
        } else if (t == QEvent::MouseMove) {
            move(((QMouseEvent*)e)->x() + x() - m_pressX,
                 ((QMouseEvent*)e)->y() + y() - m_pressY);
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
void VLECurveWnd::procSaveClicked()
{
    if (g_pMainWindow)
        g_pMainWindow->stop();
    createDefautDir();
    if (!m_pSaveFileDlg) {
        m_pSaveFileDlg = new NMSaveFileDialog(0, 0, true, 0);
        m_pSaveFileDlg->setDir(VLE_DEFAULT_DIR);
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
                        g_pMainWindow->run();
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
        g_pMainWindow->run();
}

void VLECurveWnd::initTitleWidgets()
{
    m_title = new QLabel(this);
    m_title->setText(tr(" \xb1\xe4\xc1\xbf\xc7\xfa\xcf\xdf"));   /* " 变量曲线" */
    m_title->installEventFilter(this);
    m_title->setFixedHeight(26);
    m_title->move(0, 0);
    QString s("titlebar_bg");
    m_title->setBackgroundPixmap(vleLoadPixmap(s));

    s = "CurveRec";
    m_recButton = new NK2SkinButton(m_title, vleLoadPixmap(s), vleLoadPixmap(s + "_clk"),
                                    vleLoadPixmap(s + "_gry"), tr("\xbc\xc7\xc2\xbc"));   /* 记录 */
    connect(m_recButton, SIGNAL(clicked()), this, SLOT(procRecClicked()));

    s = "CurveStop";
    m_stopButton = new NK2SkinButton(m_title, vleLoadPixmap(s), vleLoadPixmap(s + "_clk"),
                                     vleLoadPixmap(s + "_gry"), tr("\xcd\xa3\xd6\xb9"));  /* 停止 */
    connect(m_stopButton, SIGNAL(clicked()), this, SLOT(procStopClicked()));
    m_stopButton->setEnabled(false);

    s = "save";
    m_saveButton = new NK2SkinButton(m_title, vleLoadPixmap(s), vleLoadPixmap(s + "_clk"),
                                     vleLoadPixmap(s + "_gry"), tr("\xb1\xa3\xb4\xe6"));  /* 保存 */
    connect(m_saveButton, SIGNAL(clicked()), this, SLOT(procSaveClicked()));

    s = "close";
    m_closeButton = new NK2SkinButton(m_title, vleLoadPixmap(s), vleLoadPixmap(s + "_clk"),
                                      vleLoadPixmap(s + "_gry"), tr("\xb9\xd8\xb1\xd5")); /* 关闭 */
    connect(m_closeButton, SIGNAL(clicked()), this, SLOT(procStopClicked()));
    connect(m_closeButton, SIGNAL(clicked()), this, SLOT(close()));
}

void VLECurveWnd::initUI()
{
    setFixedSize(160, 146);
    m_curve = new VLEVarbCurve(this, 0);
    m_curve->move(0, 26);
    initTitleWidgets();
}

VLECurveWnd::VLECurveWnd(QWidget* parent, const char* name)
    : QWidget(parent, name, 0)
{
    m_pressX = 0;
    m_pressY = 0;
    m_recButton = 0;
    m_stopButton = 0;
    m_saveButton = 0;
    m_closeButton = 0;
    m_title = 0;
    m_curve = 0;
    m_recording = false;
    initUI();
}

#include "vlecurvewnd.moc"
