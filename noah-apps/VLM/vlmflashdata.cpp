/* vlmflashdata.cpp: VLMFlashData: 闪照实验数据, the window with the times and positions that the strobe
 * picture recorded (vendor 0x502fd0..0x504e00). */

#include <qpe/noahrootfs.h>
#include "vlmflashdata.h"
#include "nk2messagebox.h"
#include "nk2multlineedit.h"
#include "vldeps.h"
#include <qapplication.h>
#include <qpe/global.h>
#include <qfile.h>
#include <qlabel.h>
#include <qpainter.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include <stdio.h>
#include <string.h>
#include "vlmkernel.h"
#include "vlmdraw.h"

extern NMSaveFileDialog* m_pSaveFileDlg;
extern QString VLM_DEFAULT_DIR;

/* The strobe data, written by draw_flash. */
QString g_strFlashData = "";

/* The text of an older version of initUI(). Nothing uses it (vendor
 * leftover, 0x6de698). */
static QString s_oldInitUI =
    "void VLMFlashData::initUI()\n"
    "{\n"
    "    setCaption(tr( ));\n"
    "\n"
    "    m_pLabel = new QLabel(tr( ), this);\n"
    "    m_pMemo = new QMultiLineEdit(this);\n"
    "    m_pbtnSave = new QPushButton(tr( ), this);\n"
    "    m_pbtnOK = new QPushButton(tr( ), this);\n"
    "\n"
    "    m_pLabel->move(10, 2);\n"
    "    m_pMemo->setGeometry(2,26, 316, 150);\n"
    "    m_pMemo->setReadOnly(TRUE);\n"
    "    m_pMemo->setWordWrap(QMultiLineEdit::WidgetWidth);\n"
    "    m_pMemo->setText(connect( m_pbtnSave, SIGNAL( clicked () ), this, SLOT( saveData () ) ););\n"
    "\n"
    "    m_pbtnSave->setGeometry (160,188,60,24);\n"
    "    connect( m_pbtnSave, SIGNAL( clicked () ), this, SLOT( saveData () ) );\n"
    "\n"
    "    m_pbtnOK->setGeometry (240,188,60,24);\n"
    "    connect( m_pbtnOK, SIGNAL( clicked () ), this, SLOT( accept() ) );\n"
    "}";

void VLMFlashData::paintEvent(QPaintEvent* e)
{
    NK2Dialog::paintEvent(e);
    QPainter p(this);
    p.setPen(blue);
    QRect r;
    r.setX(m_pMemo->x() - 1);
    r.setY(m_pMemo->y() - 1);
    r.setWidth(m_pMemo->width() + 2);
    r.setHeight(m_pMemo->height() + 2);
    p.drawRect(r);
}

VLMFlashData::~VLMFlashData()
{
    if (m_pLabel) {
        delete m_pLabel;
        m_pLabel = 0;
    }
    if (m_pMemo) {
        delete m_pMemo;
        m_pMemo = 0;
    }
    if (m_pbtnSave) {
        delete m_pbtnSave;
        m_pbtnSave = 0;
    }
    if (m_pbtnOK) {
        delete m_pbtnOK;
        m_pbtnOK = 0;
    }
}

void VLMFlashData::initUI()
{
    setCaption(tr("\xca\xb5\xd1\xe9\xc9\xc1\xd5\xd5\xca\xfd\xbe\xdd\xca\xe4\xb3\xf6"));   /* 实验闪照数据输出 */
    setFixedSize(320, 214);
    move(0, 0);

    m_pLabel = new QLabel(tr("\xc9\xc1\xd5\xd5\xca\xb1\xbf\xcc\xca\xfd\xbe\xdd\xa3\xba"), this);   /* 闪照时刻数据： */
    m_pMemo = new NK2MultiLineEdit(this);
    m_pbtnSave = new QPushButton(tr("\xc1\xed\xb4\xe6\xce\xaa"), this);   /* 另存为 */
    m_pbtnOK = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);   /* 确定 */

    m_pLabel->move(10, 1);
    m_pMemo->setGeometry(2, 34, 316, 152);
    m_pMemo->setReadOnly(true);
    m_pMemo->setWordWrap(QMultiLineEdit::WidgetWidth);
    m_pMemo->setText(g_strFlashData);

    m_pbtnSave->setGeometry(160, 188, 60, 24);
    connect(m_pbtnSave, SIGNAL(clicked ()), this, SLOT(saveData ()));

    m_pbtnOK->setGeometry(240, 188, 60, 24);
    connect(m_pbtnOK, SIGNAL(clicked ()), this, SLOT(accept()));
}

VLMFlashData::VLMFlashData(QWidget* parent)
    : NK2Dialog(parent, "VLMFlashData", true, true)
{
    initUI();
}

bool VLMFlashData::save(const char* name)
{
    FILE* fp = fopen(NOAH_PATH_C( name ), "wb");
    if (fp == 0)
        return false;
    QCString s = QTextCodec::codecForName("GBK")->fromUnicode(m_pMemo->text());
    fwrite(s.data(), 1, strlen(s), fp);
    fclose(fp);
    return true;
}

void VLMFlashData::saveData()
{
    qDebug("procSave");
    if (!m_pSaveFileDlg) {
        m_pSaveFileDlg = new NMSaveFileDialog(0, 0, true, 0);
        m_pSaveFileDlg->setDir(VLM_DEFAULT_DIR);
    }
    m_pSaveFileDlg->reparent(this, WType_Modal, QPoint(0, 0), false);
    m_pSaveFileDlg->setDir(m_pSaveFileDlg->cd());
    m_pSaveFileDlg->setNameFilter("*.txt;*.TXT");
    m_pSaveFileDlg->changeCaption(tr("\xb1\xa3\xb4\xe6\xc9\xc1\xd5\xd5\xca\xfd\xbe\xdd"));   /* 保存闪照数据 */
    m_pSaveFileDlg->setFixedSize(320, 214);
    m_pSaveFileDlg->move(0, 0);
    if (m_pSaveFileDlg->exec(false) == 1) {
        Global::hideInputMethod();
        qApp->processEvents();
        QString name = m_pSaveFileDlg->GetSaveFileName();
        if (name.right(4).lower() != ".txt") {
            name += ".txt";
            QFile f(name);
            if (f.exists()) {
                if (NK2MessageBox::information(this, "", tr("\xce\xc4\xbc\xfe\xd2\xd1\xb4\xe6\xd4\xda\xa3\xac\xca\xc7\xb7\xf1\xd2\xaa\xcc\xe6\xbb\xbb\xcf\xd6\xd3\xd0\xce\xc4\xbc\xfe?"),   /* 文件已存在，是否要替换现有文件? */
                                               tr("\xca\xc7"), tr("\xb7\xf1")) != 0) {   /* 是 / 否 */
                    m_pSaveFileDlg->reparent(0, WType_Modal, QPoint(0, 0), false);
                    return;
                }
            }
        }
        if (save(QTextCodec::codecForName("GBK")->fromUnicode(name)))
            NK2MessageBox::information(this, "", tr("\xb1\xa3\xb4\xe6\xb3\xc9\xb9\xa6"));   /* 保存成功 */
        else
            NK2MessageBox::warning(this, "", tr("\xb1\xa3\xb4\xe6\xca\xa7\xb0\xdc"));   /* 保存失败 */
    }
    m_pSaveFileDlg->reparent(0, WType_Modal, QPoint(0, 0), false);
}
