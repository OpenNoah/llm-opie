/*
 * main.cpp: searchall (诺亚词霸), the search across all dictionaries: the
 * shared state, its settings file and the start.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <qdir.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include <qpe/noahrootfs.h>
#include "ksglobal.h"
#include "ksmainwindow.h"
#include "ksextmsg.h"
#include "lmddengine.h"
#include "xhsyengine.h"
#include "tts.h"
#include "nmcommonwidget.h"

KSGlobalVar *g_KS_ptGlobalVar;
bool g_isMainWndFlag = TRUE;
unsigned short g_inputmethod = 1;
bool gs_bHideflag;

/* The settings, a byte each: mode, KS_DICT_COUNT switches, kind. */
static FILE *s_config;

#define CONFIG_KIND (KS_DICT_COUNT + 1)

void KSSetDictInfo(unsigned short i, unsigned char on)
{
    g_KS_ptGlobalVar->dicts[i].on = on;
}

bool KSFindSelected(unsigned short i, tagMetaHeadword *words)
{
    for (int k = 0; k < KS_DICT_COUNT; k++) {
        KSDictInfo *info = &g_KS_ptGlobalVar->dicts[k];
        if (words[i].dict == info->id)
            return info->on != 0;
    }
    return FALSE;
}

/* Vendor quirk: the default mode looks at the switches too. */
bool KSFindSelected(E_NM_DICTNAME dict)
{
    if (g_KS_ptGlobalVar->mode == KS_MODE_SELECTED || g_KS_ptGlobalVar->mode == KS_MODE_DEFAULT) {
        for (unsigned int k = 0; k < KS_DICT_COUNT; k++) {
            if (dict == g_KS_ptGlobalVar->dicts[k].id)
                return g_KS_ptGlobalVar->dicts[k].on != 0;
        }
    }
    return TRUE;
}

/* The language of a character: the CJK ideograph blocks are Chinese, kana (and
   the dashes U+2014 and U+2015) Japanese, hangul Korean, Cyrillic Russian. */
KSLanguage KS_NMwcLan(unsigned short c)
{
    if ((c >= 0x4e00 && c <= 0x9fcf) || (c >= 0x3400 && c <= 0x4dbf) || (c >= 0xf900 && c <= 0xfaff)
        || (c >= 0x2e80 && c <= 0x2eff) || (c >= 0x2f00 && c <= 0x2fdf)
        || (c >= 0x31c0 && c <= 0x31ef))
        return KS_CHINESE;
    if ((c >= 0x3041 && c <= 0x309f) || (c >= 0x30a1 && c <= 0x30fe) || c == 0x30fc || c == 0x2014
        || c == 0x2015)
        return KS_JAPANESE;
    if ((c >= 0xac00 && c <= 0xd79d) || (c >= 0x3131 && c <= 0x3163))
        return KS_KOREAN;
    if (c >= 0x0401 && c <= 0x0451)
        return KS_RUSSIAN;
    return KS_ENGLISH;
}

QString KS_Loadbmp(const char *dir, const char *file)
{
    char path[128];
    memset(path, 0, sizeof(path));
    strcpy(path, dir);
    strcat(path, file);
    return Dict_qembed_findData(path);
}

/* The vendor binary does not export the names of the next three (ours). */
unsigned char KSGetDictInfo(unsigned short i)
{
    KSDictInfo info;
    memset(&info, 0, sizeof(info));
    memcpy(&info, &g_KS_ptGlobalVar->dicts[i], sizeof(info));
    return info.on;
}

static unsigned char readConfig(unsigned short pos)
{
    unsigned char c;
#ifndef __mips__
    if (s_config == 0)
        return pos == 0 ? KS_MODE_DEFAULT : pos == CONFIG_KIND ? KS_WORD : 1;
#endif
    fseek(s_config, pos, SEEK_SET);
    fread(&c, 1, 1, s_config);
    return c;
}

static void initDict(unsigned short i, E_NM_DICTNAME id)
{
    KSDictInfo *info = &g_KS_ptGlobalVar->dicts[i];
    info->id = id;
    if (readConfig(i + 1))
        info->on = 1;
    else
        info->on = 0;
}

void KS_TTSSetMode(const char *text)
{
    TTSParam *param = (TTSParam *)malloc(sizeof(TTSParam));
    param->volume = 0;
    param->speed = 0;
    param->tone = 0;
    param->language = 0;
    param->role = 0;
    Config cfg("tts");
    cfg.setGroup("config");
    param->volume = cfg.readNumEntry("Volume", 0);
    param->speed = cfg.readNumEntry("VoiceSpeed", 0);
    param->tone = cfg.readNumEntry("VoiceTone", 0);
    param->language = cfg.readNumEntry("Language", 2);
    param->role = cfg.readNumEntry("Role", 19);
    TTS_PlaySound(param, text);
    free(param);
}

QString getDictNameByID(E_NM_DICTNAME id)
{
    QString name;
    switch (id) {
    case DICT_LONGMAN:
        name = QObject::tr("longman");
        break;
    case DICT_LMDD:
        name = QObject::tr("lmdd_dict");
        break;
    case DICT_NEC:
        name = QObject::tr("newecdic");
        break;
    case DICT_NEWSTANDARD:
        name = QObject::tr("newstandard");
        break;
    case DICT_NEWTECH:
        name = QObject::tr("newtechec");
        break;
    case DICT_NEWTECH2:
        name = QObject::tr("newtechce");
        break;
    case DICT_MODERNCHI:
        name = QObject::tr("modernchi");
        break;
    case DICT_ANCIENTCHI:
        name = QObject::tr("ancientchi");
        break;
    case DICT_HYDCD:
        name = QObject::tr("cedict");
        break;
    case DICT_EEDIC:
        name = QObject::tr("eedic");
        break;
    case DICT_IDIOM:
        name = QObject::tr("idiomdic");
        break;
    case DICT_ABBREV:
        name = QObject::tr("abbrevdic");
        break;
    case DICT_CARTON:
        name = QObject::tr("cartondic");
        break;
    case DICT_MULTINATIONAL:
        name = QObject::tr("multinational");
        break;
    default:
        break;
    }
    return name;
}

static inline void freeGlobals()
{
    free(g_KS_ptGlobalVar->words);
    g_KS_ptGlobalVar->words = 0;
    free(g_KS_ptGlobalVar->dicts);
    g_KS_ptGlobalVar->dicts = 0;
    if (g_KS_ptGlobalVar)
        delete g_KS_ptGlobalVar;
    g_KS_ptGlobalVar = 0;
}

/* Vendor quirk: the kind of search is not saved. */
void KSUnInit()
{
    unsigned char c = 0;
    c = g_KS_ptGlobalVar->mode;
#ifndef __mips__
    if (s_config) {
#endif
    fseek(s_config, 0, SEEK_SET);
    fwrite(&c, 1, 1, s_config);
    for (int i = 0, pos = 1; i < KS_DICT_COUNT; i++, pos++) {
        if (g_KS_ptGlobalVar->dicts[i].on)
            c = 1;
        else
            c = 0;
        fseek(s_config, pos, SEEK_SET);
        fwrite(&c, 1, 1, s_config);
    }
    fclose(s_config);
#ifndef __mips__
    }
#endif
    Meta_DictFinal();
    Lmec_DictFinal();
    NEC_DictFinal();
    XH_EngineUninit(TRUE, 1);
    TTS_Uninit();
    free(g_KS_ptGlobalVar->words);
    g_KS_ptGlobalVar->words = 0;
    free(g_KS_ptGlobalVar->dicts);
    g_KS_ptGlobalVar->dicts = 0;
    if (g_KS_ptGlobalVar)
        delete g_KS_ptGlobalVar;
    g_KS_ptGlobalVar = 0;
}

int KSInit()
{
    if (g_KS_ptGlobalVar)
        return 1;
    char file[256];
    char file2[256];
    char dir[256];
    memset(file, 0, sizeof(file));
    memset(file2, 0, sizeof(file2));
    g_KS_ptGlobalVar = new KSGlobalVar;
    g_KS_ptGlobalVar->dir = getenv("OPIEDIR");
    g_KS_ptGlobalVar->count = 0;
    g_KS_ptGlobalVar->words = 0;
    g_KS_ptGlobalVar->dicts = (KSDictInfo *)malloc(KS_DICT_COUNT * sizeof(KSDictInfo));
    if (g_KS_ptGlobalVar->dicts == 0) {
        delete g_KS_ptGlobalVar;
        g_KS_ptGlobalVar = 0;
        return 0;
    }

    QString config = QString::fromLocal8Bit("/mnt/UsrDisk/辞典/诺亚词霸");
    QDir configDir(config);
    if (!configDir.isReadable()) {
        QString parent = QString::fromLocal8Bit("/mnt/UsrDisk/辞典");
        QDir parentDir(parent);
        if (!parentDir.isReadable()) {
            parentDir.mkdir(parent);
            sync();
#ifndef NOAH_NO_SYNC            /* the device's flash */
            system("cat /proc/jz/ssfdc");
#endif
        }
        configDir.mkdir(config);
        sync();
#ifndef NOAH_NO_SYNC            /* the device's flash */
        system("cat /proc/jz/ssfdc");
#endif
    }
    config = config + "/" + "KS_config.conf";
    {
        QCString path = config.local8Bit();
        const char *name = path;
        unsigned char c = 1;
        s_config = fopen(NOAH_PATH_C(name), "rb+");
        if (s_config == 0) {
            s_config = fopen(NOAH_PATH_C(name), "wb+");
            if (s_config) {
                c = KS_MODE_DEFAULT;
                fseek(s_config, 0, SEEK_SET);
                fwrite(&c, 1, 1, s_config);
                c = 1;
                int i = 1;
                while (i < KS_DICT_COUNT + 1) {
                    fseek(s_config, i++, SEEK_SET);
                    fwrite(&c, 1, 1, s_config);
                }
                c = KS_WORD;
                fwrite(&c, 1, 1, s_config);
            }
        }
    }
    /* Vendor bug: not checked: without a user disk s_config is 0 here. */
    g_KS_ptGlobalVar->mode = readConfig(0);
    g_KS_ptGlobalVar->kind = readConfig(CONFIG_KIND);
    initDict(0, DICT_LMDD);
    initDict(1, DICT_NEC);
    initDict(2, DICT_NEWSTANDARD);
    initDict(3, DICT_NEWTECH);
    initDict(4, DICT_NEWTECH2);
    initDict(5, DICT_MODERNCHI);
    initDict(6, DICT_ANCIENTCHI);
    initDict(7, DICT_HYDCD);
    initDict(8, DICT_EEDIC);
    initDict(9, DICT_IDIOM);
    initDict(10, DICT_ABBREV);
    initDict(11, DICT_CARTON);
    initDict(12, DICT_MULTINATIONAL);

    g_KS_ptGlobalVar->words = (tagMetaHeadword *)malloc(KS_MAX_WORDS * sizeof(tagMetaHeadword));
    if (g_KS_ptGlobalVar->words == 0) {
        free(g_KS_ptGlobalVar->dicts);
        g_KS_ptGlobalVar->dicts = 0;
        if (g_KS_ptGlobalVar)
            delete g_KS_ptGlobalVar;
        g_KS_ptGlobalVar = 0;
        return 0;
    }

    QString data = g_KS_ptGlobalVar->dir + "/data/";
    strcpy(dir, data.ascii());
    if (Meta_DictInit(dir) != 0)
    {
        freeGlobals();
        return 0;
    }
    strcpy(file, data.ascii());
    strcat(file, "longmandd.bin");
    if (LmddInit(file) == 0)
    {
        freeGlobals();
        return 0;
    }
    memset(file, 0, sizeof(file));
    strcpy(file, data.ascii());
    strcat(file, "NewNec.bin");
    memset(file2, 0, sizeof(file2));
    strcpy(file2, data.ascii());
    strcat(file2, "NecSpd.bin");
    if (NEC_DictInit(file, file2) != 0)
    {
        freeGlobals();
        return 0;
    }
    memset(file, 0, sizeof(file));
    strcpy(file, data.ascii());
    strcat(file, "NewXHSJ.bin");
    if (XH_EngineInit(file, 1) != 0)
    {
        freeGlobals();
        return 0;
    }
    if (TTS_Init((g_KS_ptGlobalVar->dir + "/data/tts/" + "Resource.dat").ascii()) == 0)
        g_KS_ptGlobalVar->ttsReady = 1;
    else
        g_KS_ptGlobalVar->ttsReady = 0;
    return 1;

}

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv, QPEApplication::GuiClient);
    KSExtMsg msg(0, 0);
    if (KSInit() == 0)
        exit(0);
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));
    QTranslator tCapture(0, 0);
    tCapture.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm");
    a.installTranslator(&tCapture);

    int ret;
    /* -EXT: started by another program's query (libDictQueryClient): the
       result window comes with its message. */
    if (argc == 2 && strcmp(argv[1], "-EXT") == 0) {
        ret = a.exec();
    } else {
        KSMainWindow *w = new KSMainWindow(0, "Search", Qt::WType_TopLevel | Qt::WStyle_Dialog, TRUE);
        w->show();
        ret = a.exec();
        delete w;
    }
    KSUnInit();
    return ret;
}
