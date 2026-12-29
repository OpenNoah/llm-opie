// The table and its file. A saved file (*.cas) is an NK2Config file: group CasQuestions with NUM and one entry Q0, Q1, ..
// per question; the answers are not saved.

#include <qpe/noahrootfs.h>
#include "ccmainwindow.h"
#include "giac063.h"
#include <qapplication.h>
#include <qfile.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qscrollbar.h>
#include <qstringlist.h>
#include <qtextcodec.h>
#include "cctableview.h"
#include "nk2inputdialog.h"
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "casfunctiondlg.h"
#include "ccpicture.h"
#include "dmsdrawfunchelpdlg.h"
#include "nk2config.h"

int columnwidth = 280;

#ifdef NOAH_HOST_PORT
#define CAS_DIR "/mnt/UsrDisk/数学/代数演算/"      /* where cas keeps them */
#else
#define CAS_DIR "/mnt/UsrDisk/学习/图形计算/代数演算/"
#endif

#define GBK(s) QTextCodec::codecForName("GBK")->toUnicode(s)

#ifdef __mips__
#define COPY_TEXT(to, from) strcpy(to, from)        // vendor: no limit
#else
#define COPY_TEXT(to, from) qstrncpy(to, from, sizeof(to))
#endif

CCMainWindow::CCMainWindow(QWidget *parent, const char *name)
    : QWidget(parent, "cas")
{
    signal(SIGINT, giac::ctrl_c_signal_handler);
    giac::child_id = 1;
    giac::secure_run = false;
    giac::read_env(DEVICE_CONTEXT, false);
    giac::withsqrt(true, DEVICE_CONTEXT);
    giac::set_decimal_digits(6);
    m_chinese = false;
    initUI();
}

void CCMainWindow::Calc()
{
    m_table->procEnterPressed();
}

void CCMainWindow::initUI()
{
    m_fileName = "";
    m_table = new CCTableView(this);
    m_table->setGeometry(0, 0, 320, 135);
    connect(m_table, SIGNAL(keyEscapePressed()), this, SLOT(close()));
    connect(m_table, SIGNAL(signalInput(const QString &)), this, SLOT(procInput(const QString &)));
    connect(m_table, SIGNAL(keyhaha(QKeyEvent*)), this, SLOT(keykey(QKeyEvent*)));      // vendor: no such slot here
    QFont f(m_table->font());
    f.setPointSize(16);
    m_table->setFont(f);
    m_table->setVScrollBarMode(QScrollView::Auto);
    m_table->setHScrollBarMode(QScrollView::Auto);
}

void CCMainWindow::keyPressEvent(QKeyEvent *e)
{
    m_key = new QKeyEvent(*e);
    QApplication::postEvent(parent(), m_key);
}

void CCMainWindow::procOpen(QString file)
{
    NK2Config cfg(file);
    if (cfg.groupIsEmpty("CasQuestions"))
        return;
    QStringList list;
    cfg.setGroup("CasQuestions");
    int count = cfg.readNumEntry("NUM");
    list.clear();
    for (int i = 0; i < count; i++)
        list.append(cfg.readEntry(QString("Q%1").arg(i)));
    m_table->setQuestionList(list);
    m_table->setCurrentCell(0, 1);
}

// The help for the function at the cursor. Nothing calls it: the title bar with the button came later.
void CCMainWindow::clear()
{
    char name[20];
    if (m_table->getCurrentLineCursor()) {
        int pos = m_table->getCurrentLineCursor()->cursorPosition();
        if (m_table->getCurrentLineCursor()->text().length() > 1) {
            COPY_TEXT(m_text, m_table->getCurrentLineCursor()->text().ascii());
            name[0] = 0;
            int start;
            int i = 0;
            bool found = false;
            for (; i < 100; i++) {
                if (IsCharAlpha(m_text[i]) && (IsCharAlpha(m_text[i + 1]) || IsCharDigit(m_text[i + 1]))
                    && ((i > 0 && !IsCharAlpha(m_text[i - 1]) && !IsCharDigit(m_text[i - 1])) || i == 0)) {
                    if (i < pos || !found) {
                        found = true;
                        start = i;
                        i += 2;
                    } else {
                        break;
                    }
                } else if (m_text[i] == 0) {
                    break;
                }
            }
            if (found) {
                for (i = start + 1; i < 100; i++) {
                    if (!IsCharAlpha(m_text[i]) && !IsCharDigit(m_text[i]))
                        break;
                }
#ifndef __mips__
                if (i < 100)                    // vendor: one past the end for a name that reaches it
#endif
                m_text[i] = 0;
                COPY_TEXT(name, m_text + start);
                DMSDrawFuncHelpDlg *dlg = new DMSDrawFuncHelpDlg(name, parentWidget());
                dlg->exec();
                delete dlg;
            }
        } else {
            strcpy(name, "allhelp");
            DMSDrawFuncHelpDlg *dlg = new DMSDrawFuncHelpDlg(name, parentWidget());
            dlg->exec();
            delete dlg;
        }
    } else {
        strcpy(name, "allhelp");
        DMSDrawFuncHelpDlg *dlg = new DMSDrawFuncHelpDlg(name, parentWidget());
        dlg->exec();
        delete dlg;
    }
}

void CCMainWindow::procInput(const QString &text)
{
    CASFunctionDlg *dlg = new CASFunctionDlg(text, this, 0, m_chinese);
    if (dlg) {
        if (dlg->exec(true) == QDialog::Accepted) {
            QString s = dlg->m_edit->text();
            m_table->setCurrentText(s);
        }
        delete dlg;
    }
    m_table->horizontalScrollBar()->setValue(0);
}

void CCMainWindow::procSave()
{
    QString base("");
    bool ok = false;
    NK2InputDialog::setPixmap(casPixmap("bg_new"));
    QString text = NK2InputDialog::getText(GBK("保存"), GBK("请输入文件名:"), m_fileName, &ok, this, "input");
    base = text;
    m_fileName = text;
    QString path(text);
    if (!ok || path.isEmpty())
        return;
    if (path.find('*') != -1 || path.find('?') != -1 || path.find('/') != -1 || path.find('\\') != -1
        || path.find(':') != -1 || path.find('"') != -1 || path.find('<') != -1 || path.find('>') != -1
        || path.find('|') != -1) {
        QMessageBox::warning(this, GBK("错误"), GBK("未保存！\n文件名不能包含符号:\n\\ ,/ ,: ,* , ?, \", <, >, |"),
                             GBK("确定"));
        return;
    }
    if (path.left(1) != "/")
        path.insert(0, CAS_DIR);
    if (path.right(4) != ".cas")
        path += QString(".cas");

    QStringList list;
    m_table->getQuestionList(list);
    int count = list.count();
    path = GBK(path.latin1());
    NK2Config cfg(path);
    cfg.removeAllGroup();
    cfg.setGroup("CasQuestions");
    cfg.writeEntry("NUM", count);
    for (int i = 0; i < count; i++)
        cfg.writeEntry(QString("Q%1").arg(i), list[i]);
    cfg.write(QString::null);

    // NK2Config::write() leaves path.new when it cannot rename it
    QString newPath(path);
    newPath += QString(".new");
    if (QFile::exists(newPath)) {
#ifdef __mips__
        char command[1000] = "mv " CAS_DIR;     // vendor: no limit, name not quoted
        const char *text8 = base.latin1();
        strcat(command, text8);
        strcat(command, ".cas.new ");
        strcat(command, CAS_DIR);
        text8 = base.latin1();
        strcat(command, text8);
        strcat(command, ".cas");
        system(command);
#else
        const QCString from(NOAH_PATH_C(newPath.local8Bit()));
        rename(from, NOAH_PATH_C(path.local8Bit()));
#endif
    }
    if (QFile::exists(path))
        QMessageBox::information(this, GBK("提示"), m_fileName + GBK("已保存！"), GBK("确定"));
    else
        QMessageBox::warning(this, GBK("错误"), m_fileName + GBK("文件未保存！\n请输入合法的文件名"), GBK("确定"));
}

CCMainWindow::~CCMainWindow()
{
}

bool CCMainWindow::IsCharDigit(char c)
{
    return c >= '0' && c <= '9';
}

bool CCMainWindow::IsCharAlpha(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

void CCMainWindow::setss(int x, int y, int w, int h)
{
    m_table->setGeometry(x, y, w, h);
}
