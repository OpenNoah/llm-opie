/*
 * qmydatabase.h: a persistent key = value store (/Settings/pe/pettask.db),
 * loaded by the constructor of the static QMyDatabase::s_DataBase and saved
 * (if changed) by its destructor at exit. Vendor TU 0x62f900..0x6307bc.
 */
#ifndef QMYDATABASE_H
#define QMYDATABASE_H

#include <map>
#include <string>

/* size 4 (vptr only) */
class QMyDatabase
{
public:
    QMyDatabase();
    virtual ~QMyDatabase();
    /* the value stored for key, or NULL */
    static const char *QueueValue(const char *key);
    static void SetKeyValue(const char *key, const char *value);
    static void Close();
    static void Open();

    static std::map<std::string, std::string> s_KeyValue;   /* .bss 0x73ad10 */
    static bool s_bChanged;                                  /* .bss 0x73ad28 */
    static QMyDatabase s_DataBase;                           /* .bss 0x73ad2c */
};

#endif
