#include "regwindow.h"
#include "noone.h"
#include "readzip.h"
#include "reghelpwindow.h"
#include "reginputedit.h"
#include "regmsgwindow.h"
extern "C" {
#include "tqcrypt.h"
}

#include <stdio.h>
#include <string.h>

#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <qaccel.h>
#include <qhbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpushbutton.h>

static const char PNG_FILE[] = "/src/photo/body/9845$#32.png";    /* 512 bytes, holds the keys */
static const char DATA_FILE[] = "/topic.math/data";

static int s_dataOffset;                /* of the questions, in the pack */

CRegWindow::CRegWindow(CReadZip *zip, const char *id, bool must, QWidget *parent, const char *name)
    : NMQWidget(parent, name, WType_TopLevel | WStyle_Dialog, TRUE), m_must(must), m_id(id), m_zip(zip)
{
    setCaption(tr("请输入激活码"));
    QFont f = font();
    f.setPointSize(12);
    setFont(f);
    clearWFlags(WStyle_Minimize);
    QVBoxLayout *layout = new QVBoxLayout(this);
    QLabel *label = new QLabel(tr(" 本试题包ID为: ") + id, this);
    f.setPointSize(16);
    label->setFont(f);
    label->setFixedHeight(30);
    label->setAlignment(AlignLeft | AlignBottom);
    QHBox *box = new QHBox(this);
    f.setPointSize(16);
    box->setFont(f);
    box->setFixedHeight(50);
    QHBox *buttons = new QHBox(this);
    buttons->setFixedHeight(30);
    layout->addWidget(label);
    layout->addWidget(box);
    layout->addWidget(buttons);
    layout->addStretch(10);

    new QLabel(tr(" "), box);
    m_edit1 = new CRegInputEdit(box);
    m_edit1->setFixedWidth(65);
    new QLabel(tr("－"), box);
    m_edit2 = new CRegInputEdit(box, m_edit1);
    m_edit2->setFixedWidth(65);
    new QLabel(tr("－"), box);
    m_edit3 = new CRegInputEdit(box, m_edit2);
    m_edit3->setFixedWidth(65);
    new QLabel(tr("－"), box);
    m_edit4 = new CRegInputEdit(box, m_edit3);
    m_edit4->setFixedWidth(65);
    new QLabel(tr(" "), box);
    m_edit1->setNext(m_edit2);
    m_edit2->setNext(m_edit3);
    m_edit3->setNext(m_edit4);
    m_edit1->setDefInputMethods(1, 1);
    m_edit2->setDefInputMethods(1, 1);
    m_edit3->setDefInputMethods(1, 1);
    m_edit4->setDefInputMethods(1, 1);

    QPushButton *ok = new QPushButton(tr("确 认"), buttons);
    ok->setFixedSize(60, 24);
    QPushButton *cancel = new QPushButton(tr("以后再说"), buttons);
    cancel->setFixedSize(60, 24);
    if (m_must) {
        cancel->hide();
        setName("libnoone_regwindow_must");
    } else {
        setName("libnoone_regwindow_nor");
    }
    QPushButton *help = new QPushButton(tr("获取激活码"), buttons);
    help->setFixedSize(80, 24);
    connect(ok, SIGNAL(clicked()), this, SLOT(slot_ok()));
    connect(cancel, SIGNAL(clicked()), this, SLOT(close()));
    connect(help, SIGNAL(clicked()), this, SLOT(help()));
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Enter), this, SLOT(slot_ok()));
    accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Escape), this, SLOT(close()));
    ok->setFocusPolicy(NoFocus);
    cancel->setFocusPolicy(NoFocus);
    m_edit1->setFocus();
    m_loop = FALSE;
    m_ok = FALSE;
}

/* TQReadFunc. Vendor bug: the end of the pack is checked without s_dataOffset. */
int noahReadDiy(void *ctx, unsigned long offset, unsigned long len, unsigned char *buf, unsigned long *got);

void CRegWindow::slot_ok()
{
    int offset, size;
    if (m_zip->search_file(PNG_FILE, &offset, &size)) {
        CRegMsgWindow msg(tr("试题包异常，无法激活"), this);
        msg.show();
        msg.exec();
        return;
    }
    if (size != 512) {
        CRegMsgWindow msg(tr("试题包异常，无法激活"), this);
        msg.show();
        msg.exec();
        return;
    }
    int dataOffset, dataSize;
    if (m_zip->search_file(DATA_FILE, &dataOffset, &dataSize)) {
        CRegMsgWindow msg(tr("试题包异常，无法激活"), this);
        msg.show();
        msg.exec();
        return;
    }
    char code[20];
    strncpy(code, m_edit1->text().latin1(), 4);
    strncpy(code + 4, m_edit2->text().latin1(), 4);
    strncpy(code + 8, m_edit3->text().latin1(), 4);
    strncpy(code + 12, m_edit4->text().latin1(), 4);
    code[16] = 0;
    FILE *f = fopen(m_zip->zipFileName(), "rb");
    if (f) {
        unsigned char png[512];
        fseek(f, offset, SEEK_SET);
        fread(png, 1, size, f);
        s_dataOffset = dataOffset;
        int ret = checkForSetup(m_id, gs_reg_sSN, code, png, noahReadDiy, f, dataSize);
        fclose(f);
        if (ret == 0) {
            CRegMsgWindow msg(tr("感谢您激活本试题包"), this);
            msg.show();
            msg.exec();
            m_ok = TRUE;
            close();
        } else {
            printf("checkForSetup return error: %d\n", ret);
            CRegMsgWindow msg(tr("激活码无效，激活失败"), this);
            msg.show();
            msg.exec();
        }
    } else {
        CRegMsgWindow msg(tr("试题包异常，无法激活"), this);
        msg.show();
        msg.exec();
    }
}

int noahReadDiy(void *ctx, unsigned long offset, unsigned long len, unsigned char *buf, unsigned long *got)
{
    FILE *f = (FILE *)ctx;
    fseek(f, 0, SEEK_END);
    unsigned long end = ftell(f);
    if (offset > end)
        return 0;
    if (offset + len > end)
        *got = end - offset;
    else
        *got = len;
    fseek(f, offset + s_dataOffset, SEEK_SET);
    fread(buf, *got, 1, f);
    return 1;
}

void CRegWindow::closeEvent(QCloseEvent *e)
{
    if (m_loop)
        qApp->exit_loop();
    Global::hideInputMethod();
    QWidget::closeEvent(e);
}

void CRegWindow::exec()
{
    m_loop = TRUE;
    qApp->enter_loop();
}

void CRegWindow::help()
{
    RegCHelpWindow::help(m_zip, this, "reghelpwindow");
}

bool CRegWindow::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate)
        QPEApplication::setInputMethods(this, 1);
#ifdef __mips__
    QWidget::event(e);          /* vendor bug: the return is missing; it works because this is the last call */
#else
    return QWidget::event(e);
#endif
}
