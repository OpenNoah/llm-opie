/*
 * newword.cpp: the dialog that saves a word to a word book group (see newword.h).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qapplication.h>
#include <qlistbox.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include "newword.h"

/* Unused. */
char buffer[32];
char nameBuffer[32];

QString WB_opiepath = getenv("OPIEDIR");

/* The GBK codec. A function (inlined) rather than a macro: that decides the order in
   which g++ emits this file's functions (as in the vendor). */
static inline QTextCodec *GBK()
{
    return QTextCodec::codecForName("gbk");
}

/* One name of WBReadGroupList's list. */
struct tagGroupName {
    char name[WB_NAME_LEN];
};

/* Vendor quirk: fl is passed as NMQDialog's modal flag. */
newword::newword(QWidget *parent, const char *name, WFlags fl)
    : NMQDialog(parent, name, fl)
{
    clearWFlags(WStyle_ContextHelp);
    m_current = 0;
    m_groupNum = 0;
    qApp->setDefaultCodec(GBK());
    setCaption(tr("\xc7\xeb\xd1\xa1\xd4\xf1\xb1\xa3\xb4\xe6\xc9\xfa\xb4\xca\xd7\xe9"));  /* 请选择保存生词组 */
    setFixedSize(200, 100);
    WBInit((WB_opiepath + "/Settings/" + "WordBook.bin").latin1());

    m_list = new QListBox(this);
    m_list->setFocus();
    m_list->setHScrollBarMode(QScrollView::AlwaysOff);
    m_list->setFrameStyle(0);
    m_list->setGeometry(0, 0, 200, 100);
    connect(m_list, SIGNAL(clicked(QListBoxItem *)), this, SLOT(procTitleListClicked(QListBoxItem *)));
}

newword::~newword()
{
}

void newword::closeEvent(QCloseEvent *e)
{
    WBUnInit();
    NMQDialog::closeEvent(e);
}

/* Escape closes the dialog; Enter saves to the current group (as a click does,
   without the trace and m_current). */
bool newword::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *k = (QKeyEvent *)e;
        switch (k->key()) {
        case Key_Escape:
            close();
            break;
        case Key_Enter: {
            UINT16 total = 0;
            char defGroup[WB_NAME_LEN] = { 0 };
            char group[WB_NAME_LEN] = { 0 };
            QTextCodec *codec = GBK();

            strcpy(group, codec->fromUnicode(m_list->text(m_list->currentItem())));
            if (WBGetDefaultGroup(m_dict, defGroup, WB_NAME_LEN) != WB_NODEFAULT) {
                if (memcmp(defGroup, group, strlen(defGroup)) == 0)
                    memcpy(group, defGroup, WB_NAME_LEN);
            }
            WBGetTotalNumOfGroup(m_dict, group, &total);
            if (total == 100) {
                QMessageBox::information(0, "", QObject::tr("\xb5\xa5\xb4\xca\xb1\xa3\xb4\xe6\xd2\xd1\xc2\xfa"),
                                         QObject::tr("\xc8\xb7\xb6\xa8"), "", "", 1);
            } else if (WBAddWordToGroup(m_dict, group, &m_word) == WB_OK) {
                QMessageBox::information(0, "", QObject::tr("\xc9\xfa\xb4\xca\xb1\xa3\xb4\xe6\xb3\xc9\xb9\xa6!"),
                                         QObject::tr("\xc8\xb7\xb6\xa8"), "", "", 1);
            } else if (WBAddWordToGroup(m_dict, group, &m_word) == WB_EXIST) {
                QMessageBox::information(0, "", QObject::tr("\xb5\xa5\xb4\xca\xd2\xd1\xb4\xe6\xd4\xda"),
                                         QObject::tr("\xc8\xb7\xb6\xa8"), "", "", 1);
            }
            break;
        }
        }
    }
    return NMQDialog::event(e);
}

/* Lists the groups, the default one first and marked; creates the first group
   if there is none. */
void newword::initTitleList(E_WB_Dict dict, tagWord word)
{
    m_dict = dict;
    m_word = word;
    tagGroupName group = { { 0 } };
    char defGroup[WB_NAME_LEN] = { 0 };

    WBGetGroupNum(dict, &m_groupNum);
    if (m_groupNum == 0) {
        if (WBCreateNewGroup(dict, "\xce\xd2\xb5\xc4\xc9\xfa\xb4\xca\xb1\xbe") == WB_OK)  /* 我的生词本 */
            WBGetGroupNum(dict, &m_groupNum);
    }
    UINT16 size = m_groupNum * WB_NAME_LEN;
    UINT16 count = 0;
    tagGroupName *list = (tagGroupName *)malloc(size);
    memset(list, 0, size);
    WBGetDefaultGroup(dict, defGroup, WB_NAME_LEN);
    WBReadGroupList(dict, m_groupNum, &count, (char *)list, size);

    for (int i = 0; i < count; i++) {
        group = list[i];
        if (strcmp(group.name, defGroup) == 0) {
            /* Vendor quirk: removes item i before inserting the default group at
               the top. The list holds only i items here, so this does nothing. */
            m_list->removeItem(i);
            m_list->insertItem(GBK()->toUnicode(group.name)
                               + QString("%1").arg(tr("(\xc4\xac\xc8\xcf)")), 0);  /* (默认) */
        } else {
            m_list->insertItem(GBK()->toUnicode(group.name), -1);
        }
    }
    m_list->setSelected(0, TRUE);
    free(list);
}

/* Saves the word to the clicked group. The message boxes use QObject::tr. */
void newword::procTitleListClicked(QListBoxItem *item)
{
    if (!item)
        return;

    UINT16 total = 0;
    char defGroup[WB_NAME_LEN] = { 0 };
    char group[WB_NAME_LEN] = { 0 };
    QTextCodec *codec = GBK();

    strcpy(group, codec->fromUnicode(m_list->text(m_list->currentItem())));
    /* The default group is listed with a suffix: use its plain name. */
    if (WBGetDefaultGroup(m_dict, defGroup, WB_NAME_LEN) != WB_NODEFAULT) {
        if (memcmp(defGroup, group, strlen(defGroup)) == 0)
            memcpy(group, defGroup, WB_NAME_LEN);
    }
    WBGetTotalNumOfGroup(m_dict, group, &total);
    if (total == 100) {
        QMessageBox::information(0, "", QObject::tr("\xb5\xa5\xb4\xca\xb1\xa3\xb4\xe6\xd2\xd1\xc2\xfa"),  /* 单词保存已满 */
                                 QObject::tr("\xc8\xb7\xb6\xa8"), "", "", 1);  /* 确定 */
    } else if (WBAddWordToGroup(m_dict, group, &m_word) == WB_OK) {
        printf("save word=========%d=======%ld===========\n", m_word.wDict, (long)m_word.dwIndex);
        QMessageBox::information(0, "", QObject::tr("\xc9\xfa\xb4\xca\xb1\xa3\xb4\xe6\xb3\xc9\xb9\xa6!"),  /* 生词保存成功! */
                                 QObject::tr("\xc8\xb7\xb6\xa8"), "", "", 1);
    } else if (WBAddWordToGroup(m_dict, group, &m_word) == WB_EXIST) {
        /* Vendor quirk: a failed save is tried a second time to read the reason. */
        QMessageBox::information(0, "", QObject::tr("\xb5\xa5\xb4\xca\xd2\xd1\xb4\xe6\xd4\xda"),  /* 单词已存在 */
                                 QObject::tr("\xc8\xb7\xb6\xa8"), "", "", 1);
    }
    m_current = m_list->currentItem();
}
