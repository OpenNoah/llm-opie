/*
 * resbase.h: ResBase, the common base of every game item (consumables,
 * decorations, equipment, pet dress-up, mission items). Vendor TU from
 * 0x49e0a0; ResBase's own functions run to about 0x49f6xx, followed in the
 * same TU by ConsumeObject / DecorateObject / EquipmentObject.
 *
 * The item records of the resource .bin files (RessFileHeader / *_TYPE)
 * start with the same fields in the same order as ResBase's members from
 * +0x24.
 */
#ifndef RESBASE_H
#define RESBASE_H

#include <qobject.h>
#include <qstring.h>
#include <qpixmap.h>

/* size 0xbc (188); no Q_OBJECT (the vtable has QObject::metaObject) */
class ResBase : public QObject
{
public:
    ResBase();
    ~ResBase();

    int getClass();
    void setClass(int c);
    void setID(int id);
    int getID() const;
    void setWidth();
    int getWidth();
    void setHeight();
    int getHeight();
    void setMoney(int money);
    int getMoney() const;
    void setGrade(int grade);
    int getGrade() const;
    void setMax(int max);
    int getMax() const;
    void setImage_ID(int id);
    int getImage_ID() const;
    void setVerdict(int verdict);
    int getVerdict() const;
    void setNum(int num);
    int getNum() const;
    void setInShop(int in_shop);
    int getInShop() const;
    void setCanTrade(int can_trade);
    int getCanTrade() const;

    QPixmap getImage() const;
    void setImage(QPixmap image);
    void setImage(QString file);    /* unreferenced (no .dynsym entry); resbase.cpp */
    QString getDepict() const;
    QString getName() const;
    void setDepict();
    void setName();
    void setrDepict(const char *depict);
    void setrName(const char *name);

public:   /* data members are public: T_room and compFunction read them directly */
    int res_class;                  /* +0x24 */
    int id;                         /* +0x28 */
    int in_shop;                    /* +0x2c */
    int can_trade;                  /* +0x30 */
    int verdict;                    /* +0x34 */
    int num;                        /* +0x38 */
    int width;                      /* +0x3c */
    int height;                     /* +0x40 */
    int money;                      /* +0x44 */
    int grade;                      /* +0x48 */
    int max;                        /* +0x4c */
    int image_id;                   /* +0x50 */
    char r_name[16];                /* +0x54 GBK name from the .bin file */
    char r_depict[64];              /* +0x64 GBK description */
    QString name;                   /* +0xa4 */
    QString depict;                 /* +0xa8 */
    QPixmap image;                  /* +0xac */
};

#endif
