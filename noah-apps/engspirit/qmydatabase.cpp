/*
 * qmydatabase.cpp: QMyDatabase (vendor TU 0x62f900..0x6307bc).
 *
 * The source order is chosen so that GCC 4.1's cgraph output order matches
 * the vendor's addresses (emitted: QueueValue, SetKeyValue, Close, dtor,
 * Open, ctor).
 *
 * Vendor quirks kept:
 * - Open() parses with fscanf("%s = %s"), so keys and values cannot contain
 *   white space, and the 256/4096-byte buffers can overflow. After the last
 *   line, feof() is not yet true and the final fscanf fails, re-inserting the
 *   previous (unchanged) buffers, which insert() ignores.
 * - Close() writes the file only if something changed, and never clears
 *   s_bChanged.
 * - s_DataBase's constructor runs Open() during static initialisation; if
 *   the file is missing it stores one default key, so the file is written at
 *   exit.
 * - QueueValue() returns a pointer into the map's string, which a later
 *   SetKeyValue() of the same key invalidates.
 */
#include <stdio.h>
#include <qpe/noahrootfs.h>   /* NOAH_PATH_C: host builds */
#include <string.h>

#include "qmydatabase.h"

#define DB_FILE "/Settings/pe/pettask.db"

std::map<std::string, std::string> QMyDatabase::s_KeyValue;
bool QMyDatabase::s_bChanged = false;
QMyDatabase QMyDatabase::s_DataBase;

QMyDatabase::~QMyDatabase()
{
    Close();
}

void QMyDatabase::Open()
{
    FILE *fp;
    if ((fp = fopen(NOAH_PATH_C( DB_FILE ), "r")) == NULL) {
        printf("Error Open File:%s\n", DB_FILE);
        /* Vendor quirk: runs during static init (s_DataBase); storing this
         * default marks the database changed, so the file is written at exit. */
        SetKeyValue("task0_hint0_nwf", "宠物之家帮助.nwf");
        return;
    }
    char key[256] = "";
    char value[4096] = "";
    /* Vendor quirk: feof() is tested before reading, so the final failed
     * fscanf leaves the buffers unchanged and the last pair is inserted again
     * (insert() ignores it). "%s = %s" allows no white space in keys or
     * values and can overflow key/value. */
    while (!feof(fp)) {
#ifdef __mips__
        fscanf(fp, "%s = %s", key, value);
#else
        fscanf(fp, "%255s = %4095s", key, value);
#endif
        if (key[0] != '\0' && value[0] != '\0')
            s_KeyValue.insert(std::pair<const std::string, std::string>(key, value));
    }
    fclose(fp);
}

void QMyDatabase::Close()
{
    if (!s_bChanged)
        return;
    if (s_KeyValue.size() == 0)
        return;
    FILE *fp;
    if ((fp = fopen(NOAH_PATH_C( DB_FILE ), "wb")) == NULL) {
        printf("Error Open File:%s\n", DB_FILE);
        return;
    }
    std::map<std::string, std::string>::iterator it;
    for (it = s_KeyValue.begin(); it != s_KeyValue.end(); it++)
        fprintf(fp, "%s = %s\n", it->first.c_str(), it->second.c_str());
    /* Vendor quirk: s_bChanged is never cleared after writing. */
    fclose(fp);
}

const char *QMyDatabase::QueueValue(const char *key)
{
    if (key == NULL)
        return NULL;
    std::map<std::string, std::string>::iterator it = s_KeyValue.find(key);
    if (it == s_KeyValue.end())
        return NULL;
    /* Vendor quirk: returns a pointer into the map's string; a later
     * SetKeyValue() of the same key invalidates it. */
    return it->second.c_str();
}

void QMyDatabase::SetKeyValue(const char *key, const char *value)
{
    if (key == NULL) {
        puts("QMyDatabase::SetKeyValue() Error pKey is NULL!");
        return;
    }
    if (value == NULL) {
        puts("QMyDatabase::SetKeyValue() Error pValue is NULL!");
        return;
    }
    std::map<std::string, std::string>::iterator it = s_KeyValue.find(key);
    if (it == s_KeyValue.end()) {
        s_KeyValue.insert(std::pair<const std::string, std::string>(key, value));
        s_bChanged = true;
        return;
    }
    if (strcmp(it->second.c_str(), value) == 0)
        return;
    it->second = value;
    s_bChanged = true;
}

QMyDatabase::QMyDatabase()
{
    Open();
}
