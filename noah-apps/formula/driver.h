#ifndef DRIVER_H
#define DRIVER_H

#include <iostream>
#include <vector>
#include <qfile.h>
#include <qlist.h>
#include <qobject.h>
#include <qpixmap.h>
#include <qstring.h>
#include "dir.h"

// The head of the data file. Only the five addresses behind it are used.
struct KuHeader
{
    char name[8];
    char version[4];
    int size;
    short type;
    short reserved1[6];
    short reserved2;
    short reserved3;
    char reserved4;
    char reserved5[3];
    short reserved6[13];
};

// The data file, data/formula/formula.bin.
class NK2Driver : public QObject
{
    friend class NK2FormView;
public:
    NK2Driver();
    ~NK2Driver();

    NK2Dir *getCurrDir();
    void enterIntoNewDir(int addr);
    void leaveCurrDir();
    std::vector<QString> *getDirData();
    QList<QString> *getFirstFormcal();
    QList<QString> *getNextFormcal();
    QList<QString> *getPreviousFormcal();
    QPixmap *getHuaXiePixmap();
    QString *getTextString();

private:
    bool openKuFile();
    void closeKuFile();
    void initialize();
    void readHeaderInfo();
    void inntDirStruct(int addr, NK2Dir *dir);
    void readDirData(char *buf, int addr);
    void readFormcalInfo(bool next);
    int convertBufferToInt(char *buf, int len);

    KuHeader *m_header;
    QList<NK2Dir> *m_dirs;
    QFile *m_file;
    NK2Dir *m_dir;
    QString m_textString;
    QString m_unused;
    QPixmap m_pixmap;
    QList<QString> *m_info;
    QString m_display;
    QString m_constant;
    QString m_calculate;
    std::vector<QString> *m_dirData;
    int m_current;
    int m_sum;
    int m_dirAddr;
    int m_dirDataAddr;
    int m_formulaAddr;
    int m_pictureAddr;
    int m_textAddr;
};

#endif
