// desktopsearch (np1501): the list of the found files or of the last opened files. np1501/notes/60-system-programs.md
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qdatastream.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qmessagebox.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/applnk.h>
#include <qpe/config.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <SearchEngine.h>
#include <nsldsearch.h>
#include <wstextbrowser.h>
#include "dssearchresult.h"
#include "dscharactorbtn.h"
#include "dscluedlg.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#include <qpe/noahrootfs.h>
#endif
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#include <qpe/noahresize.h>
#endif

extern QString g_PicPath;
extern QString SETTINGPATH;

#define DS_ICONS 41

// The links of a file: its properties and the file itself.
static const QString s_link[2] = { "pro", "ent" };
QString VIEWRECORD = "viewRecord.ini";
int VIEWMAXCOUNT = 30;
// Extensions with a picture of that name, the last one for all others.
static const QString s_ext[DS_ICONS] = {
    "3gp", "amr", "avi", "avm", "avr", "bmp", "cas", "ctd", "dic", "dms", "doc", "gba", "gif", "jpg",
    "lan", "lrc", "mp3", "mp4", "ndf", "nes", "noh", "nwc", "nwe", "nwf", "nwm", "nwo", "nwx", "pdf",
    "plp", "png", "prg", "srt", "ssl", "swf", "tjd", "tnm", "txt", "vnt", "wav", "xls", "unknown"
};
static QString s_image = "<img src=%1 width=18 height=18 hspace=5 align=middle />";
static QString s_mark = "<font color=\"#FF0000\">%1</font>";
static QString s_title = "<font size=\"3\" color=\"#0000FF\"><a href=\"%1\">%1</a></font>";
static QString s_text = "<font size=\"2\">%1</font>";
static QString s_property = "<font size=\"2\" color=\"#8095AE\"><a href=\"%1\">%1</a></font>";

DSSearchResult::DSSearchResult(QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    m_search = false;
    setName("lvhelp");
    initViewRecord();
    m_fileList = m_viewList;
    int count = m_fileList.count();
    m_pages = count % DS_RESULT_ROWS == 0 ? count / DS_RESULT_ROWS : count / DS_RESULT_ROWS + 1;
    m_page = m_pages ? 1 : 0;
    initUI();
    loadPageByIndex();
}

DSSearchResult::DSSearchResult(const QString &type, const QString &key, QWidget *parent, const char *name, bool modal,
                               WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar), m_type(type), m_key(key)
{
    m_search = true;
    setName("srhelp");
    initViewRecord();
    initUI();
    m_next->setEnabled(FALSE);
    m_prior->setEnabled(FALSE);
    setCaption(tr("searching...") + m_key);
    QTimer::singleShot(0, this, SLOT(startSearch()));
}

DSSearchResult::~DSSearchResult()
{
}

void DSSearchResult::initUI()
{
    m_status = new QLabel(this);
    m_status->setFixedHeight(20);
    m_status->setBackgroundPixmap(QPixmap(g_PicPath + "dsstatus.png"));
    m_next = new DSCharactorBtn(DS_BTN_TEXT, tr("[pgdn]"), m_status);
    m_prior = new DSCharactorBtn(DS_BTN_TEXT, tr("[pgup]"), m_status);
    m_next->setFont(QFont("noah", 12));
    m_prior->setFont(QFont("noah", 12));
    m_prior->setGeometry(80, 1, 60, 18);
    m_next->setGeometry(190, 1, 60, 18);
    m_browser = new WSTextBrowser(this);
    m_browser->setTextFormat(RichText);
    m_browser->setHScrollBarMode(QScrollView::AlwaysOff);
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_browser);
    m_layout->addWidget(m_status);
    connect(m_next, SIGNAL(clicked()), this, SLOT(procNextPage()));
    connect(m_prior, SIGNAL(clicked()), this, SLOT(procPriorPage()));
    connect(m_browser, SIGNAL(linkClicked(const QString &)), this, SLOT(procLinkClicked(const QString &)));
    showMaximized();
#ifdef NOAH_HOST_RESIZE
    noahOwnLayout(this);
#else
    setFixedSize(320, 214);
    setSizePolicy(QSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed));
#endif
}

void DSSearchResult::initViewRecord()
{
    QFile file(SETTINGPATH + VIEWRECORD);
    if (file.open(IO_ReadOnly)) {
        QDataStream ds(&file);
        QString s;
        while (!ds.atEnd()) {
            ds >> s;
            s = s.stripWhiteSpace();
            if (s.isEmpty())
                break;
            m_viewList.append(s.local8Bit());
        }
        file.close();
    }
}

void DSSearchResult::saveViewRecord()
{
#ifdef NOAH_HOST_PORT
    noahMakeDirs(SETTINGPATH);
#else
    char cmd[128];
    sprintf(cmd, "mkdir -p %s", SETTINGPATH.latin1());
    system(cmd);
#endif
    QFile file(SETTINGPATH + VIEWRECORD);
    if (file.open(IO_WriteOnly)) {
        QDataStream ds(&file);
        for (int i = 0; i < (int)m_viewList.count() && i < VIEWMAXCOUNT; i++)
            ds << QString::fromLocal8Bit(m_viewList.at(i));
        file.close();
    } else
        puts("open io_writeonly fail");
}

void DSSearchResult::startSearch()
{
    char *key = qstrdup(m_key.utf8());
    int fields[3] = { NSLD_FIELD_FILE, NSLD_FIELD_CONTENTS, NSLD_FIELD_END };
    std::vector<std::string> files;
    int ret = NSLD_Search_MFSearchFiles(key, fields, files);     // vendor: key is never freed
#ifndef __mips__
    delete[] key;
#endif
    if (ret) {
        puts("search error");
        int count = m_fileList.count();
        m_pages = count % DS_RESULT_ROWS == 0 ? count / DS_RESULT_ROWS : count / DS_RESULT_ROWS + 1;
        m_page = m_pages ? 1 : 0;
        loadPageByIndex();
    } else {
        printf("search complete %d\n", files.size());
        QStringList typeFiles;
        bool all = false;
        if (m_type == QString::null) {
            puts("search type is all type");
            all = true;
        } else {
            printf("search type is %s\n", (const char *)m_type.local8Bit());
            NSLD_Search_classFileList(m_type, typeFiles);
            typeFiles.sort();
        }
        for (std::vector<std::string>::iterator it = files.begin(); it != files.end(); ++it) {
            char *file = qstrdup((*it).c_str());
            if (all)
                m_fileList.append(file);        // vendor: the list makes its own copy, file is lost
            else if (typeFiles.count() > 0) {
                QString s = QString::fromLocal8Bit(file);
                int low = 0;
                int high = typeFiles.count() - 1;
                if (typeFiles[low] != s && typeFiles[high] != s) {
                    while (high - low > 1) {
                        int mid = (low + high) / 2;
                        if (typeFiles[mid] > s)
                            high = mid;
                        else if (typeFiles[mid] < s)
                            low = mid;
                        else {
                            m_fileList.append(file);
                            break;
                        }
                    }
                    delete file;
                } else
                    m_fileList.append(file);
            }
        }
        int count = m_fileList.count();
        m_pages = count % DS_RESULT_ROWS == 0 ? count / DS_RESULT_ROWS : count / DS_RESULT_ROWS + 1;
        m_page = m_pages ? 1 : 0;
        loadPageByIndex();
    }
}

void DSSearchResult::procNextPage()
{
    if (m_page < m_pages) {
        m_page++;
        loadPageByIndex();
    } else
        printf("current page is %d, total page is %d\n", m_page, m_pages);
}

void DSSearchResult::procPriorPage()
{
    if (m_page > 1) {
        m_page--;
        loadPageByIndex();
    } else
        printf("current page is %d, total page is %d\n", m_page, m_pages);
}

void DSSearchResult::loadPageByIndex()
{
    if (m_page < 1)
        m_page = 1;
    else if (m_page > m_pages)
        m_page = m_pages;
    QString html;
    for (int i = 0; i < DS_RESULT_ROWS && (m_page - 1) * DS_RESULT_ROWS + i < m_fileList.count(); i++) {
        int n = (m_page - 1) * DS_RESULT_ROWS + i;
        QString file = QString::fromLocal8Bit(m_fileList.at(n));
        QString item = fileToString(file, n, m_key);
        html += item;
    }
    QString caption;
    if (m_fileList.count()) {
        if (!m_search)
            caption = tr("latelyview result");
        else
            caption = tr("find") + QString::number(m_fileList.count()) + tr("results");
        if (m_pages)
            caption += tr("  di") + QString::number(m_page) + tr("page") + tr("total") + QString::number(m_pages)
                       + tr("pages");
    } else {
        if (!m_search) {
            caption = tr("latelyview result");
            html = tr("no found any latelyview result");
        } else {
            caption = tr("search result");
            html = tr("no found result, search keys: ") + m_key;
        }
    }
    setCaption(caption);
    m_next->setEnabled(m_page < m_pages);
    m_prior->setEnabled(m_page > 1);
    m_browser->setText(html + " ");
}

QString DSSearchResult::fileToString(const QString &file, int index, const QString &key)
{
    QString html;
    QFileInfo fi(file);
    if (!fi.exists())
        printf("this file is not exist %d\n", index);
    QString words = key;
    words.replace(QRegExp("[!-/:-@\\[-`{-\x80]"), "");
    QString image = g_PicPath;
    QString ext = fi.extension(FALSE);
    for (int i = 0; i < DS_ICONS; i++) {
        if (s_ext[i] == ext) {
            image += ext + ".png";
            break;
        }
    }
    if (image == g_PicPath)
        image += s_ext[DS_ICONS - 1] + ".png";
    html += s_image.arg(image);

    QString name = fi.fileName();
    markKeyword(name, words);
    html += s_title.arg(s_link[1] + QString::number(index)).arg(name) + "<br/>";

    QString text;
    QString path = fi.filePath();
    if (ext.lower() == "txt") {
        if (getTxt(path.local8Bit(), text))
            markKeyword(text, words);
        else {
            path.replace(QRegExp("/mnt/UsrDisk"), tr("/mnt/UsrDisk"));
            path.replace(QRegExp("/mnt/mmc"), tr("/mnt/mmc"));
            text += tr("filepath: ") + path + "<br/>";
            QString size = QString::number(fi.size() / 1024 + (fi.size() % 1024 ? 1 : 0));
            text += tr("filesize: ") + size + "k";
        }
    } else {
        path.replace(QRegExp("/mnt/UsrDisk"), tr("/mnt/UsrDisk"));
        path.replace(QRegExp("/mnt/mmc"), tr("/mnt/mmc"));
        text += tr("filepath: ") + path + "<br/>";
        QString size = QString::number(fi.size() / 1024 + (fi.size() % 1024 ? 1 : 0));
        text += tr("filesize: ") + size + "k";
    }
    html += s_text.arg(text);
    html += "..." + s_property.arg(s_link[0] + QString::number(index)).arg(tr("property")) + "<br/>";
    return html;
}

// A link of the page: "pro<n>" shows the properties of a file, "ent<n>" opens it.
void DSSearchResult::procLinkClicked(const QString &link)
{
    if (link.length() >= 4) {
        bool ok;
        QString kind = link.left(3);
        if (kind == s_link[0]) {
            QString number = link.right(link.length() - 3);
            int n = number.toInt(&ok);
            if (ok) {
                QString file = QString::fromLocal8Bit(m_fileList.at(n));
                DSResultProperty dlg(file, this, 0, TRUE, WStyle_Customize);
#ifdef NOAH_HOST_RESIZE
                dlg.move(noahPopupPos(this, 50, 50));
#else
                dlg.move(50, 50);
#endif
                dlg.show();
                dlg.exec(false);
                printf("m_fileList at index is %s\n", m_fileList.at(n));
            }
        } else if (kind == s_link[1]) {
            QString number = link.right(link.length() - 3);
            int n = number.toInt(&ok);
            if (ok) {
                int old = m_viewList.find(m_fileList.at(n));
                printf("m_fileList at index is %s, %d\n", m_fileList.at(n), old);
                if (old >= 0) {
                    m_viewList.remove(old);
                    m_viewList.insert(0, m_fileList.at(n));
                } else
                    m_viewList.insert(0, m_fileList.at(n));
                // vendor: each removal moves the rest up, so every second one stays
#ifdef NOAH_HOST_PORT
                while (m_viewList.count() > (uint)VIEWMAXCOUNT)
                    m_viewList.removeLast();
#else
                for (int i = VIEWMAXCOUNT; i < m_viewList.count(); i++)
                    m_viewList.remove(i);
#endif
                launch(m_fileList.at(n));
            }
        } else
            printf("preStr is %s\n", kind.latin1());
    } else
        printf("linkstr too short %s\n", link.latin1());
}

// Opens a file with its program: the entry for the extension in resourcemanager.app.
int DSSearchResult::launch(const char *file)
{
    QFileInfo fi(QString::fromLocal8Bit(file));
    if (!fi.exists()) {
        printf("open this file is not exist %s\n", file);
        QString text = tr("this file is not exist");
        QMessageBox box(tr("remind"), text, QMessageBox::Information, QMessageBox::Yes, 0, 0, this);
        box.setButtonText(QMessageBox::Yes, tr("ok"));
        box.exec();
        return -1;
    }
    QString ext = fi.extension(FALSE);
    QString dir = getenv("OPIEDIR");
    Config cfg(dir + "/apps/resourcemanager.app", Config::File);
    cfg.setGroup("MineType");
    QString app = cfg.readEntryDirect(ext.lower());
    if (!app.isNull() && !app.isEmpty()) {
        AppLnk lnk(QPEApplication::qpeDir() + app);
        if (lnk.isValid()) {
            Global::terminate(&lnk);
#ifdef NOAH_HOST_PORT           // also without the desktop
            if (!noahLaunch(lnk.exec(), fi.filePath()))
                noahNotSupported(this);
            return 0;
#endif
            QString cmd = QString("%1######%2").arg(lnk.exec()).arg(QString::fromLocal8Bit(file));
            printf("exec is :: %s\n", (const char *)cmd.local8Bit());
            Global::xxExecute(QTextCodec::codecForName("gbk")->toUnicode((const char *)cmd.local8Bit()));
            return 0;
        }
    }
    QString text = tr("no found application");
    QMessageBox box(tr("remind"), text, QMessageBox::Information, QMessageBox::Yes, 0, 0, this);
    box.setButtonText(QMessageBox::Yes, tr("ok"));
    box.exec();
    return -1;
}

// The first characters of a text file. 0: it cannot be read.
int DSSearchResult::getTxt(const char *file, QString &text)
{
    unsigned char buf[1024];
    memset(buf, 0, 1024);
#ifdef NOAH_HOST_PORT
    FILE *fp = fopen(NOAH_PATH_C(file), "rb");
#else
    FILE *fp = fopen(file, "rb");
#endif
    if (!fp) {
        puts("do not open file");
        return 0;
    }
    fseek(fp, 0, SEEK_END);
    int size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    if (size > 1022)
        size = 1022;
    if (size != fread(buf, 1, size, fp)) {
        puts("read file error");
        fclose(fp);
        return 0;
    }
    fclose(fp);
    if (buf[0] == 0xff && buf[1] == 0xfe) {
        for (int i = 2; i <= size - 2; i += 2) {
            unsigned char c = buf[i];
            buf[i] = buf[i + 1];
            buf[i + 1] = c;
        }
        QString s((const QChar *)(buf + 2), (size - 2) / 2);
        s.replace(QRegExp("\n"), " ");
        s = s.stripWhiteSpace();
        s = s.simplifyWhiteSpace();
        text = s.left(46);
    } else if (buf[0] == 0xfe && buf[1] == 0xff) {
        QString s((const QChar *)(buf + 2), (size - 2) / 2);
        s.replace(QRegExp("\n"), " ");
        s = s.stripWhiteSpace();
        s = s.simplifyWhiteSpace();
        text = s.left(46);
    } else if (buf[0] == 0xef && buf[1] == 0xbb && buf[2] == 0xbf) {
        QString s = QString::fromUtf8((const char *)buf + 3);
        s.replace(QRegExp("\n"), " ");
        s = s.stripWhiteSpace();
        s = s.simplifyWhiteSpace();
        text = s.left(46);
    } else {
        QString s = QString::fromLocal8Bit((const char *)buf);
        s.replace(QRegExp("\n"), " ");
        s = s.stripWhiteSpace();
        s = s.simplifyWhiteSpace();
        text = s.left(46);
    }
    return 1;
}

// Makes the words of key red.
void DSSearchResult::markKeyword(QString &text, const QString &key)
{
    QStringList words = QStringList::split(' ', key);
    QString s;
    uint which = 0;
    int pos = 0;
    while (true) {
        pos = findStringFirst(text, pos, words, which);
        if (pos < 0)
            break;
        s = s_mark.arg(text.mid(pos, words[which].length()));
        text.replace(pos, words[which].length(), s);
        pos += s.length();
    }
}

// The first place of one of the words that is not inside a tag.
int DSSearchResult::findStringFirst(const QString &text, int from, const QStringList &keys, uint &which)
{
    uint i;
    int first = -1;
    uint count = keys.count();
    QString s;
    for (i = 0; i < count; i++) {
        s = keys[i];
        int pos = text.find(s, from, FALSE);
        if (pos > 0) {
            int lt1 = text.findRev('<', pos);
            int gt1 = text.findRev('>', pos);
            int lt2 = text.find('<', pos + s.length());
            int gt2 = text.find('>', pos + s.length());
            if (lt1 >= 0 && lt1 > gt1 && gt2 > 0 && (lt2 < 0 || lt2 > gt2))
                continue;
        } else if (pos < 0)
            continue;
        if (pos < first || first < 0) {
            first = pos;
            which = i;
        }
    }
    return first;
}
