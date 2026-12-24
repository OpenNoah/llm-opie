/* vlmprogramwnd.cpp -- VLMProgramWnd, the 程序编辑器 (vendor unit
 * 0x4720b0..0x474db0); see vlmprogramwnd.h. */

#include "vlmprogramwnd.h"
#include "vlmkernel.h"       /* myallcx, maincx */
#include "vldeps.h"          /* vlmLoadPixmap */
#include "vlmvariantwnd.h"   /* VLMVariantWnd::select */
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include <qtextcodec.h>
#include <qcombobox.h>
#include <qgroupbox.h>
#include <qmultilineedit.h>
#include <qpushbutton.h>
#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include <string.h>

/* The text procSentenceSelected
 * inserts (entry 0 is never used) and the three combo lists; each list
 * starts with its heading and ends with a null pointer. GBK. */
static const char* const s_btnIcons[] = { "add" };
static const char* const s_btnTips[] = {
    "\xb2\xe5\xc8\xeb\xb1\xe4\xc1\xbf",   /* 插入变量 */
};
static const char* const s_sentenceText[] = {
    "",
    "\xc5\xd0\xb6\xcf" "1:\xc8\xe7\xb9\xfb(    )\xd4\xf2\xd6\xb4\xd0\xd0\n\n"
    "\xbd\xe1\xca\xf8\xc5\xd0\xb6\xcf" "1\n",        /* 判断1:如果(    )则执行 … 结束判断1 */
    "\xd1\xad\xbb\xb7" "1:\xb5\xb1(     )\xb3\xc9\xc1\xa2\n\n"
    "\xbd\xe1\xca\xf8\xd1\xad\xbb\xb7" "1\n",        /* 循环1:当(     )成立 … 结束循环1 */
    0
};
static const char* const s_mathItems[] = {
    "\xca\xfd\xd1\xa7\xba\xaf\xca\xfd",             /* 数学函数 */
    "cos()", "arccos()", "sin()", "arcsin()", "tan()", "arctan()",
    "exp()", "fabs()", "log()", "log10()", "sqrt()", "pow(,)",
    "signum()", "random()",
    0
};
static const char* const s_innerItems[] = {
    "\xb9\xa6\xc4\xdc\xba\xaf\xca\xfd",             /* 功能函数 */
    "\xd4\xcb\xd0\xd0\n",   /* 运行\n */
    "\xbc\xcc\xd0\xf8\xd4\xcb\xd0\xd0\n",   /* 继续运行\n */
    "\xd4\xdd\xcd\xa3\n",   /* 暂停\n */
    "\xcd\xa3\xd6\xb9\n",   /* 停止\n */
    "\xcd\xcb\xb3\xf6\n",   /* 退出\n */
    0
};
static const char* const s_sentenceItems[] = {
    "\xb3\xa3\xb9\xe6\xbe\xe4\xd0\xcd",             /* 常规句型 */
    "\xc5\xd0\xb6\xcf\xd3\xef\xbe\xe4",             /* 判断语句 */
    "\xd1\xad\xbb\xb7\xd3\xef\xbe\xe4",             /* 循环语句 */
    0
};

void VLMProgramWnd::procTextChanged()
{
    m_modified = 1;
}

void VLMProgramWnd::resizeEvent(QResizeEvent* e)
{
    NK2Dialog::resizeEvent(e);
}

void VLMProgramWnd::loadData()
{
    m_edit->clear();
    for (int i = 0; i < myallcx.c[m_prog].n; i++)
        m_edit->insertLine(myallcx.c[m_prog].line[i], -1);
    m_modified = 0;
}

void VLMProgramWnd::procTitleButtonClicked()
{
    qDebug("%s", "procTitleButtonClicked");
    static void (VLMProgramWnd::* const fn[1])() = {
        &VLMProgramWnd::procAddClicked,
    };
    for (int i = 0; i < 1; i++) {
        if (sender() == (QObject*)m_buttons[i]) {
            (this->*fn[i])();
            return;
        }
    }
}

void VLMProgramWnd::procCancelClicked()
{
    qDebug("%s", "procCancelClicked");
    Global::hideInputMethod();
    m_modified = 0;
    reject();
}

void VLMProgramWnd::procAddClicked()
{
    qDebug("%s", "procAddClicked");
    bl* b;
    if (VLMVariantWnd::select(&b, this) && b)
        m_edit->insert(b->name);
}

VLMProgramWnd::~VLMProgramWnd()
{
    for (int i = 0; i < 1; i++) {
        if (m_buttons[i]) {
            delete m_buttons[i];
            m_buttons[i] = 0;
        }
    }
}

void VLMProgramWnd::procSentenceSelected(int i)
{
    if (i == 0)
        return;
    m_edit->insert(tr(s_sentenceText[i]));
    m_sentenceCombo->setCurrentItem(0);
}

void VLMProgramWnd::procInnerSelected(int i)
{
    if (i == 0)
        return;
    m_edit->insert(m_innerCombo->text(i));
    m_innerCombo->setCurrentItem(0);
}

void VLMProgramWnd::procMathSelected(int i)
{
    if (i == 0)
        return;
    m_edit->insert(m_mathCombo->text(i));
    m_mathCombo->setCurrentItem(0);
}

void VLMProgramWnd::saveData()
{
    int n = m_edit->numLines();
#ifdef NOAH_HOST_PORT
    if (n > 500)
        n = 500;
#endif
    for (int i = 0; i < n; i++) {
        myallcx.c[m_prog].line[i] = m_edit->textLine(i);
        /* program 0 also runs from its GBK copy */
        if (m_prog == 0)
#ifdef NOAH_HOST_PORT
            qstrncpy(maincx[i], QTextCodec::codecForName("GBK")->fromUnicode(myallcx.c[m_prog].line[i]), VL_LINE_BYTES);
#else
            strcpy(maincx[i], QTextCodec::codecForName("GBK")->fromUnicode(myallcx.c[m_prog].line[i]));
#endif
    }
    myallcx.c[m_prog].n = n;
}

void VLMProgramWnd::closeEvent(QCloseEvent* e)
{
    Global::hideInputMethod();
    if (m_modified) {
        int r = NK2MessageBox::information(this, "",
            tr("\xd0\xc5\xcf\xa2\xd2\xd1\xb8\xc4\xa3\xac\xca\xc7\xb7\xf1\xb1\xa3\xb4\xe6\xd0\xc5\xcf\xa2?"),
                                         /* 信息已改，是否保存信息? */
            tr("\xca\xc7"), tr("\xb7\xf1"), tr("\xc8\xa1\xcf\xfb"),   /* 是 否 取消 */
            0, -1);
        if (r == 0)
            saveData();
        else if (r != 1)
            return;
    }
    NK2Dialog::closeEvent(e);
}

void VLMProgramWnd::procOkClicked()
{
    qDebug("%s", "procOkClicked");
    Global::hideInputMethod();
    saveData();
    m_modified = 0;
    accept();
}

void VLMProgramWnd::initUI()
{
    QString cap = tr("\xb3\xcc\xd0\xf2\xb1\xe0\xbc\xad\xc6\xf7");   /* 程序编辑器 */
    m_modified = 0;
    if (m_line != -1)
        cap += tr("-\xb5\xda%1\xd0\xd0\xd3\xd0\xce\xf3").arg(m_line + 1);  /* -第%1行有误 */
    else if (m_prog != 0) {
        if (m_prog > 0)
            cap += tr("-\xb6\xaf\xcc\xac\xb1\xea\xc7\xa9\xb5\xe3\xbb\xf7\xca\xc2\xbc\xfe");   /* -动态标签点击事件 */
    } else
        cap += tr("-\xcf\xb5\xcd\xb3\xca\xb1\xd6\xd3\xca\xc2\xbc\xfe");   /* -系统时钟事件 */
    setCaption(cap);
    setFixedSize(320, 214);
    move(0, 0);
    initTitleWidgets();

    m_mathCombo = new QComboBox(this);
    m_mathCombo->setGeometry(239, 2, 80, 20);
    for (const char* const* p = s_mathItems; ; p++) {
        const char* item = *p;
        if (0 == tr(item))
            break;
        m_mathCombo->insertItem(tr(item));
    }
    connect(m_mathCombo, SIGNAL(activated(int)), this, SLOT(procMathSelected(int)));

    m_innerCombo = new QComboBox(this);
    m_innerCombo->setGeometry(239, 26, 80, 20);
    for (const char* const* p = s_innerItems; ; p++) {
        const char* item = *p;
        if (0 == tr(item))
            break;
        m_innerCombo->insertItem(tr(item));
    }
    connect(m_innerCombo, SIGNAL(activated(int)), this, SLOT(procInnerSelected(int)));

    m_sentenceCombo = new QComboBox(this);
    m_sentenceCombo->setGeometry(239, 50, 80, 20);
    for (const char* const* p = s_sentenceItems; ; p++) {
        const char* item = *p;
        if (0 == tr(item))
            break;
        m_sentenceCombo->insertItem(tr(item));
    }
    connect(m_sentenceCombo, SIGNAL(activated(int)), this, SLOT(procSentenceSelected(int)));

    m_group = new QGroupBox(this);
    m_group->setGeometry(2, 0, 235, 90);
    m_edit = new QMultiLineEdit(m_group);
    m_edit->setGeometry(2, 2, m_group->width() - 4, m_group->height() - 4);
    m_edit->setFocus();
    m_edit->setFrameStyle(QFrame::NoFrame);
    connect(m_edit, SIGNAL(textChanged()), this, SLOT(procTextChanged()));
    m_edit->setDefInputMethods(29, 16);
    QPEApplication::setInputMethodHint(this, (QPEApplication::InputMethodHint)2);

    m_okButton = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);     /* 确定 */
    m_okButton->setGeometry(80, 135, 50, 22);
    connect(m_okButton, SIGNAL(clicked()), this, SLOT(procOkClicked()));
    m_cancelButton = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this); /* 取消 */
    m_cancelButton->setGeometry(160, 135, 50, 22);
    connect(m_cancelButton, SIGNAL(clicked()), this, SLOT(procCancelClicked()));
}

VLMProgramWnd::VLMProgramWnd(int prog, int line, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0), m_prog(prog), m_line(line)
{
    initUI();
    loadData();
}

int VLMProgramWnd::error(int prog, int line, QWidget* parent)
{
    VLMProgramWnd w(prog, line, parent, "VLMProgramWnd");
    return w.exec();
}

int VLMProgramWnd::edit(int prog, QWidget* parent)
{
    VLMProgramWnd w(prog, -1, parent, "VLMProgramWnd");
    return w.exec();
}

void VLMProgramWnd::initTitleWidgets()
{
    QString normal;
    QString clicked;
    QString gray;
    for (int i = 0; i < 1; i++) {
        normal = clicked = gray = s_btnIcons[i];
        if (!normal.isEmpty()) {
            clicked += QString("_clk");
            gray += QString("_gry");
        }
        m_buttons[i] = new NK2SkinButton(customBar(),
                                         vlmLoadPixmap(normal),
                                         vlmLoadPixmap(clicked),
                                         vlmLoadPixmap(gray),
                                         tr(s_btnTips[i]));
        connect(m_buttons[i], SIGNAL(clicked()),
                this, SLOT(procTitleButtonClicked()));
    }
}
