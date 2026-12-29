/*
 * cdictlistwnd.cpp: CDictListWnd (see cdictlistwnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <qbitmap.h>
#include <qdir.h>
#include <qpainter.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include <qpe/noahrootfs.h>
#ifdef NOAH_HOST_ROOTFS
#include <qfile.h>
#endif
#include "cdictlistwnd.h"
#include "cinputwnd.h"
#include "dictlistbox.h"
#include "mulengine.h"
#include "mulglobal.h"
#include "nmcommondefs.h"

CDictListWnd::CDictListWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : CBaseWnd(parent, name, f, hasTaskBar), m_pTimer(0)
{
    SetCustomButtons(1);
    m_picDir = QString(GetPicDir());
    m_pList = new DICTListBox(this);
    m_pList->setGeometry(0, 0, 320, 214);
    m_pList->setVScrollBarMode(QScrollView::Auto);
    m_pList->setHScrollBarMode(QScrollView::AlwaysOff);
    connect(m_pList, SIGNAL(clicked ( QListBoxItem * )), this, SLOT(OnClickedAtItem( QListBoxItem * )));
    QPixmap pix(Dict_qembed_findData("/pics/np1000/dict/deco_messageframe.png"));
    m_pLabel = new MulLabel(this);
    m_pLabel->setGeometry(40, 80, pix.width(), pix.height());
    QPainter p(&pix);
    QPen pen(p.pen());
    pen.setWidth(3);
    pen.setColor(foregroundColor());
    p.setPen(pen);
    p.drawText(45, 35, QObject::tr("Cancel"));
    pix.setMask(pix.createHeuristicMask());
    m_pLabel->setBackgroundPixmap(pix);
    m_pLabel->setFrameStyle(QFrame::Raised);
    m_pLabel->hide();
    connect(m_pLabel, SIGNAL(clicked()), this, SLOT(OnClickedAtLabel()));
    m_pTimer = new QTimer(this);
    connect(m_pTimer, SIGNAL(timeout()), this, SLOT(StartSearch()));
    m_pDicts = new QMap<int, tagMulDictList *>;
    m_bFirst = TRUE;
    m_pInputWnd = 0;
    qt_vendor_reserved = FALSE;
    setFixedSize(320, 216);
    move(-1, -1);
    setCaption(QObject::tr("MulLang"));
}

void CDictListWnd::show()
{
    memset(m_iniFile, 0, sizeof(m_iniFile));
    strcpy(m_iniFile, GetAppPreDir());
    strcat(m_iniFile, "Settings/");
    strcat(m_iniFile, "muldict.ini");
    if (m_bFirst)
        ShowDictList();
    m_bFirst = FALSE;
    QWidget::show();
}

void CDictListWnd::close()
{
    QWidget::close();
}

void CDictListWnd::closeEvent(QCloseEvent *e)
{
    m_bStop = TRUE;
    QWidget::closeEvent(e);
}

void CDictListWnd::paintEvent(QPaintEvent *)
{
}

/* Vendor quirk: the records in m_pDicts are never freed. */
CDictListWnd::~CDictListWnd()
{
    if (m_pDicts)
        m_pDicts->clear();
    if (m_pList) {
        delete m_pList;
        m_pList = 0;
    }
    if (m_pLabel) {
        delete m_pLabel;
        m_pLabel = 0;
    }
    if (m_pTimer) {
        delete m_pTimer;
        m_pTimer = 0;
    }
    if (m_pDicts) {
        delete m_pDicts;
        m_pDicts = 0;
    }
    if (m_pInputWnd) {
        delete m_pInputWnd;
        m_pInputWnd = 0;
    }
}

void CDictListWnd::OnBtnSearchClick()
{
    m_pList->clear();
    update();
    qApp->processEvents();
    m_pLabel->show();
    m_bStop = FALSE;
    StartSearch();
}

/* The "Cancel" box. */
void CDictListWnd::OnClickedAtLabel()
{
    m_bStop = TRUE;
    m_pLabel->hide();
}

void CDictListWnd::ChangeAllowFlag()
{
    m_bAllow = TRUE;
}

/* Vendor quirk: the search has no event loop, so "Cancel" is never seen
   before it has ended. */
void CDictListWnd::StartSearch()
{
    char dir[4096];                 /* never used (vendor) */
    memset(dir, 0, sizeof(dir));
    strcpy(dir, GetAppPreDir());
    strcat(dir, "data/");
    m_count = 0;
    m_pDicts->clear();
    RecursionSearch("/mnt/UsrDisk/辞典/其他辞典/多国语/", "lan");
    QDir mmc("/mnt/mmc");
    if (mmc.exists())
        RecursionSearch("/mnt/mmc/辞典/其他辞典/多国语/", "lan");
    remove(m_iniFile);
    SaveFileNameToIniFile(m_iniFile);
    ShowDictList();
#ifndef NOAH_NO_SYNC            /* host builds: no FS flush */
    sync();
    system(" cat /proc/jz/ssfdc ");
#endif
    m_pLabel->hide();
}

/* Every file below dir whose name ends in ext. */
void CDictListWnd::RecursionSearch(char *dir, char *ext)
{
    char path[4096];
    memset(path, 0, sizeof(path));
    strcpy(path, dir);
    if (path[strlen(path) - 1] != '/')
        strcat(path, "/");
    DIR *dp = opendir(NOAH_PATH_C(path));
    if (!dp)
        return;
    struct dirent *entry;
    while ((entry = readdir(dp)) != 0) {
        if (m_bStop)
            break;
        memset(path, 0, sizeof(path));
        strcpy(path, dir);
        if (path[strlen(path) - 1] != '/')
            strcat(path, "/");
#ifdef NOAH_HOST_ROOTFS         /* the device path, for the engine */
        strcat(path, (const char *)QFile::decodeName(entry->d_name).local8Bit());
#else
        strcat(path, entry->d_name);
#endif
        struct stat st;
        stat(NOAH_PATH_C(path), &st);
        if (S_ISDIR(st.st_mode)) {
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
                continue;
            RecursionSearch(path, ext);
        } else {
            char tail[4096];
            int pos = strlen(entry->d_name) - strlen(ext);
            if (pos < 0)
                continue;
            memset(tail, 0, sizeof(tail));
            strcpy(tail, &entry->d_name[pos]);
            if (strcmp(tail, ext) == 0)
                SaveFileNameToStruct(path);
        }
    }
    closedir(dp);
}

/* Adds the dictionary file to m_pDicts and to the list, if it is one and its
   name is not there yet (a second file of the same language is left out).
   Vendor quirks: fopen is not checked; the file stays open if it is not a
   dictionary or if the name is there; the keys come from a static counter, so
   a second search does not start at 0.
   Not identical to the vendor's code: as ShowDictList (vendor: copy() expanded
   deeper in end, here in insert as well). */
void CDictListWnd::SaveFileNameToStruct(char *file)
{
    int version = 0;
    int id = 0;
    char magic[256];
    char name[256];
    memset(magic, 0, sizeof(magic));
    memset(name, 0, sizeof(name));
    QString text;
    FILE *fp = fopen(NOAH_PATH_C(file), "rb");
#ifndef __mips__
    if (!fp)
        return;
#endif
    fseek(fp, 0, SEEK_SET);
    fread(magic, 4, 1, fp);
    if (strcmp(magic, "dict") != 0)
        return;
    fread(&version, 4, 1, fp);
    if (version != 0)
        return;
    fseek(fp, 0x40, SEEK_SET);
    fread(&id, 1, 1, fp);
    if (id >= MUL_CHI_JPN && id <= MUL_GER_CHI) {
        memset(name, 0, sizeof(name));
        switch (id) {
        case MUL_CHI_JPN:
            strcpy(name, "汉日词典");
            break;
        case MUL_JPN_CHI:
            strcpy(name, "日汉词典");
            break;
        case MUL_CHI_KOR:
            strcpy(name, "汉韩词典");
            break;
        case MUL_KOR_CHI:
            strcpy(name, "韩汉词典");
            break;
        case MUL_CHI_RUS:
            strcpy(name, "汉俄词典");
            break;
        case MUL_RUS_CHI:
            strcpy(name, "俄汉词典");
            break;
        case MUL_CHI_FRE:
            strcpy(name, "汉法词典");
            break;
        case MUL_FRE_CHI:
            strcpy(name, "法汉词典");
            break;
        case MUL_CHI_GER:
            strcpy(name, "汉德词典");
            break;
        case MUL_GER_CHI:
            strcpy(name, "德汉词典");
            break;
        default:
            fclose(fp);
            return;
        }
        QMap<int, tagMulDictList *>::Iterator it = m_pDicts->begin();
        for (; it != m_pDicts->end(); ++it) {
            tagMulDictList *dict = it.data();
            if (dict && strcmp(dict->name, name) == 0) {
                fclose(fp);
                return;
            }
        }
        tagMulDictList *dict = new tagMulDictList;
        memset(dict, 0, sizeof(tagMulDictList));
        strcpy(dict->name, name);
        strcpy(dict->path, file);
        dict->id = id;
        m_pDicts->insert(id, dict);
        text = QTextCodec::codecForName("gbk")->toUnicode(name);
        static int s_row = 0;
        m_pList->insertItem(s_row++, text);
        m_count++;
    }
    fclose(fp);
}

void CDictListWnd::SaveFileNameToIniFile(char *file)
{
    int count = 0;
    FILE *fp = fopen(file, "wb");
    if (!fp)
        return;
    count = m_pDicts->count();
    rewind(fp);
    fwrite("dict", 4, 1, fp);
    fwrite(&count, 4, 1, fp);
    QMap<int, tagMulDictList *>::Iterator it;
    for (it = m_pDicts->begin(); it != m_pDicts->end(); ++it) {
        tagMulDictList *dict = it.data();
        if (dict)
            fwrite(dict, sizeof(tagMulDictList), 1, fp);
    }
    fclose(fp);
}

/* Fills the list from muldict.ini; without the file: searches. Vendor quirk:
   StartSearch calls this again, so if the file can't be written (no Settings
   directory beside the program's) the two call each other until the stack is
   used up.
   Not identical to the vendor's code: gcc expands QMap's inline copy() deeper
   at other places (vendor: insert and begin, here: end). */
void CDictListWnd::ShowDictList()
{
    tagMulDictList *dict;
    int i;
    int count = 0;
    char magic[5] = { 0 };
    QString name;
    FILE *fp = fopen(m_iniFile, "rb");
#ifdef NOAH_HOST_PORT
    if (!fp) {
        /* The file can't be written: show what the search found. */
        static bool s_searching = FALSE;
        if (s_searching) {
            QValueList<tagMulDictList *> found;
            QMap<int, tagMulDictList *>::Iterator f;
            for (f = m_pDicts->begin(); f != m_pDicts->end(); ++f)
                found.append(f.data());
            m_pDicts->clear();
            for (i = 0; i < (int)found.count(); i++)
                m_pDicts->insert(i, found[i]);
            m_pList->setSelected(0, TRUE);
            m_bStop = TRUE;
            m_bAllow = FALSE;
            QTimer::singleShot(500, this, SLOT(ChangeAllowFlag()));
            return;
        }
        s_searching = TRUE;
        OnBtnSearchClick();
        s_searching = FALSE;
        return;
    }
#elif defined(__mips__)
    if (!fp) {
        OnBtnSearchClick();
        return;
    }
#else
    static bool s_searching;            /* the file cannot be written */
    if (!fp) {
        if (!s_searching) {
            s_searching = TRUE;
            OnBtnSearchClick();
            s_searching = FALSE;
        }
        return;
    }
#endif
    count = m_pDicts->count();
    rewind(fp);
    fread(magic, 4, 1, fp);
    if (strcmp(magic, "dict") != 0) {
        fclose(fp);
        return;
    }
    fread(&count, 4, 1, fp);
    m_pDicts->clear();
    for (i = 0; i < count; i++) {
        dict = new tagMulDictList;
        memset(dict, 0, sizeof(tagMulDictList));
        fread(dict, sizeof(tagMulDictList), 1, fp);
        m_pDicts->insert(i, dict);
    }
    fclose(fp);
    m_pList->clear();
    i = 0;
    QMap<int, tagMulDictList *>::Iterator it;
    for (it = m_pDicts->begin(); it != m_pDicts->end(); ++it) {
        dict = it.data();
        if (dict) {
            name = QTextCodec::codecForName("gbk")->toUnicode(dict->name);
            m_pList->insertItem(i, name);
        }
        i++;
    }
    m_pList->setSelected(0, TRUE);
    m_bStop = TRUE;
    m_bAllow = FALSE;
    QTimer::singleShot(500, this, SLOT(ChangeAllowFlag()));
}

/* Opens the dictionary of the row (a new input window each time). */
void CDictListWnd::OnClickedAtItem(QListBoxItem *item)
{
    QString name;
    int row = m_pList->ID(item);
    if (!m_bAllow || row < 0 || !m_bStop || row > m_pList->count() - 1)
        return;
    tagMulDictList *dict = m_pDicts->find(row).data();
    if (!dict)
        return;
    name = QTextCodec::codecForName("gbk")->toUnicode(dict->name);
    if (m_pInputWnd)
        delete m_pInputWnd;
    m_pInputWnd = new CInputWnd(this, "Initial", WType_TopLevel | WStyle_Dialog, TRUE);
    m_pInputWnd->show(dict->path, dict->id, name);
}

/* Esc ends the program, Enter opens the selected dictionary, PageUp/F9 and
   PageDown/F10 page the list. */
bool CDictListWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        QKeyEvent *ev;
        switch (ke->key()) {
        case Key_Escape:
            qApp->closeAllWindows();
            break;
        case Key_PageDown:
        case Key_F10:
            ev = new QKeyEvent(QEvent::KeyPress, Key_PageDown, ke->ascii(), ke->state());
            QApplication::postEvent(m_pList, ev);
            return TRUE;
        case Key_PageUp:
        case Key_F9:
            ev = new QKeyEvent(QEvent::KeyPress, Key_PageUp, ke->ascii(), ke->state());
            QApplication::postEvent(m_pList, ev);
            return TRUE;
        case Key_Enter:
            OnClickedAtItem(m_pList->GetSelectedItem());
            break;
        default:
            break;
        }
    }
    return NMQWidget::event(e);
}

void CDictListWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        OnBtnSearchClick();
        break;
    default:
        break;
    }
}

QImage CDictListWnd::GetButtonImage(WindowDecorationInterface::Button, int state) const
{
    QString path;
    path += QString("/pics/np1000/dict/");
    bool clicked = (state & QWSButton::MouseOver) && (state & QWSButton::Clicked);
    path += QString(clicked ? "searh_clk.png" : "search.png");     /* sic */
    return QImage(Dict_qembed_findData(path.latin1()));
}

int CDictListWnd::GetButtonWidth(WindowDecorationInterface::Button b)
{
    return NMTitleButtonsInterface::GetButtonWidth(b);
}

/* The next two are not used (vendor). */
void CDictListWnd::ClickedListTopUpKey(QListBoxItem *)
{
}

void CDictListWnd::ClickedListBottomDownKey(QListBoxItem *)
{
}

int CDictListWnd::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}
