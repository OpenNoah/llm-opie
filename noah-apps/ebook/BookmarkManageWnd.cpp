/*
 * BookmarkManageWnd.cpp: BookmarkManageWnd (see BookmarkManageWnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qheader.h>
#ifdef NOAH_HOST_PORT
#include <qapplication.h>
#include <qpe/noahresize.h>
#endif
#include <qlabel.h>
#include <qmessagebox.h>
#include "BookmarkManageWnd.h"
#include "InputBookmarkNameWnd.h"
#include "ReadOperationWnd.h"
#include "WndController.h"
QImage BookmarkManageWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QImage image((const char **)0);

    switch ((int)b) {
    case 8:
        if ((state & 1) && (state & 2))
            image = QImage(QString(EB_PICTURES) + "addbm_clk.png");
        else
            image = QImage(QString(EB_PICTURES) + "addbm.png");
        break;
    case 7:
        if ((state & 1) && (state & 2))
            image = QImage(QString(EB_PICTURES) + "load_clk.png");
        else
            image = QImage(QString(EB_PICTURES) + "load.png");
        break;
    case 6:
        if ((state & 1) && (state & 2))
            image = QImage(QString(EB_PICTURES) + "delete_clk.png");
        else
            image = QImage(QString(EB_PICTURES) + "delete.png");
        break;
    case 5:
        if ((state & 1) && (state & 2))
            image = QImage(QString(EB_PICTURES) + "clear_clk.png");
        else
            image = QImage(QString(EB_PICTURES) + "clear.png");
        break;
    case 4:
        if ((state & 1) && (state & 2))
            image = QImage(QString(EB_PICTURES) + "btn_rename_clk.png");
        else
            image = QImage(QString(EB_PICTURES) + "btn_rename.png");
        break;
    default:
        image = QImage();
        break;
    }
    return image;
}


BookmarkManageWnd::BookmarkManageWnd(QWidget *parent) : AbstractWnd(parent)
{
    m_list = 0;
    m_info = 0;
    m_next = WND_READ;
    m_bookmark = 0;
    m_bookmarks = 0;
    m_read = 0;
    m_search = 0;
    m_change = 0;
    m_wait = 0;
    InitConstructData();
}

int BookmarkManageWnd::InitConstructData()
{
    setCaption(QObject::tr("Bookmark"));
    setBackgroundMode(PaletteBase);
    setGeometry(0, 0, 320, 240);
    clearWFlags(WStyle_Minimize);
    setWFlags(WRepaintNoErase);
    setWFlags(WResizeNoErase);
    setWFlags(getWFlags() | WStyle_ContextHelp);
    setName("BookmarkManageWnd");
    QFont font;
    font.setPointSize(16);
    setFont(font);
    if (!m_list) {
        m_list = new NMQListView(this);
        m_list->setGeometry(0, 0, 320, 214);
        setBackgroundMode(PaletteBase);
        m_list->addColumn("index", 0);
        m_list->addColumn("id", 0);
        m_list->addColumn("name", 320);
        m_list->addColumn("offset", 0);
        m_list->addColumn("fontType", 0);
        m_list->addColumn("valid", 0);
        m_list->setAllColumnsShowFocus(TRUE);
        m_list->setStaticBackground(TRUE);
        m_list->setHScrollBarMode(QScrollView::AlwaysOff);
        m_list->setVScrollBarMode(QScrollView::AlwaysOff);
        m_list->clear();
        m_list->setFocusPolicy(StrongFocus);
        m_list->header()->hide();
        connect(m_list, SIGNAL(clicked(QListViewItem *)), this, SLOT(SelectBookmark(void)));
        connect(m_list, SIGNAL(currentChanged( QListViewItem * )), this, SLOT(SelectBookmark()));
        connect(m_list, SIGNAL(doubleClicked(QListViewItem *)), this, SLOT(procRead()));
    }
    setFocusProxy(m_list);
    if (!m_search) {
        m_search = new QLabel(QObject::tr("Searching Text Files in USB and SD Card Space"), this);
        m_search->setGeometry(64, 79, 192, 56);
        QPixmap picture;
        picture.convertFromImage(QImage(QString(EB_PICTURES) + "search1.png"));
        m_search->setPixmap(picture);
        m_search->setAlignment(AlignVCenter);
        m_search->hide();
    }
    if (!m_change) {
        m_change = new QLabel(QObject::tr("Changing BookMark"), this);
        m_change->setGeometry(95, 85, 120, 20);
        m_change->setAlignment(AlignCenter);
        m_change->hide();
    }
    if (!m_wait) {
        m_wait = new QLabel(QObject::tr("Please Waiting ......"), this);
        m_wait->setGeometry(95, 110, 120, 20);
        m_wait->setAlignment(AlignCenter);
        m_wait->hide();
    }
    SetCustomButtons(5);
#ifdef NOAH_HOST_RESIZE
    noahOwnLayout(this);
#endif
    return 0;
}

#ifdef NOAH_HOST_RESIZE
void BookmarkManageWnd::resizeEvent(QResizeEvent *e)
{
    AbstractWnd::resizeEvent(e);
    if (!m_wait)
        return;
    const int dx = (width() - 320) / 2, dy = (height() - 214) / 2;
    m_list->setGeometry(0, 0, width(), height());
    m_list->setColumnWidth(2, width());
    m_search->move(64 + dx, 79 + dy);
    m_change->move(95 + dx, 85 + dy);
    m_wait->move(95 + dx, 110 + dy);
}
#endif

int BookmarkManageWnd::Activate()
{
    m_search->hide();
    m_change->hide();
    m_wait->hide();
    showMaximized();
    if (m_ok && m_next == WND_BOOKMARKNAME) {
        QListViewItem *item = LocateListViewItem(m_bookmark);
        QString name;
        if (item) {
            name = QString::fromLocal8Bit(m_bookmark->name);
            item->setText(2, name);
            EB_RenameBoormark(m_info->id, m_bookmark);
        }
    }
    m_next = WND_READ;
    m_ok = FALSE;
    ShowBookmark();
    return 0;
}

void BookmarkManageWnd::ShowBookmark()
{
    m_list->clear();
    m_list->setUpdatesEnabled(TRUE);
    QString name;
    for (unsigned int i = 0; i < EB_BOOKMARKS; i++) {
        if (m_bookmarks[i].name[0]) {
            name = QString::fromLocal8Bit(m_bookmarks[i].name);
            new QListViewItem(m_list, QString("%1").arg(i + 1), QString::null, name,
                              QString("%1").arg(m_bookmarks[i].row), QString("%1").arg(m_bookmarks[i].fontSize),
                              "1");
        } else {
            name = QObject::tr("<Empty Bookmark>");
            new QListViewItem(m_list, QString("%1").arg(i + 1), QString::null, name, QString::null,
                              QString::null, "0");
        }
    }
    m_list->setUpdatesEnabled(FALSE);
    clearFocus();
    m_list->setFocus();
    QListViewItem *item = 0;
    if (m_bookmark)
        item = LocateListViewItem(m_bookmark);
    if (!item)
        item = m_list->firstChild();
    if (item) {
        m_list->setCurrentItem(item);
        m_list->setSelected(item, TRUE);
    }
    SelectBookmark();
}

void BookmarkManageWnd::SelectBookmark()
{
    QListViewItem *item = m_list->currentItem();
    if (!item) {
        m_item = 0;
        return;
    }
    m_bookmark = GetBookmark(item->text(0).toUInt() - 1);
    m_item = item;
}

void BookmarkManageWnd::keyPressEvent(QKeyEvent *e)
{
    if (!m_bookmark || !m_item)
        return;
    switch (e->key()) {
    case Key_Return:
    case Key_Enter:
        procRead();
        break;
    case Key_Escape:
        close();
        break;
    case Key_F6: {
#ifdef NOAH_HOST_PORT
        qApp->quit();
#else
        WndController *controller = WndController::Instance();
        if (controller)
            delete controller;
#endif
        break;
    }
    }
}

void BookmarkManageWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch ((int)b) {
    case 4:
        procRename();
        break;
    case 5:
        procClear();
        break;
    case 6:
        procDelete();
        break;
    case 7:
        procRead();
        break;
    case 8:
        procAdd();
        break;
    }
}

void BookmarkManageWnd::procRead()
{
    if (m_item->text(5).toUInt())
        TransferBookmark(m_bookmark);
}

void BookmarkManageWnd::procDelete()
{
    RemoveBookmark();
}

int BookmarkManageWnd::RemoveBookmark()
{
    if (!m_bookmark->name[0])
        return 0;
    QListViewItem *item = m_list->currentItem();
    if (!item)
        return 0;
    if (!item->text(5).toUInt())
        return 0;
    if (QMessageBox::information(this, QObject::tr("Delete"), QObject::tr("Delete this bookmark?"), QObject::tr("Yes"),
                                 QObject::tr("No")) != 0)
        return 0;
    item->setText(2, QObject::tr("<Empty Bookmark>"));
    item->setText(5, "0");
    item->repaint();
    m_bookmark->fontSize = (E_FontType)0;
    m_bookmark->color = 0;
    m_bookmark->background = 0;
    m_bookmark->row = 0;
    memset(m_bookmark->name, 0, 61);
    memset(m_bookmark->file, 0, 256);
    EB_RemoveBoormark(m_info->id, m_bookmark->index);
    return 1;
}

void BookmarkManageWnd::procClear()
{
    RemoveAllBookmark();
}

void BookmarkManageWnd::procRename()
{
    RenameBookmark();
    update();
}

int BookmarkManageWnd::RenameBookmark()
{
    if (!m_bookmark || !m_bookmark->name[0])
        return 0;
    InputBookmarkNameWnd *w = (InputBookmarkNameWnd *)WndController::Instance()->GetWnd(WND_BOOKMARKNAME);
    if (!w)
        return 0;
    w->SetBookmark(m_bookmark, 0);
    w->setCaption(QObject::tr("Rename"));
    WndController::Instance()->SetActiveWndAndBackupSelf(WND_BOOKMARKNAME);
    m_next = WND_BOOKMARKNAME;
    return 1;
}

void BookmarkManageWnd::procAdd()
{
    AddBookmark();
}

/* Takes the first shown row; its text is the name */
int BookmarkManageWnd::AddBookmark()
{
    m_row = EB_GetTopLeftWordOffSet(m_read);
    memset(m_name, 0, 61);
    int next = m_read->first + 1;
    int pos = m_read->rows[m_read->first];
    if (next > m_read->rowCount)
        next = m_read->rowCount;
    int len = m_read->rows[next] - pos;
    char *text = (char *)m_read->buf + (pos - m_read->bufPos);
    if (*text == '\r' || *text == '\n')
        return 0;
#ifndef __mips__
    if (len > 60)                       /* vendor: longer rows run over m_read */
        len = 60;
#endif
    memmove(m_name, text, len);
    for (int i = 0; i < len; i++) {
        if (m_name[i] == '\r' || m_name[i] == '\n')
            m_name[i] = ' ';
    }
    QListViewItem *item = m_item;
    QString name;
    if (item) {
        name = QString::fromLocal8Bit(m_name);
        item->setText(2, name);
        item->setText(5, "1");
        item->repaint();
        memset(m_bookmark->name, 0, 61);
        strcpy(m_bookmark->name, m_name);
        m_bookmark->color = m_read->cfg.color;
        m_bookmark->fontSize = m_read->cfg.fontSize;
        m_bookmark->row = m_row;
        m_bookmark->background = m_read->cfg.background;
        m_bookmark->index = m_bookmark - m_bookmarks + 1;
        m_bookmark->id = m_info->id;
        memset(m_bookmark->file, 0, 256);
        strcpy(m_bookmark->file, m_info->path);
        if (m_bookmark->file[strlen(m_bookmark->file) - 1] != '/')
            strcat(m_bookmark->file, "/");
        strcat(m_bookmark->file, m_info->name);
        if (EB_AddBoormark(m_info->id, m_bookmark) == EB_SUCCESS)
            return 1;
    }
    return 0;
}

QListViewItem *BookmarkManageWnd::LocateListViewItem(T_Bookmark *bookmark)
{
    QListViewItem *item = m_list->firstChild();
    while (item) {
        if (item->text(0).toInt() == bookmark - m_bookmarks + 1)
            break;
        item = item->nextSibling();
    }
    if (item)
        m_list->setCurrentItem(item);
    return item;
}

QString BookmarkManageWnd::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip = "";

    switch ((int)b) {
    case 8:
        tip = QObject::tr("Add Bookmark");
        break;
    case 7:
        tip = QObject::tr("Load Bookmark");
        break;
    case 6:
        tip = QObject::tr("Delete Bookmark");
        break;
    case 5:
        tip = QObject::tr("Clean Bookmark");
        break;
    case 4:
        tip = QObject::tr("Rename Bookmark");
        break;
    }
    return tip;
}

BookmarkManageWnd::~BookmarkManageWnd()
{
    if (m_list)
        delete m_list;
}

void BookmarkManageWnd::TransferBookmark(T_Bookmark *bookmark)
{
    if (!bookmark)
        return;
    ReadOperationWnd *w = (ReadOperationWnd *)WndController::Instance()->GetWnd(WND_READ);
    if (!w)
        return;
    w->SetBookmark(bookmark);
    m_search->show();
    m_change->show();
    m_wait->show();
    procBack();
}

void BookmarkManageWnd::procBack()
{
    ReturnFileOperationWnd();
}

int BookmarkManageWnd::FreeConstructData()
{
    return 0;
}

void BookmarkManageWnd::ReturnFileOperationWnd()
{
    WndController::Instance()->returnWnd();
}

E_WndFlag BookmarkManageWnd::Flag()
{
    return WND_BOOKMARK;
}

char *BookmarkManageWnd::GetBookmarkName(UINT32 pos)
{
    return (char *)EB_GetBookmarkName(m_read, pos);
}

int BookmarkManageWnd::Unactivate()
{
    hide();
    FreeActivateData();
    return 0;
}

T_Bookmark *BookmarkManageWnd::GetBookmark(UINT8 i)
{
    return &m_bookmarks[i];
}

void BookmarkManageWnd::paintEvent(QPaintEvent *)
{
}

int BookmarkManageWnd::RemoveAllBookmark()
{
    if (QMessageBox::information(this, QObject::tr("Delete"), QObject::tr("Remove all bookmarks "), QObject::tr("Yes"),
                                 QObject::tr("No")) != 0)
        return 0;
    QListViewItem *item = m_list->firstChild();
    while (item) {
        if (item->text(5).toUInt()) {
            item->setText(2, QObject::tr("<Empty Bookmark>"));
            item->setText(5, "0");
            item->repaint();
        }
        item = item->nextSibling();
    }
    for (int i = 0; i < EB_BOOKMARKS; i++) {
        if (m_bookmarks[i].name[0]) {
            m_bookmarks[i].fontSize = (E_FontType)0;
            m_bookmarks[i].color = 0;
            m_bookmarks[i].background = 0;
            m_bookmarks[i].row = 0;
            memset(m_bookmarks[i].name, 0, 61);
            memset(m_bookmarks[i].file, 0, 256);
        }
    }
    return EB_ClearBookmark(m_info->id) == EB_SUCCESS;
}

void BookmarkManageWnd::SetOK(bool ok)
{
    m_ok = ok;
}

void BookmarkManageWnd::SetBookmarkOperationType(T_FileInfo *info, T_Bookmark *bookmarks, T_TextRead *read)
{
    m_info = info;
    m_bookmarks = bookmarks;
    m_read = read;
}
