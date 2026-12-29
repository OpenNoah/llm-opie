// The window of cas. A saved file (*.cas) is an NK2Config file: group CasQuestions with NUM and one entry Q0, Q1, ..
// per question; the answers are not saved. The settings are in cas.conf.

#include "ccmainwindow.h"
#include "ngiac.h"
#include <qapplication.h>
#include "nmfilebrowser.h"
#include <qfile.h>
#include <qfileinfo.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qregexp.h>
#include <qscrollbar.h>
#include <qstringlist.h>
#include <qtextcodec.h>
#include "cctableview.h"
#include <qtimer.h>
#include "nk2inputdialog.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/vfs.h>
#include <unistd.h>
#include "casconfigdlg.h"
#include "casfunctiondlg.h"
#include "ccpicture.h"
#include "dmsdrawfunchelpdlg.h"
#include "nk2config.h"
#include "nk2skinbutton.h"
#include "nk2waitdialog.h"
#include <qpe/noahrootfs.h>
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif

int columnwidth = 280;

#define CAS_DIR  "/mnt/UsrDisk/数学/代数演算/"
#define CAS_CONF "/mnt/Settings/cas.conf"

#define GBK(s) QTextCodec::codecForName("GBK")->toUnicode(s)

#ifdef __mips__
#define COPY_TEXT(to, from) strcpy(to, from)        // vendor: no limit
#else
#define COPY_TEXT(to, from) qstrncpy(to, from, sizeof(to))
#endif

static QString casDir(GBK(CAS_DIR));

#include "casfunctionnames.h"

CCMainWindow::CCMainWindow(QString &file, QWidget *parent, const char *name)
    : NK2Window(parent, "mainwindow", 1)
{
    giac::child_id = 1;
#ifdef NOAH_HOST_PORT
    giac::secure_run = true;            // a question from elsewhere shall not write files
    giac::MAX_RECURSION_LEVEL = 1000;
#else
    giac::secure_run = false;
#endif
    giac::read_env(DEVICE_CONTEXT, false);
    giac::withsqrt(true, DEVICE_CONTEXT);
    giac::set_decimal_digits(6, DEVICE_CONTEXT);
    clearWFlags(WStyle_ContextHelp);
    m_language = 1;
    m_period = 1;
    m_modified = false;
    initUI();
    m_saveTimer = new QTimer(this);
    connect(m_saveTimer, SIGNAL(timeout()), this, SLOT(autoSave()));
    m_saveTimer->start(60000);
    if (!file.isEmpty())
        procOpen(true, file);
    m_changed = false;
    qApp->installEventFilter(this);
    int digits = 6;
    bool complex = false;
    bool radian = true;
    if (!QFile::exists(CAS_CONF))
        WriteConfigfile(6, 0, 1, true, false);
    ReadConfigfile(digits, m_language, m_period, radian, complex);
    giac::set_decimal_digits(digits, DEVICE_CONTEXT);
    giac::complex_mode(complex, DEVICE_CONTEXT);
    giac::angle_radian(radian, DEVICE_CONTEXT);
}

void CCMainWindow::initUI()
{
    m_fileName = "";
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    initTitleWidgets();
    m_table = new CCTableView(this);
    setCentralWidget(m_table);
    connect(m_table, SIGNAL(keyEscapePressed()), this, SLOT(closeEvent1()));
    connect(m_table, SIGNAL(signalInput(const QString &)), this, SLOT(procInput(const QString &)));
    QFont f(m_table->font());
    f.setPointSize(16);
    m_table->setFont(f);
}

void CCMainWindow::initTitleWidgets()
{
    static const char *titles[] = { "计算", "打开", "保存", "清屏", "设置", "帮助" };
    static const char *names[] = { "calculate", "open", "save", "clear", "setting", "ask" };
    for (int i = 0; i < 6; i++) {
        m_buttons[i] = new NK2SkinButton(customBar(), casPixmap(names[i]), casPixmap(QString(names[i]) + "_clk"),
                                         casPixmap(QString(names[i]) + "_gry"), GBK(titles[i]));
        connect(m_buttons[i], SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
    }
}

void CCMainWindow::autoSave()
{
    if (!giac::is_context_busy(DEVICE_CONTEXT)) {
        if (m_changed)
            procSave("AutoSave");
    }
}

void CCMainWindow::closeEvent(QCloseEvent *e)
{
    qDebug("Here\n");
    if (m_modified) {
        switch (QMessageBox::information(this, GBK("提示"), GBK("是否保存更改?"), GBK("是"), GBK("否"), GBK("取消"), 0,
                                         2)) {
        case 0:
            procSave("");
            qApp->exit(0);
            break;
        case 1:
            qApp->exit(0);
            break;
        case 2:
            return;
        }
    }
    NK2Window::closeEvent(e);
}

void CCMainWindow::closeEvent1()
{
    if (m_modified) {
        switch (QMessageBox::information(this, GBK("提示"), GBK("是否保存更改?"), GBK("是"), GBK("否"), GBK("取消"), 0,
                                         2)) {
        case 0:
            procSave("");
            qApp->exit(0);
            break;
        case 1:
            qApp->exit(0);
            break;
        default:
            break;
        }
    } else {
        qApp->exit(0);
    }
}

void CCMainWindow::procTitleButtonClicked()
{
    for (int i = 0; i < 6; i++) {
        if (sender() != m_buttons[i])
            continue;
        switch (i) {
        case 0:
            m_table->procEnterPressed();
            m_changed = true;
            m_modified = true;
            break;
        case 3:
            if (m_modified) {
                switch (QMessageBox::information(this, GBK("提示"), GBK("是否保存更改?"), GBK("是"), GBK("否"),
                                                 GBK("取消"), 0, 2)) {
                case 0:
                    procSave("");
                    break;
                case 1:
                    break;
                case 2:
                    return;
                }
            }
            m_table->clear();
            break;
        case 1:
            procOpen(false, "");
            break;
        case 2:
            procSave("");
            break;
        case 4:
            procSetting();
            break;
        case 5:
            clear();
            break;
        }
        break;
    }
}

void CCMainWindow::procOpen(bool direct, QString file)
{
    if (!direct) {
        if (m_modified) {
            switch (QMessageBox::information(this, GBK("提示"), GBK("是否保存更改?"), GBK("是"), GBK("否"),
                                             GBK("取消"), 0, 2)) {
            case 0:
                procSave("");
                break;
            case 1:
                break;
            case 2:
                return;
            }
        }
        QString name("");
        NMFileBrowser dlg(this);
        dlg.setMultiSelection(FALSE);
        dlg.setDir(casDir);
        dlg.setNameFilter("*.cas");
        dlg.showMaximized();
        if (dlg.exec(false) == QDialog::Accepted && dlg.selectedItem()) {
            name = dlg.selectedItem()->getFilePath();
            NK2Config cfg(name);
            if (cfg.groupIsEmpty("CasQuestions")) {
                QMessageBox::warning(this, GBK("错误"), GBK("不是正确的CAS文件！"), GBK("确定"));
            } else {
                m_fileName = name.mid(name.findRev("/") + 1, name.length() - name.findRev("/") - 5);
                if (m_fileName.utf8().length() != m_fileName.length())
                    m_fileName = "";
                QStringList list;
                cfg.setGroup("CasQuestions");
                int count = cfg.readNumEntry("NUM");
                list.clear();
                for (int i = 0; i < count; i++)
                    list.append(cfg.readEntry(QString("Q%1").arg(i)));
                NK2WaitDialog *wait = new NK2WaitDialog(GBK("读取中"), this, "WaitDlg");
                wait->start();
                qApp->processEvents();
                m_table->setQuestionList(list);
                m_table->setCurrentCell(0, 1);
                wait->stop();
                delete wait;
            }
        }
    } else {
        NK2Config cfg(GBK(file.latin1()));
        if (cfg.groupIsEmpty("CasQuestions")) {
            QMessageBox::warning(this, GBK("错误"), GBK("不是正确的CAS文件！"), GBK("确定"));
        } else {
            m_fileName = file.mid(file.findRev("/") + 1, file.length() - file.findRev("/") - 5);
            if (m_fileName.utf8().length() != m_fileName.length())
                m_fileName = "";
            QStringList list;
            cfg.setGroup("CasQuestions");
            int count = cfg.readNumEntry("NUM");
            list.clear();
            for (int i = 0; i < count; i++)
                list.append(cfg.readEntry(QString("Q%1").arg(i)));
            NK2WaitDialog *wait = new NK2WaitDialog(GBK("读取中"), this, "WaitDlg");
            wait->start();
            qApp->processEvents();
            m_table->setQuestionList(list);
            m_table->setCurrentCell(0, 1);
            wait->stop();
            delete wait;
        }
    }
}

// name "": ask for one
void CCMainWindow::procSave(QString name)
{
    QString base("");
    QString path;
    if (name == "") {
        if ((uint)GetDiskFreeSize("/mnt/UsrDisk/") < 0x4000) {
            QMessageBox::warning(this, GBK("错误"), GBK("未保存！\n磁盘空间不足！"), GBK("确定"));
            return;
        }
        bool ok = false;
        NK2InputDialog::setPixmap(casPixmap("bg_new"));
        QString text = NK2InputDialog::getText(GBK("保存"), GBK("请输入文件名:"), m_fileName, &ok, this, "input");
        if (text.isEmpty())
            text = "LastSave";
        base = text;
        path = text;
        m_fileName = text;
        if (m_fileName == "LastSave")
            m_fileName = "";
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
            path.insert(0, casDir);
        if (path.right(4) != ".cas")
            path += QString(".cas");
        if (QFile::exists(path)) {
            if (QMessageBox::warning(this, GBK("替换文件"), GBK("确实要覆盖同名文\n件:") + m_fileName + "?", GBK("是"),
                                     GBK("否"), 0, 1))
                return;
        }
    } else {
        if ((uint)GetDiskFreeSize("/mnt/UsrDisk/") < 0x4000)
            return;
        base = name;
        path = casDir + name + ".cas";
    }

    {
        QStringList list;
        m_table->getQuestionList(list);
        int count = list.count();
        NK2Config cfg(path);
        cfg.removeAllGroup();
        cfg.setGroup("CasQuestions");
        cfg.writeEntry("NUM", count);
        for (int i = 0; i < count; i++)
            cfg.writeEntry(QString("Q%1").arg(i), list[i]);
        cfg.write(QString::null);

        {
            // NK2Config::write() leaves path.new when it cannot rename it
            QString newPath(path);
            newPath += QString(".new");
            if (QFile::exists(newPath)) {
#ifdef __mips__
                char command[1000] = "mv " CAS_DIR;     // vendor: no limit, name not quoted
                strcat(command, base.latin1());
                strcat(command, ".cas.new ");
                strcat(command, CAS_DIR);
                strcat(command, base.latin1());
                strcat(command, ".cas");
                system(command);
#else
#ifdef NOAH_HOST_PORT
                const QCString from(NOAH_PATH_C(newPath.local8Bit()));
                rename(from, NOAH_PATH_C(path.local8Bit()));
#else
                rename(newPath.local8Bit(), path.local8Bit());
#endif
#endif
            }
            if (QFile::exists(path)) {
                if (name == "") {
                    m_modified = false;
                    QMessageBox::information(this, GBK("提示"), m_fileName + GBK("已保存！"), GBK("确定"));
                }
                m_changed = false;
            } else {
                if (name == "")
                    QMessageBox::warning(this, GBK("错误"), m_fileName + GBK("文件未保存！\n请输入合法的文件名"),
                                         GBK("确定"));
            }
        }
    }
}

void CCMainWindow::ReadConfigfile(int &digits, int &language, int &period, bool &radian, bool &complex)
{
    QString file(CAS_CONF);
    NK2Config cfg(file);
    if (cfg.groupIsEmpty("CASCONFIG")) {
        WriteConfigfile(6, 0, 1, true, false);
        digits = 6;
        radian = true;
        language = 0;
        complex = false;
        period = 1;
    }
    cfg.setGroup("CASCONFIG");
    digits = cfg.readNumEntry("decimal");
    language = cfg.readNumEntry("chn");
    period = cfg.readNumEntry("per");
    radian = cfg.readBoolEntry("radian");
    complex = cfg.readBoolEntry("complex");
    CASConfigDlg::radianMode = radian;
    CASConfigDlg::complexMode = complex;
    CASConfigDlg::digitsGIAC = QString::number(digits);
    if (period == 0)
        setCaption(GBK("代数演算(小学)"));
    else if (period == 1)
        setCaption(GBK("代数演算(初中)"));
    else if (period == 2)
        setCaption(GBK("代数演算(高中)"));
    else
        setCaption(GBK("代数演算(大学)"));
}

// The button with the question mark: the help for the function at the cursor. An example that is chosen there
// becomes the question.
void CCMainWindow::clear()
{
    QString example;
    QString text;
    char name[512];
    if (m_table->getCurrentLineCursor()) {
        int pos = m_table->getCurrentLineCursor()->cursorPosition();
        if (m_table->getCurrentLineCursor()->text().length() > 1) {
            text = m_table->getCurrentLineCursor()->text();
            if (text.utf8().length() != text.length()) {
                for (int i = 0; i < FUNCTION_NAMES; i++)
                    text = text.replace(QRegExp(chineseNames[i]), englishNames[i]);
            }
            COPY_TEXT(m_text, text.ascii());
            name[0] = 0;
            int start = 0;
            bool found = false;
            int i;
            for (i = 0; i < 100; i++) {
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
                strcpy(name, m_text + start);
                DMSDrawFuncHelpDlg *dlg = new DMSDrawFuncHelpDlg(example, name, this);
                dlg->showMaximized();
                dlg->exec();
                delete dlg;
            }
            if (example.length() != 0)
                m_table->setCurrentText(example);
        } else {
            strcpy(name, "allhelp");
            DMSDrawFuncHelpDlg *dlg = new DMSDrawFuncHelpDlg(example, name, this);
            dlg->showMaximized();
            dlg->exec();
            delete dlg;
        }
    } else {
            strcpy(name, "allhelp");
            DMSDrawFuncHelpDlg *dlg = new DMSDrawFuncHelpDlg(example, name, this);
            dlg->showMaximized();
            dlg->exec();
            delete dlg;
    }
}

void CCMainWindow::procSetting()
{
    QString digits = QString::number(giac::decimal_digits(DEVICE_CONTEXT));
    bool radian = giac::angle_radian(DEVICE_CONTEXT);
    bool complex = giac::complex_mode(DEVICE_CONTEXT);
    int language = m_language;
    int period = m_period;
    CASConfigDlg *dlg = new CASConfigDlg(digits, radian, complex, language, period, this);
    if (dlg->exec(false) == QDialog::Accepted) {
        QString s(dlg->m_digits);
        int n = s.toInt();
#ifndef __mips__
        if (n < 1)                      // vendor: takes 0 and an empty field
            n = giac::decimal_digits(DEVICE_CONTEXT);
        CASConfigDlg::digitsGIAC = QString::number(n);
#endif
        giac::set_decimal_digits(n, DEVICE_CONTEXT);
        radian = dlg->GetRadian();
        complex = dlg->GetComplex();
        giac::complex_mode(complex, DEVICE_CONTEXT);
        giac::angle_radian(radian, DEVICE_CONTEXT);
        m_language = dlg->GetApprox();
        m_period = dlg->GetPeriod();
        if (m_period == 0)
            setCaption(GBK("代数演算(小学)"));
        else if (m_period == 1)
            setCaption(GBK("代数演算(初中)"));
        else if (m_period == 2)
            setCaption(GBK("代数演算(高中)"));
        else
            setCaption(GBK("代数演算(大学)"));
        WriteConfigfile(n, m_language, m_period, radian, complex);
    }
    delete dlg;
}

void CCMainWindow::procInput(const QString &text)
{
    qDebug("procInput, txt :  %d", text.length());
    CASFunctionDlg *dlg = new CASFunctionDlg(text, this, 0, m_language, m_period);
    if (dlg) {
        if (dlg->exec(true) == QDialog::Accepted) {
            QString s = dlg->m_edit->text();
            qDebug("strRes: %d", s.length());
            m_table->setCurrentText(s);
            m_modified = true;
            m_changed = true;
        }
        delete dlg;
    }
    m_table->horizontalScrollBar()->setValue(0);
}

void CCMainWindow::WriteConfigfile(int digits, int language, int period, bool radian, bool complex)
{
    QString file(CAS_CONF);
    NK2Config cfg(file);
    cfg.setGroup("CASCONFIG");
    cfg.writeEntry("decimal", digits);
    cfg.writeEntry("chn", language);
    cfg.writeEntry("per", period);
    cfg.writeEntry("radian", radian);
    cfg.writeEntry("complex", complex);
    cfg.write(QString::null);
}

CCMainWindow::~CCMainWindow()
{
    qApp->removeEventFilter(this);
    for (int i = 0; i < 6; i++) {
        if (m_buttons[i]) {
            delete m_buttons[i];
            m_buttons[i] = 0;
        }
    }
    if (m_table) {
        delete m_table;
        m_table = 0;
    }
}

bool CCMainWindow::eventFilter(QObject *o, QEvent *e)
{
    if (o && e && e->type() == QEvent::KeyPress) {
        int key = ((QKeyEvent *)e)->key();
        if (key == Key_F2)
            return TRUE;
        if (key == Key_F3)
            return TRUE;
        if (key == Key_F4)
            return TRUE;
        if (key == Key_F5)
            return TRUE;
        if (key == Key_F9)
            return TRUE;
        if (key == Key_F10)
            return TRUE;
        switch (key) {
        case Key_Menu:
            return TRUE;
        default:
            return FALSE;
        }
    }
    return NK2Window::eventFilter(o, e);
}

void CCMainWindow::keyPressEvent(QKeyEvent *e)
{
    if (!e || e->key() == Key_Menu)
        return;
    NK2Window::keyPressEvent(e);
}

int CCMainWindow::GetDiskFreeSize(const char *path)
{
#ifdef NOAH_HOST_PORT
    struct statfs s;
    noahMakeDirs(casDir);               // the firmware has it
    if (statfs(NOAH_PATH_C(path), &s))
        return 0;
    const unsigned long long size = (unsigned long long)s.f_bsize * s.f_bavail;
    return size > 0x7fffffff ? 0x7fffffff : size;
#else
    struct statfs s;
    sync();
    if (statfs(path, &s))
        return 0;
    return s.f_bsize * s.f_bfree;
#endif
}

bool CCMainWindow::IsCharDigit(char c)
{
    return c >= '0' && c <= '9';
}

bool CCMainWindow::IsCharAlpha(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}
