// The window of prg. A saved file (*.prg) is an NK2Config file: group PrgQuestions with NUM and one entry Q~10,
// Q~11, .. per question; the answers are not saved.

#include "ccmainwindow.h"
#include "ngiac.h"
#include <qapplication.h>
#include "nmfilebrowser.h"
#include <qfile.h>
#include <qfileinfo.h>
#include <qcombobox.h>          // not needed; with it the compiler makes the same code as the vendor's
#include <qmessagebox.h>
#include <qscrollbar.h>
#include <qstringlist.h>
#include <qtextcodec.h>
#include "cctableview.h"
#include <qtimer.h>
#include "nk2inputdialog.h"
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sys/vfs.h>
#include <unistd.h>
#include "casconfigdlg.h"
#include "casprogfundlg.h"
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

#ifdef NOAH_HOST_PORT
// The text of a file: Config::write() saves UTF-8, others may have GBK. Vendor: takes the bytes as Latin-1, so Chinese
// that was saved is not read back.
static QString hostText(const QByteArray &data)
{
    const QCString bytes(data.data(), data.size() + 1);
    const QString text = QString::fromUtf8(bytes);
    return text.utf8() == bytes ? text : QTextCodec::codecForName("GBK")->toUnicode(bytes);
}
#endif

#define PRG_DIR "/mnt/UsrDisk/数学/函数编程/"

static QString prgDir(QTextCodec::codecForName("GBK")->toUnicode(PRG_DIR));

CCMainWindow::CCMainWindow(QString &file, QWidget *parent, const char *name)
    : NK2Window(parent, "mainwindow", 0)
{
    signal(SIGINT, giac::ctrl_c_signal_handler);
    giac::child_id = 1;
#ifdef NOAH_HOST_PORT
    giac::secure_run = true;            // a program from elsewhere shall not write files
    giac::MAX_RECURSION_LEVEL = 1000;
#else
    giac::secure_run = false;
#endif
    giac::read_env(DEVICE_CONTEXT, false);
    giac::withsqrt(true, DEVICE_CONTEXT);
    giac::set_decimal_digits(6, DEVICE_CONTEXT);
    clearWFlags(WStyle_ContextHelp);
    m_chinese = false;
    m_modified = false;
    initUI();
    m_saveTimer = new QTimer(this);
    connect(m_saveTimer, SIGNAL(timeout()), this, SLOT(autoSave()));
    m_saveTimer->start(60000);
    if (!file.isEmpty())
        procOpen(true, file);
    m_changed = false;
    qApp->installEventFilter(this);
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

void CCMainWindow::autoSave()
{
    if (!giac::is_context_busy(DEVICE_CONTEXT)) {
        if (m_changed)
            procSave("AutoSave");
    }
}

void CCMainWindow::closeEvent(QCloseEvent *e)
{
    if (m_modified) {
        switch (QMessageBox::information(this, tr("提示"), tr("是否保存更改?"), tr("是"), tr("否"), tr("取消"), 0, 2)) {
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
        switch (QMessageBox::information(this, tr("提示"), tr("是否保存更改?"), tr("是"), tr("否"), tr("取消"), 0, 2)) {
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
            m_modified = true;
            m_changed = true;
            m_table->procEnterPressed();
            break;
        case 3:
            if (m_modified) {
                switch (QMessageBox::information(this, tr("提示"), tr("是否保存更改?"), tr("是"), tr("否"),
                tr("取消"), 0, 2)) {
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
            switch (QMessageBox::information(this, tr("提示"), tr("是否保存更改?"), tr("是"), tr("否"), tr("取消"), 0, 2)) {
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
        dlg.setDir(prgDir);
        dlg.setNameFilter("*.prg");
        dlg.showMaximized();
        if (dlg.exec(false) == QDialog::Accepted && dlg.selectedItem()) {
            name = dlg.selectedItem()->getFilePath();
            NK2Config cfg(name);
            if (cfg.groupIsEmpty("PrgQuestions")) {
                QMessageBox::warning(this, tr("错误"), tr("不是正确的PRG文件！"), tr("确定"));
            } else {
                m_fileName = name.mid(name.findRev("/") + 1, name.length() - name.findRev("/") - 5);
                if (m_fileName.utf8().length() != m_fileName.length())
                    m_fileName = "";
                QStringList list;
                QString text;
                QString item;
                QFile f(name);
                if (f.open(IO_ReadOnly)) {
#ifdef NOAH_HOST_PORT
                    text = hostText(f.readAll());
#else
                    char buf[513];
                    int n = f.readBlock(buf, 512);
#ifndef __mips__
                    if (n < 0)                      // vendor: a read error writes buf[-1]
                        n = 0;
#endif
                    buf[n] = 0;
                    text = QString(buf);
                    while (n >= 512) {
                        n = f.readBlock(buf, 512);
#ifndef __mips__
                        if (n < 0)                      // vendor: a read error writes buf[-1]
                            n = 0;
#endif
                        buf[n] = 0;
                        text += QString(buf);
                    }
#endif
                    int from = text.find("~", 0);
                    if (from > 0) {
                        int to = 1;
                        while (to > 0) {
                            to = text.find("~", from + 1);
                            if (to > 0) {
                                item = text.mid(from + 6, to - from - 8);
                                list.append(item);
                                from = to;
                            } else {
                                item = text.right(text.length() - from - 6);
                                item = item.left(item.length() - 1);
                                list.append(item);
                            }
                        }
                    }
                    NK2WaitDialog *wait = new NK2WaitDialog(tr("读取中"), this, "WaitDlg");
                    wait->start();
                    qApp->processEvents();
                    m_table->setQuestionList(list);
                    m_table->setCurrentCell(0, 1);
                    wait->stop();
                    delete wait;
                } else {
                    QMessageBox::warning(this, tr("错误"), tr("未知错误！\n不能打开文件:\n") + tr(m_fileName.latin1()),
                    tr("确定"));
                }
            }
        }
    } else {
        NK2Config cfg(QTextCodec::codecForName("GBK")->toUnicode(file.latin1()));
        if (cfg.groupIsEmpty("PrgQuestions")) {
            QMessageBox::warning(this, tr("错误"), tr("不是正确的PRG文件！"), tr("确定"));
        } else {
            m_fileName = file.mid(file.findRev("/") + 1, file.length() - file.findRev("/") - 5);
            if (m_fileName.utf8().length() != m_fileName.length())
                m_fileName = "";
            QStringList list;
            QString text;
            QString item;
            QFile f(QTextCodec::codecForName("GBK")->toUnicode(file.latin1()));
            if (f.open(IO_ReadOnly)) {
#ifdef NOAH_HOST_PORT
                text = hostText(f.readAll());
#else
                char buf[513];
                int n = f.readBlock(buf, 512);
#ifndef __mips__
                if (n < 0)                      // vendor: a read error writes buf[-1]
                    n = 0;
#endif
                buf[n] = 0;
                text = QString(buf);
                while (n >= 512) {
                    n = f.readBlock(buf, 512);
#ifndef __mips__
                    if (n < 0)                      // vendor: a read error writes buf[-1]
                        n = 0;
#endif
                    buf[n] = 0;
                    text += QString(buf);
                }
#endif
                int from = text.find("~", 0);
                if (from > 0) {
                    int to = 1;
                    while (to > 0) {
                        to = text.find("~", from + 1);
                        if (to > 0) {
                            item = text.mid(from + 6, to - from - 8);
                            list.append(item);
                            from = to;
                        } else {
                            item = text.right(text.length() - from - 6);
                            item = item.left(item.length() - 1);
                            list.append(item);
                        }
                    }
                }
                NK2WaitDialog *wait = new NK2WaitDialog(tr("读取中"), this, "WaitDlg");
                wait->start();
                qApp->processEvents();
                m_table->setQuestionList(list);
                m_table->setCurrentCell(0, 1);
                wait->stop();
                delete wait;
            } else {
                QMessageBox::warning(this, tr("错误"), tr("未知错误！\n不能打开文件:\n") + tr(m_fileName.latin1()),
                tr("确定"));
            }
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
            QMessageBox::warning(this, tr("错误"), tr("未保存！\n磁盘空间不足！"), tr("确定"));
            return;
        }
        bool ok = false;
        NK2InputDialog::setPixmap(casPixmap("bg_new"));
        QString text = NK2InputDialog::getText(tr("保存"), tr("请输入文件名:"), m_fileName, &ok, this, "input");
        if (text.isEmpty())
            text = "LastSave";
        base = text;
        m_fileName = text;
        path = text;
        if (m_fileName == "LastSave")
            m_fileName = "";
        if (!ok || path.isEmpty())
            return;
        if (path.find('*') != -1 || path.find('?') != -1 || path.find('/') != -1 || path.find('\\') != -1
            || path.find(':') != -1 || path.find('"') != -1 || path.find('<') != -1 || path.find('>') != -1
        || path.find('|') != -1) {
            QMessageBox::warning(this, tr("错误"), tr("未保存！\n文件名不能包含符号:\n\\ ,/ ,: ,* , ?, \", <, >, |"),
                                 tr("确定"));
            return;
        }
        if (path.left(1) != "/")
            path.insert(0, prgDir);
        if (path.right(4) != ".prg")
            path += QString(".prg");
        if (QFile::exists(path)) {
            if (QMessageBox::warning(this, tr("替换文件"), tr("确实要覆盖同名文\n件:") + m_fileName + "?", tr("是(Y)"),
                                     tr("否(N)"), 0, 1))
            return;
        }
    } else {
        if ((uint)GetDiskFreeSize("/mnt/UsrDisk/") < 0x4000)
            return;
        base = name;
        path = prgDir + name + ".prg";
    }

    {
        QStringList list;
        m_table->getQuestionList(list);
        int count = list.count();
        NK2Config cfg(path);
        cfg.removeAllGroup();
        cfg.setGroup("PrgQuestions");
        cfg.writeEntry("NUM", count);
        for (int i = 10; i < count + 10; i++)
            cfg.writeEntry(QString("Q~%1").arg(i), list[i - 10]);
        cfg.write(QString::null);

        {
            // NK2Config::write() leaves path.new when it cannot rename it
            QString newPath(path);
            newPath += QString(".new");
            if (QFile::exists(newPath)) {
#ifdef __mips__
                char command[1000] = "mv " PRG_DIR;     // vendor: no limit, name not quoted
                strcat(command, base.latin1());
                strcat(command, ".prg.new ");
                strcat(command, PRG_DIR);
                strcat(command, base.latin1());
                strcat(command, ".prg");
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
                    QMessageBox::information(this, tr("提示"), m_fileName + tr("已保存！"), tr("确定"));
                }
                m_changed = false;
            } else {
                if (name == "")
                    QMessageBox::warning(this, tr("错误"), m_fileName + tr("文件未保存！\n请输入合法的文件名"), tr("确定"));
            }
        }
    }
}

void CCMainWindow::initUI()
{
    m_fileName = "";
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    setCaption(tr("函数编程"));
    initTitleWidgets();
    m_table = new CCTableView(this);
    setCentralWidget(m_table);
    connect(m_table, SIGNAL(keyEscapePressed()), this, SLOT(closeEvent1()));
    connect(m_table, SIGNAL(signalInput(const QString &)), this, SLOT(procInput(const QString &)));
    connect(m_table, SIGNAL(signalInputExam(QString *)), this, SLOT(procInputExam(const QString &)));
    QFont f(m_table->font());
    f.setPointSize(16);
    m_table->setFont(f);
    m_table->clear();
}

void CCMainWindow::initTitleWidgets()
{
    static const char *titles[] = { "计算", "打开", "保存", "清屏", "设置", "帮助" };
    static const char *names[] = { "calculate", "open", "save", "clear", "setting", "ask" };
    for (int i = 0; i < 6; i++) {
        m_buttons[i] = new NK2SkinButton(customBar(), casPixmap(names[i]), casPixmap(QString(names[i]) + "_clk"),
                                         casPixmap(QString(names[i]) + "_gry"), tr(titles[i]));
        connect(m_buttons[i], SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
    }
}

void CCMainWindow::procInputExam(const QString &text)
{
    m_table->setExam(QStringList(text));
    m_modified = true;
    m_changed = true;
    m_table->horizontalScrollBar()->setValue(0);
}

void CCMainWindow::procSetting()
{
    QString digits = QString::number(giac::decimal_digits(DEVICE_CONTEXT));
    bool radian = giac::angle_radian(DEVICE_CONTEXT);
    bool complex = giac::complex_mode(DEVICE_CONTEXT);
    bool chinese = m_chinese;
#ifdef NOAH_HOST_PORT           // over the program's window
    CASConfigDlg *dlg = new CASConfigDlg(digits, radian, complex, chinese, this);
#else
    CASConfigDlg *dlg = new CASConfigDlg(digits, radian, complex, chinese);
#endif
    if (dlg->exec(false) == QDialog::Accepted) {
        QString s(dlg->m_digits);
#ifndef __mips__
        if (s.toInt() > 0)              // vendor: takes 0 and an empty field
#endif
            giac::set_decimal_digits(s.toInt(), DEVICE_CONTEXT);
        giac::angle_radian(dlg->GetRadian(), DEVICE_CONTEXT);
        giac::complex_mode(dlg->GetComplex(), DEVICE_CONTEXT);
        dlg->GetApprox();
        m_chinese = dlg->GetApprox();
    }
    delete dlg;
}

void CCMainWindow::procInput(const QString &)
{
    CASProgFunDlg *dlg = new CASProgFunDlg(this, 0, true, 0, false, m_chinese);
    if (dlg->exec(false) == QDialog::Accepted) {
        QString text(dlg->m_text);
        m_table->setCurrentText(text, true);
        m_modified = true;
        m_changed = true;
    }
    delete dlg;
    m_table->horizontalScrollBar()->setValue(0);
}

void CCMainWindow::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    NK2Window::keyPressEvent(e);
}

bool CCMainWindow::eventFilter(QObject *o, QEvent *e)
{
    if (!o || !e)
        return NK2Window::eventFilter(o, e);
    if (e->type() == QEvent::KeyPress) {
        if (((QKeyEvent *)e)->key() == Key_Menu) return TRUE;
        return FALSE;}
        return NK2Window::eventFilter(o, e);
    }

// The button with the question mark: the help
void CCMainWindow::clear()
{
    DMSDrawFuncHelpDlg *dlg = new DMSDrawFuncHelpDlg("allhelp", this, m_table);
    dlg->showMaximized();
    dlg->exec();
    delete dlg;
}

int CCMainWindow::GetDiskFreeSize(const char *path)
{
#ifdef NOAH_HOST_PORT
    struct statfs s;
    noahMakeDirs(prgDir);               // the firmware has it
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
