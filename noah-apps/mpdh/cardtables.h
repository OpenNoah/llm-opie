#ifndef CARDTABLES_H
#define CARDTABLES_H

#include <qstring.h>
#include <sqlite3.h>

extern sqlite3 *ptDBHandle;
extern int i_SaveType;          // the kind of cards in the list, 0 all
extern int i_SaveSetup;         // what the second column shows

#define CARD_DB         "/mnt/UsrDisk/工具/名片电话/名片电话.db"
#define CARD_TABLE      "card"
#define CARD_SETUP      "/mnt/Settings/cardsetup.ini"

#define CARD_KINDS      7
#define CARD_NUMBERS    6
#define CARD_FIELDS     12
#define CARD_KEYS       9

// The columns of the table.
#define COL_KIND        "类别"
#define COL_NAME        "姓名"
#define COL_MOBILE      "手机"
#define COL_HOMETEL     "宅电"
#define COL_QQ          "QQ"
#define COL_EMAIL       "Email"
#define COL_BLOG        "博客"
#define COL_MSN         "MSN"
#define COL_BIRTHDAY    "生日"
#define COL_PICTURE     "相片"
#define COL_ADDRESS     "地址"
#define COL_REMARK      "备注"

// RE: every unit has its own copy of the tables that it uses
static const char *const cardNumbers[CARD_NUMBERS] = { "手机号码", "住宅电话", "QQ号码", "E-mail", "博客", "MSN" };
static const char *const cardKinds[CARD_KINDS] = { "全部", "朋友", "同学", "同事", "商务", "亲属", "其它" };
static const char *const cardFields[CARD_FIELDS] = {
    "类别", "姓名", "手机", "宅电", "QQ", "E-mail", "博客", "MSN", "生日", "相片", "地址", "备注"
};
static const char *const cardKeyColumns[CARD_KEYS] = {
    "任意", "姓名", "手机", "宅电", "QQ", "Email", "博客", "MSN", "地址"
};
static const char *const cardKeys[CARD_KEYS] = {
    "任意", "姓名", "手机", "宅电", "QQ", "E-mail", "博客", "MSN", "地址"
};

// The icons of the fields in the editor.
static const QString cardIcons[CARD_FIELDS] = {
    "edtype.png", "edname.png", "edmobile.png", "edhometel.png", "edqq.png", "edemail.png",
    "boke.png", "MSN.png", "edbirthd.png", "edpicture.png", "edaddress.png", "edremark.png"
};

#endif
