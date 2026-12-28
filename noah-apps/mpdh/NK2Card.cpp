#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include <stdlib.h>
#include <qtimer.h>
#include <qimage.h>
#include <qmessagebox.h>
#include <qlayout.h>
#include "petextview.h"         // not needed; with it the compiler makes the same code as the vendor's
#include "NK2CardFind.h"
#include <qdir.h>
#include "NK2CardListView.h"
#include "NK2Card.h"
#include <qfile.h>
#include "NK2CardSetup.h"
#include <qpe/qpeapplication.h>
#include "mylistview.h"         // not needed; with it the compiler makes the same code as the vendor's

void NK2Card::pim_ShowThirdLine()
{
    b_DataBase = InitDataBase();
#line 144 "NK2Card.cpp"       // the vendor's line number goes into the binary
    ASSERT(b_DataBase);
    if (b_DataBase) {
        m_list = new NK2CardListView(this);
        listAllRecord(i_SaveType);
    }
}

void NK2Card::to_SaveSetup(int type, int setup)
{
    i_SaveType = type;
    i_SaveSetup = setup;
    saveSetupData();
    m_list->setColumnText(1, qApp->translate(CARD_TABLE, cardNumbers[i_SaveSetup]));
    listAllRecord(i_SaveType);
}

void NK2Card::showDBErrorMessage(long error)
{
    QString text = getDBErrorMessage(error);
    if (!text.isEmpty()) {
        QMessageBox box(tr("提示"), text, QMessageBox::Information, QMessageBox::Default, 0, 0, this);
        box.move(60, 60);
        QTimer::singleShot(3000, &box, SLOT(close()));
        box.exec();
    }
}

void NK2Card::listAllRecord(int type)
{
    QValueList<int> list = getRecordNoList(type);
    m_list->clear();
    if (list.count() != 0) {
        m_list->NK2CardListShow(list);
        m_list->setFocus();
        m_list->setCurrentItem(m_list->firstChild());
        m_list->setSelected(m_list->firstChild(), TRUE);
    }
    update();
}

void NK2Card::slots_DataBaseChaged()
{
    listAllRecord(i_SaveType);
}

bool NK2Card::dataBaseisOK()
{
    return b_DataBase;
}

NK2Card::~NK2Card()
{
    sqlite3_close(ptDBHandle);
}

void NK2Card::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        ToNK2CardSetup();
        break;
    case WindowDecorationInterface::ExtraB:
        ToNK2CardFind();
        break;
    case WindowDecorationInterface::ExtraC:
        to_CardDelRecord();
        break;
    case WindowDecorationInterface::ExtraD:
        m_list->NK2CardAmendCurRec();
        break;
    case WindowDecorationInterface::ExtraE:
        m_list->NK2CardNewRecord();
        break;
    }
}

sqlite3 *ptDBHandle;
int i_SaveType;
int i_SaveSetup;

NK2Card::NK2Card(QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    clearWFlags(WStyle_Minimize);
    setName("NK2Card");
    getSetupData();
    SetCustomButtons(5);
    pim_ShowThirdLine();
#ifndef __mips__
    // vendor bug: without the database there is no m_list, but it is used below
    if (!b_DataBase)
        return;
#endif
    m_layout = new QVBoxLayout(this, 0, 0);
    m_layout->addWidget(m_list);
    m_layout->setResizeMode(QLayout::FreeResize);
    creat_Connect();
}

// Creates the missing directories of the path, opens the database and creates the table.
bool NK2Card::InitDataBase()
{
    QDir dir;
    QString path = tr("/mnt/UsrDisk/工具/名片电话/");
    dir.setPath(path);
    if (!dir.exists()) {
        QString sub;
        uint len = path.length();
        uint pos = 0;
        do {
            pos = path.find('/', pos) + 1;
            sub = path.left(pos);
            dir.setPath(sub);
            if (!dir.exists())
                dir.mkdir(sub);
        } while (pos < len);
    }
    int r = sqlite3_open(NOAH_PATH_C(CARD_DB), &ptDBHandle);
    if (r == SQLITE_OK)
        r = createDataBase();
    if (r == SQLITE_OK)
        return TRUE;
    showDBErrorMessage(r);
#ifndef NOAH_HOST_PORT          // deletes all cards after any error, as a locked file
    QFile::remove(tr(CARD_DB));
#endif
    return FALSE;
}

// The numbers of the records of a kind, 0 all.
QValueList<int> NK2Card::getRecordNoList(long type)
{
    QValueList<int> list;
    char *sql;
    char **table;
    int rows, columns;
    if (type == 0)
        sql = sqlite3_mprintf("SELECT OID FROM %q;", CARD_TABLE);
    else
        sql = sqlite3_mprintf("SELECT OID FROM %q WHERE %q='%q';", CARD_TABLE, COL_KIND,
                              qApp->translate(CARD_TABLE, cardKinds[i_SaveType]).utf8().data());
    int r = sqlite3_get_table(ptDBHandle, sql, &table, &rows, &columns, 0);
    if (r == SQLITE_OK) {
        for (int i = 1; i <= rows; i++)
            list.append(QString::fromUtf8(table[i]).toInt());
    } else {
        showDBErrorMessage(r);
    }
    sqlite3_free(sql);
    sqlite3_free_table(table);
    return list;
}

void NK2Card::getSetupData()
{
    i_SaveType = 0;
    i_SaveSetup = 0;
    if (QFile::exists(CARD_SETUP)) {
        QFile file(CARD_SETUP);
        if (file.open(IO_ReadOnly)) {
            if (file.size() == 2) {
                i_SaveType = file.getch();
                i_SaveSetup = file.getch();
            }
            file.close();
        }
    }
    if (i_SaveType > CARD_KINDS - 1)
        i_SaveType = 0;
    if (i_SaveSetup > CARD_NUMBERS - 1)
        i_SaveSetup = 0;
}

#define ICON(name) (QString(getenv("OPIEDIR")) + "/pics/np1000/pimimages/titleicon/" + name)

QImage NK2Card::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QImage image;
    bool pressed = (state & 1) && (state & 2);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        image = QImage(pressed ? ICON("setup_clk.png") : ICON("setup.png"));
        break;
    case WindowDecorationInterface::ExtraB:
        image = QImage(pressed ? ICON("search_clk.png") : ICON("search.png"));
        break;
    case WindowDecorationInterface::ExtraC:
        image = QImage(pressed ? ICON("delete_clk.png") : ICON("delete.png"));
        break;
    case WindowDecorationInterface::ExtraD:
        image = QImage(pressed ? ICON("edit_clk.png") : ICON("edit.png"));
        break;
    case WindowDecorationInterface::ExtraE:
        image = QImage(pressed ? ICON("add_clk.png") : ICON("add.png"));
        break;
    }
    return image;
}

void NK2Card::ToNK2CardFind()
{
    if (m_list->childCount() == 0)
        return;
    NK2CardFind dlg(this, 0, TRUE);
    dlg.showMaximized();
    dlg.setCaption(tr("搜索"));
    connect(&dlg, SIGNAL(DataBaseChaged()), this, SLOT(slots_DataBaseChaged()));
    dlg.exec(FALSE);
}

void NK2Card::ToNK2CardSetup()
{
    NK2CardSetup dlg(this, 0, TRUE);
    dlg.move(0, 0);
    dlg.showMaximized();
    dlg.setCaption(tr("名片设置"));
    connect(&dlg, SIGNAL(NK2CardSetupOK(int ,int )), this, SLOT(to_SaveSetup(int , int)));
    dlg.exec(FALSE);
}

void NK2Card::saveSetupData()
{
    if (i_SaveType > CARD_KINDS - 1)
        i_SaveType = 0;
    if (i_SaveSetup > CARD_NUMBERS - 1)
        i_SaveSetup = 0;
    QFile file(CARD_SETUP);
    if (file.open(IO_WriteOnly)) {
        file.putch(i_SaveType);
        file.putch(i_SaveSetup);
        file.close();
    }
}

QString NK2Card::getDBErrorMessage(long error)
{
    QString text("");
    switch (error) {
    case SQLITE_OK:
        break;
    case SQLITE_ERROR:
        text = tr("数据库文件丢失");
        break;
    case SQLITE_PERM:
        text = tr("访问数据库文件被拒绝");
        break;
    case SQLITE_BUSY:
        text = tr("数据库文件正在被使用");
        break;
    case SQLITE_LOCKED:
        text = tr("数据库文件被锁定");
        break;
    case SQLITE_NOMEM:
        text = tr("内存不足");
        break;
    case SQLITE_READONLY:
        text = tr("数据库文件为只读");
        break;
    case SQLITE_IOERR:
        text = tr("存储空间不足,\n或缓存不足！");
        break;
    case SQLITE_FULL:
        text = tr("存储空间不足！");
        break;
    case SQLITE_CANTOPEN:
        text = tr("数据库文件打开失败");
        break;
    case SQLITE_EMPTY:
        text = tr("数据库文件为空");
        break;
    case SQLITE_AUTH:
        text = tr("数据库文件授权失败，\n可能文件路径不对");
        break;
    default:
        text = tr("数据库出错！");
        break;
    }
    return text;
}

int NK2Card::createDataBase()
{
    char *sql = sqlite3_mprintf("CREATE TABLE IF NOT EXISTS %q(%q,%q,%q,%q,%q,%q,%q,%q,%q,%q,%q,%q);", CARD_TABLE,
                                COL_KIND, COL_NAME, COL_MOBILE, COL_HOMETEL, COL_QQ, COL_EMAIL, COL_BLOG, COL_MSN,
                                COL_BIRTHDAY, COL_PICTURE, COL_ADDRESS, COL_REMARK);
    int r = sqlite3_exec(ptDBHandle, sql, 0, 0, 0);
    sqlite3_free(sql);
    return r;
}

void NK2Card::creat_Connect()
{
    connect(m_list, SIGNAL(DataBaseChaged()), this, SLOT(slots_DataBaseChaged()));
}

void NK2Card::to_CardDelRecord()
{
    if (m_list->childCount() == 0)
        return;
    QMessageBox box(tr("删除"), tr("要删除记录吗？"), QMessageBox::Warning, QMessageBox::Yes, QMessageBox::No, 0, this);
    box.setButtonText(QMessageBox::Yes, tr("是"));
    box.setButtonText(QMessageBox::No, tr("否"));
    if (box.exec() == QMessageBox::Yes)
        m_list->NK2CardDelCurRec();
}

QString NK2Card::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("名片设置");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("搜索");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("删除");
        break;
    case WindowDecorationInterface::ExtraD:
        tip = tr("修改");
        break;
    case WindowDecorationInterface::ExtraE:
        tip = tr("添加");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}
