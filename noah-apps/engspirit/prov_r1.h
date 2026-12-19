/*
 * prov_r1.h: declarations from other units used by the round-1 files
 * (sysset.cpp). Same rules as provisional.h; merged when the units land.
 */
#ifndef PROV_R1_H
#define PROV_R1_H

#include <qobject.h>

/* size 616 */
class T_smart_role : public QObject
{
public:
    virtual ~T_smart_role();
private:
    char pad_[616 - sizeof(QObject)];
};

/* size 164 */
class ResPack : public QObject
{
public:
    virtual ~ResPack();
    void close_home();
    void close_arms();
private:
    char pad_[164 - sizeof(QObject)];
};

/* size 104 */
class ResSave : public QObject
{
public:
    virtual ~ResSave();
    void ress_Save();
private:
    char pad_[104 - sizeof(QObject)];
};

class NsrFile
{
public:
    void save();
};

NsrFile *get_nsrhandle();
void pet_save(T_smart_role *role);

extern T_smart_role *pet;
extern ResPack *res_pack;
extern ResSave *reSave;

#endif
