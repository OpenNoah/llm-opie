// The index is a CLucene index with one document for each file: "path" (one term), "file" (name, in terms),
// "modified" and "contents" (the last two for *.txt only). A thread makes it; it can be paused and stopped.
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>
#include <sys/stat.h>
#include <sys/vfs.h>

#include <CLucene.h>
#include <CLucene/util/Misc.h>
#include <CLucene/queryParser/MultiFieldQueryParser.h>
#include <CLucene/search/MultiSearcher.h>

#include <qstring.h>
#include <qtextcodec.h>
#ifdef NOAH_HOST_PORT
#include <algorithm>
#include <qstringlist.h>
#endif

#include "SearchEngine.h"

#ifdef NOAH_HOST_PORT
#include <qfileinfo.h>
#include <qpe/noahfileops.h>
#include <qpe/noahrootfs.h>
#define SE_HOST(path) NOAH_PATH_C(path)         // for the C library and CLucene
#ifdef NOAH_NO_SYNC
#define sync()
#endif
#else
#define SE_HOST(path) path
#endif

CL_NS_USE(index)
CL_NS_USE(util)
CL_NS_USE(search)
CL_NS_USE(document)
CL_NS_USE(queryParser)
CL_NS_USE(analysis)
CL_NS_USE2(analysis, standard)

#define FILE_MAXLEN     0x100000
#define REMAIN_MAGIC    0x55aa55aa
#define MAX_FILES       5000
#define MIN_FREE        (5 * 1024 * 1024)

// a file that is still to be done
struct fNStruct {
    std::string name;
    char mode;                  // 'a' add, 'd' delete, 'm' modified
};

// a file of the index
struct iFNStruct {
    std::string name;
    int mtime;
};

static const char *INDEX_USRDISK = "/mnt/UsrDisk/搜学/开放搜索/Index/";
static const char *INDEX_SD = "/mnt/mmc/搜学/开放搜索/Index/";
static const char *DISK_USR = "/mnt/UsrDisk/";
static const char *DISK_SD = "/mnt/mmc/";
static const char *REMAIN_FILE = "RemainSave.cfg";
#ifdef __mips__
#define SE_NUL                          // vendor: no place for the 0 at the end
#else
#define SE_NUL + 1
#endif

void *gpPDFHandler;
NSLD_GetText NSLD_Search_GetPDFText;
void *gpDOCHandler;
NSLD_GetText NSLD_Search_GetDOCText;
void *gpXLSHandler;
NSLD_GetText NSLD_Search_GetXLSText;
void *gpPPTHandler;
NSLD_GetText NSLD_Search_GetPPTText;
void *gpHTMHandler;
NSLD_GetText NSLD_Search_GetHTMText;
void *gpNWXHandler;
NSLD_GetText NSLD_Search_GetNWXText;

static std::vector<fNStruct> gFileList;
static int gThreadState;
#ifdef NOAH_HOST_PORT
static pthread_mutex_t gMutex = PTHREAD_MUTEX_INITIALIZER;      // there all the time
#else
static pthread_mutex_t gMutex;
#endif
static const char *gDiskPath;           // the disk that is being indexed
static int gTotalNum;
static bool gStop;
static bool gPause;
static pthread_t gThread;
#ifdef NOAH_HOST_PORT
static pthread_mutex_t gPauseMutex = PTHREAD_MUTEX_INITIALIZER; // for gThreadState and the two flags
static bool gStarted;                   // gThread has to be joined
#else
static pthread_mutex_t gPauseMutex;
#endif
static pthread_cond_t gPauseCond = PTHREAD_COND_INITIALIZER;

static void *indexThread(void *);

int getIndexThreadState()
{
    return gThreadState;
}

static bool isSDInserted()
{
#ifdef NOAH_HOST_PORT           // no card here
    return false;
#else
    char buf[8];
    FILE *fp = fopen("/proc/jz/mmc", "rb");
    if (NULL == fp) {
        printf("error: open '/proc/jz/mmc'file fail \n");
        return false;
    }
    if (6 != fread(buf, 1, 6, fp)) {
        printf("error: read sd file fail\n");
        fclose(fp);
        return false;
    }
    fclose(fp);
    buf[6] = 0;
    return strcmp(buf, "INSERT") == 0;
#endif
}

#ifdef NOAH_HOST_PORT
// Host: the same without the shell.  The files of the index are left out (vendor: only *.cfs).
static void findFiles(const char *path, std::vector<std::string> &files)
{
    QTextCodec *gbk = QTextCodec::codecForName("GBK");
    const QString index = gbk->toUnicode(strcmp(path, DISK_SD) == 0 ? INDEX_SD : INDEX_USRDISK);
    const QStringList found = noahFind(gbk->toUnicode(path), "*");
    for (QStringList::ConstIterator it = found.begin(); it != found.end(); ++it) {
        QFileInfo fi(*it);
        if (!(*it).startsWith(index) && fi.isFile() && !fi.isSymLink())
            files.push_back((const char *)gbk->fromUnicode(*it));
    }
    std::sort(files.begin(), files.end());
}

static int getFileNum(const char *path)
{
    std::vector<std::string> files;
    findFiles(path, files);
    return files.size() + 1;            // the caller takes one off, for the index
}

const char *noahLockDir()
{
    static const QCString dir(noahHostPathC("/tmp"));
    return dir;
}
#else
// number of files below path, by the shell
static int getFileNum(const char *path)
{
    char cmd[256];
    int num[5];
    char *tmp = tmpnam(NULL);
    sprintf(cmd, "ls %s -lR | grep '^-' |wc -l >%s", path, tmp);
    if (0 != system(cmd)) {
        printf("error: error command '%s'!\n", cmd);
        sprintf(cmd, "rm -f %s", tmp);
        system(cmd);
        return -1;
    }
    int sum = 0;
    FILE *fp = fopen(tmp, "r");
    if ( NULL != fp ) {
        int n = 0;
        char c;
        while ((c = fgetc(fp)) != EOF) {
            if (c < '0')
                break;
            if (c > '9')
                break;
            if (n == 5)
                break;
            num[n++] = c - '0';
        }
        for (int i = n - 1, j = 0; i >= 0; i--, j++)
            sum += num[j] * (int)pow(10, i);
    } else {
        printf("error: open '%s' error\n", tmp);
        sum = -1;
    }
#ifndef __mips__
    if (fp)
#endif
    fclose(fp);                 // vendor: also when fp is NULL
    remove(tmp);
    return sum;
}
#endif

static int getStatus(const char *disk, int *total, int *indexed);

#ifdef NOAH_HOST_PORT
// The vendor's end the thread of the caller when something takes too long, and use mutexes that
// the thread makes and destroys.
int NSLD_Search_NewIndex()
{
    if (gThreadState != NSLD_THREAD_NONE)
        return -1;
    if (gStarted)
        pthread_join(gThread, NULL);
    noahLockDir();
    // A lock can only be left from a program that was killed
    if (IndexReader::indexExists(SE_HOST(INDEX_USRDISK)) && IndexReader::isLocked(SE_HOST(INDEX_USRDISK)))
        IndexReader::unlock(SE_HOST(INDEX_USRDISK));
    gStop = gPause = false;
    gThreadState = NSLD_THREAD_RUN;
    gStarted = pthread_create(&gThread, NULL, indexThread, NULL) == 0;
    if (!gStarted)
        gThreadState = NSLD_THREAD_NONE;
    return gStarted ? 0 : -1;
}

int NSLD_Search_PauseIndex()
{
    gPause = true;
    for (int n = 0; n < 1000 && gThreadState == NSLD_THREAD_RUN; n++)
        usleep(10000);
    const bool running = gThreadState == NSLD_THREAD_RUN;
    gPause = false;
    return running ? -1 : 0;
}

int NSLD_Search_ContinueIndex()
{
    pthread_mutex_lock(&gPauseMutex);
    if (gThreadState == NSLD_THREAD_PAUSE) {
        gThreadState = NSLD_THREAD_RUN;
        pthread_cond_signal(&gPauseCond);
    }
    pthread_mutex_unlock(&gPauseMutex);
    return 0;
}

int NSLD_Search_StopIndex()
{
    if (!gStarted)
        return 0;
    gStop = true;
    NSLD_Search_ContinueIndex();
    pthread_join(gThread, NULL);
    gStarted = false;
    gStop = false;
    return 0;
}

// The thread waits for ContinueIndex or StopIndex.
static void pauseThread()
{
    pthread_mutex_lock(&gPauseMutex);
    gThreadState = NSLD_THREAD_PAUSE;
    while (gThreadState == NSLD_THREAD_PAUSE)
        pthread_cond_wait(&gPauseCond, &gPauseMutex);
    pthread_mutex_unlock(&gPauseMutex);
}
#else
int NSLD_Search_NewIndex()
{
    if (gThread != 0) {
        printf("error: Recreate thread!\n");
        return -1;
    }
    if (pthread_create(&gThread, NULL, indexThread, NULL) != 0) {
        printf("error: Create thread error!\n");
        return -1;
    }
    usleep(1000);
    int n = 40;
    do {
        if (getIndexThreadState() == NSLD_THREAD_RUN)
            break;
        usleep(1000);
    } while (--n);
    if (getIndexThreadState() != NSLD_THREAD_RUN)
        pthread_exit(NULL);
    printf("create thread ok! pid: %d\n", gThread);
    return 0;
}
int NSLD_Search_PauseIndex()
{
    if (getIndexThreadState() == NSLD_THREAD_RUN) {
        int n = 40;
        gPause = true;
        while (gPause) {
            usleep(100000);
            if (--n == 0)
                break;
        }
        if (gPause)
            return -1;
    }
    return 0;
}
int NSLD_Search_ContinueIndex()
{
    if (getIndexThreadState() == NSLD_THREAD_PAUSE) {
        int n = 40;
        pthread_cond_signal(&gPauseCond);
        do {
            if (getIndexThreadState() != NSLD_THREAD_PAUSE)
                break;
            usleep(100000);
        } while (--n);
        if (getIndexThreadState() == NSLD_THREAD_PAUSE) {
            printf("error: Continue Index fail\n");
            pthread_exit(NULL);         // vendor: ends the thread of the caller, not that of the index
        }
    }
    return 0;
}
int NSLD_Search_StopIndex()
{
    if (getIndexThreadState() != NSLD_THREAD_NONE) {
        int n = 100;
        gStop = true;
        if (getIndexThreadState() == NSLD_THREAD_PAUSE) {
            if (NSLD_Search_ContinueIndex() != 0) {
                printf("\n\n Continue Index Fail!\n\n");
                pthread_exit(NULL);
            }
        }
        while (1) {
            if (!gStop)
                break;
            if (getIndexThreadState() == NSLD_THREAD_NONE)
                break;
            usleep(100000);
            if (--n == 0) {
                if (gStop) {
                    printf("error: stop index fail\n");
                    pthread_exit(NULL);
                }
                return 0;
            }
        }
        gStop = false;
    }
    return 0;
}

#endif

static void toLower(char *s)
{
    if (s == NULL)
        return;
    for (int i = 0; s[i]; i++) {
        if (s[i] >= 'A' && s[i] <= 'Z')
            s[i] += 'a' - 'A';
    }
}

static int isTxtFile(const char *path)
{
    const char *p = strrchr(path, '/');
    if (p != NULL) {
        p = strrchr(p + 1, '.');
        if (p != NULL) {
            p++;
            char ext[strlen(p) SE_NUL];
            strcpy(ext, p);
            toLower(ext);
            return strcmp(ext, "txt") == 0;
        }
    }
    return 0;
}

static void optimizeIndex(const char *path)
{
    if (IndexReader::indexExists(SE_HOST(path))) {
        SimpleAnalyzer an;
        if (IndexReader::isLocked(SE_HOST(path))) {
            printf("Index was locked... unlocking it.\n");
            IndexReader::unlock(SE_HOST(path));
        }
        IndexWriter *writer = _CLNEW IndexWriter(SE_HOST(path), &an, false);
        writer->optimize();
        writer->close();
        _CLDELETE(writer);
        sync();
    }
}

// The list of the files that are left, for the next start.
static int saveRemain(const char *path, std::vector<fNStruct> list)
{
#ifdef NOAH_HOST_PORT           // not through a second file
    char file[strlen(path) + strlen(REMAIN_FILE) + 1];
    strcpy(file, path);
    strcat(file, REMAIN_FILE);
    FILE *fp = fopen(SE_HOST(file), "wb");
    if (fp == NULL)
        return -1;
    const int head[3] = { REMAIN_MAGIC, gTotalNum, (int)list.size() };
    fwrite(head, sizeof(head), 1, fp);
    for (unsigned int i = 0; i < list.size(); i++) {
        fwrite(list[i].name.c_str(), list[i].name.length() + 1, 1, fp);
        fputc(list[i].mode, fp);
    }
    const bool bad = ferror(fp);
    if (fclose(fp) != 0 || bad) {
        remove(SE_HOST(file));
        return -1;
    }
    return 0;
#else
    char *tmp = tmpnam(NULL);
    if (tmp == NULL) {
        printf("error: Ram full!\n");
        return -1;
    }
    char cmd[256];
    FILE *fp = fopen(tmp, "wb");
    if (fp == NULL) {
        char cmd[256];
        sprintf(cmd, "rm -rf %s", tmp);
        system(cmd);
        printf("error: open '%s' fail\n", tmp);
        return -1;
    }
    int magic = REMAIN_MAGIC;
    int n;
    if (1 != fwrite(&magic, 4, 1, fp))
        {
        fclose(fp);
        char cmd[256];
        sprintf(cmd, "rm -rf %s", tmp);
        system(cmd);
        printf("error: write '%s' fail!\n", tmp);
        return -1;
    }

    if (1 != fwrite(&gTotalNum, 4, 1, fp))
        {
        fclose(fp);
        char cmd[256];
        sprintf(cmd, "rm -rf %s", tmp);
        system(cmd);
        printf("error: write '%s' fail!\n", tmp);
        return -1;
    }

    n = list.size();
    if (1 != fwrite(&n, 4, 1, fp))
        {
        fclose(fp);
        char cmd[256];
        sprintf(cmd, "rm -rf %s", tmp);
        system(cmd);
        printf("error: write '%s' fail!\n", tmp);
        return -1;
    }

    for (int i = 0; i < n; i++) {
        const char *name = list[i].name.c_str();
        if (1 != fwrite(name, strlen(name) + 1, 1, fp))
            {
        fclose(fp);
        char cmd[256];
        sprintf(cmd, "rm -rf %s", tmp);
        system(cmd);
        printf("error: write '%s' fail!\n", tmp);
        return -1;
    }

        char mode[2] = { 0 };
        mode[0] = list[i].mode;
        if (1 != fwrite(mode, 1, 1, fp))
            {
        fclose(fp);
        char cmd[256];
        sprintf(cmd, "rm -rf %s", tmp);
        system(cmd);
        printf("error: write '%s' fail!\n", tmp);
        return -1;
    }

    }
    fclose(fp);
        char file[strlen(path) + strlen(REMAIN_FILE) SE_NUL];
        strcpy(file, path);
        strcat(file, REMAIN_FILE);
        sprintf(cmd, "cp %s %s", tmp, file);
        system(cmd);
        system("cat /proc/jz/ssfdc");           // writes the flash's cache back
        sprintf(cmd, "rm -rf %s", tmp);
        system(cmd);
        return 0;
#endif
}

static std::wstring utf8ToWString(const char *s)
{
    const char *end = s + strlen(s);
    std::wstring ret;
    if (s < end) {
        ret.reserve((end - s) * 3);
        wchar_t wc = 0;
        char n = 0;
        for (; s < end; ++s) {
            char c = *s;
            if (n-- == 0) {
                if ((c & 0xe0) == 0xc0) {
                    wc = c & 0x1f;
                    n = 0;
                } else if ((c & 0xf0) == 0xe0) {
                    wc = c & 0x0f;
                    n = 1;
                } else if ((c & 0xf8) == 0xf0) {
                    wc = c & 0x07;
                    n = 2;
                } else {
                    ret.push_back((wc << 6) + (c & 0x7f));
                    wc = 0;
                    n = 0;
                }
            } else {
                wc = (wc << 6) + (c & 0x3f);
            }
        }
    }
    return ret;
}

static std::string wcharToUtf8(const wchar_t *s)
{
    const wchar_t *end = s + wcslen(s);
    std::string ret;
    ret.reserve((int)((end - s) * 1.5));
    for (; s < end; ++s) {
        wchar_t c = *s;
        if (c < 0x80) {
            ret.push_back(c);
        } else if (c < 0x800) {
            ret.push_back(0xc0 | (c >> 6));
            ret.push_back(0x80 | (c & 0x3f));
        } else if (c <= 0xffff) {
            ret.push_back(0xe0 | (c >> 12));
            ret.push_back(0x80 | ((c >> 6) & 0x3f));
            ret.push_back(0x80 | (c & 0x3f));
        }
    }
    return ret;
}

static int addFile(const char *path, IndexWriter *writer)
{
    printf("Add file: %s\n", path);
    Document *doc = _CLNEW Document();
    {
        QString str("");
        str += QTextCodec::codecForName("GBK")->toUnicode(path);
        char *utf8 = qstrdup(str.utf8());
        std::wstring ws = utf8ToWString(utf8);
        doc->add(*_CLNEW Field(_T("path"), ws.c_str(), Field::STORE_YES | Field::INDEX_UNTOKENIZED));
        delete[] utf8;
    }
    {
        const char *name = strrchr(path, '/') + 1;
        QString str = QTextCodec::codecForName("GBK")->toUnicode(name);
        char *utf8 = qstrdup(str.utf8());
        std::wstring ws = utf8ToWString(utf8);
        doc->add(*_CLNEW Field(_T("file"), ws.c_str(), Field::STORE_YES | Field::INDEX_TOKENIZED));
        delete[] utf8;
    }
    int type = isTxtFile(path);
    if (type != 0) {
        struct stat st;
        if (stat(SE_HOST(path), &st) == 0) {
            TCHAR *time = DateField::timeToString(st.st_mtime);         // vendor: never freed
            doc->add(*Field::Keyword(_T("modified"), time));
#ifndef __mips__
            _CLDELETE_CARRAY(time);
#endif
        }
#ifdef NOAH_HOST_PORT
        static unsigned char buf[FILE_MAXLEN];  // only one thread; its stack may be small
        buf[0] = buf[1] = buf[2] = 0;
#else
        unsigned char buf[FILE_MAXLEN] = "";
#endif
        if (type == 1) {
            FILE *fp = fopen(SE_HOST(path), "rb");
            if (fp == NULL) {
                printf("error: open file '%s' fail\n", path);
            } else {
                int n = fread(buf, 1, FILE_MAXLEN - 2, fp);
                buf[n] = 0;
                buf[n + 1] = 0;
                fclose(fp);
            }
        }
        std::wstring ws;
        if ((buf[0] == 0xff && buf[1] == 0xfe)
            || (buf[0] == 0xfe && buf[1] == 0xff)) {
            printf("this is unicode file!\n");
            unsigned char bom = buf[0];
            QChar *uni = new QChar[FILE_MAXLEN / 2];
            if (uni == NULL) {
                printf("error: no Enough Memory!\n");
                return -1;                                              // vendor: doc is not freed
            }
            const char *p = (const char *)buf + 2;
            int i;
            for (i = 0; i < FILE_MAXLEN / 2; i++) {
                if (p[2 * i] == 0 && p[2 * i + 1] == 0)
                    break;
                unsigned short uc;
                if (bom == 0xfe)
                    uc = ((unsigned char)p[2 * i] << 8) | (unsigned char)p[2 * i + 1];
                else
                    uc = (unsigned char)p[2 * i] | ((unsigned char)p[2 * i + 1] << 8);
                uni[i] = uc;
            }
            QString str(uni, i);
            char *utf8 = qstrdup(str.utf8());
            ws = utf8ToWString(utf8);
            delete[] uni;
            delete[] utf8;
        } else if (buf[0] == 0xef && buf[1] == 0xbb && buf[2] == 0xbf) {
            printf("this is utf8 file!\n");
            ws = utf8ToWString((const char *)buf + 3);
        } else {
            QString str("");
            str += QTextCodec::codecForName("GBK")->toUnicode((const char *)buf);
            char *utf8 = qstrdup(str.utf8());
            ws = utf8ToWString(utf8);
            delete[] utf8;
        }
        doc->add(*_CLNEW Field(_T("contents"), ws.c_str(), Field::STORE_NO | Field::INDEX_TOKENIZED));
    }
    writer->addDocument(doc);
    _CLDELETE(doc);
    return 0;
}

int NSLD_Search_IndexStatus(NSLD_IndexStatus *status)
{
    int total1 = -1, total2 = -1, indexed1 = -1, indexed2 = -1;
    int r1 = getStatus(DISK_USR, &total1, &indexed1);
    int r2 = getStatus(DISK_SD, &total2, &indexed2);
    if (r1 == 0 && r2 == 0) {
        int total = total1 + total2;
        if (total == 0) {
            if (indexed1 != 0 || indexed2 != 0)
                printf("have been indexed file num error!\n");
            status->usrDisk = 0;
            status->sd = 0;
            status->percent = 0;
        } else {
            status->usrDisk = indexed1;
            status->sd = indexed2;
            status->percent = (indexed1 + indexed2) * 100 / total;
        }
        return 0;
    }
    return -1;
}

static bool isInterpunction(const char *s, int len)
{
    for (int i = 0; i < len; i++) {
        unsigned char c = s[i];
        if (!((c >= ' ' && c <= '/') || (c >= ':' && c <= '@') || (c >= '[' && c <= '`') || (c >= '{' && c <= '~')))
            return false;
    }
    return true;
}

int NSLD_Search_MFSearchFiles(const char *querytext, const int *iField, std::vector<std::string> &files)
{
    int ret = 0;
    int64_t start = Misc::currentTimeMillis();
    int len = strlen(querytext);
    if (len == 0) {
        printf("error: parameter(querytext) error!\n");
        return 0;
    }
    if (isInterpunction(querytext, len)) {
        printf("error: querytext is all interpunction\n");
        return 0;
    }
    int n;
    for (int i = 0; ; i++) {
        if (iField[i] == NSLD_FIELD_END) {
            n = i;
            break;
        }
        if (iField[i] != NSLD_FIELD_FILE && iField[i] != NSLD_FIELD_CONTENTS) {
            printf("error: parameter(iField) error!\n");
            return -1;
        }
    }
    n++;
    try {
        bool usr, sd;
        usr = (IndexReader::indexExists(SE_HOST(INDEX_USRDISK)) && !IndexReader::isLocked(SE_HOST(INDEX_USRDISK))) ? true : false;
        sd = (IndexReader::indexExists(SE_HOST(INDEX_SD)) && !IndexReader::isLocked(SE_HOST(INDEX_SD))) ? true : false;
#ifndef __mips__                // vendor: goes on without any index
        if (!usr && !sd)
            return 0;
#endif
        std::wstring query = utf8ToWString(querytext);
        const TCHAR *fields[n];
        for (int i = 0; i < n; i++) {
            switch (iField[i]) {
            case NSLD_FIELD_FILE:
                fields[i] = _T("file");
                break;
            case NSLD_FIELD_CONTENTS:
                fields[i] = _T("contents");
                break;
            default:
                printf("error: invalid search field!\n");
            case NSLD_FIELD_END:
                fields[i] = NULL;
                break;
            }
        }
        StandardAnalyzer an;
        Query *q = MultiFieldQueryParser::parse(query.c_str(), fields, &an);
        if (NULL == q) {
            printf("error: NULL==q\n");
            return -1;
        }
        Searchable *searchers[3];
        searchers[0] = NULL;
        searchers[1] = NULL;
        searchers[2] = NULL;
        if (usr) {
            searchers[0] = _CLNEW IndexSearcher(SE_HOST(INDEX_USRDISK));
            if (sd)
                searchers[1] = _CLNEW IndexSearcher(SE_HOST(INDEX_SD));
        } else if (sd) {
            searchers[0] = _CLNEW IndexSearcher(SE_HOST(INDEX_SD));
        }
        MultiSearcher searcher(searchers);
        Hits *h = searcher.search(q);
        if (NULL == h) {
            printf("error: NULL==h\n");
            return -1;
        }
        int num = h->length();
        printf("search result: %d\n", num);
        for (int i = 0; i < num; i++) {
            Document &doc = h->doc(i);
            std::string utf8 = wcharToUtf8(doc.get(_T("path")));
            QString str = QString::fromUtf8(utf8.c_str());
            char *name = qstrdup(QTextCodec::codecForName("GBK")->fromUnicode(str));
            files.push_back(name);
            delete[] name;
        }
        _CLDELETE(h);
        _CLDELETE(q);
        searcher.close();
        for (int i = 0; i < 3; i++) {
            _CLDELETE(searchers[i]);
            searchers[i] = NULL;
        }
        ret = 0;
    } catch (CLuceneError &e) {
        printf(e.what());
        ret = -1;
    } catch (...) {
        printf("Unknown error\n");
        ret = -1;
    }
    printf("\n\n Search took: %ld ms.\n", Misc::currentTimeMillis() - start);
    return ret;
}

int NSLD_Search_GetIndexFiles(unsigned short disk, std::vector<std::string> &files)
{
    const char *path;
    switch (disk) {
    case NSLD_INDEX_USRDISK:
        path = INDEX_USRDISK;
        break;
    case NSLD_INDEX_SD:
        path = INDEX_SD;
        break;
    default:
        path = INDEX_USRDISK;
        break;
    }
    if (!IndexReader::indexExists(SE_HOST(path))) {
        files.clear();
        return 0;
    }
    if (IndexReader::isLocked(SE_HOST(path))) {
        printf("index was Locked!\n");
        if (getIndexThreadState() != NSLD_THREAD_RUN)
            IndexReader::unlock(SE_HOST(path));
        files.clear();
        return -1;
    }
    int ret = 0;
    IndexReader *reader = NULL;
    try {
        reader = IndexReader::open(SE_HOST(path));
        int n = reader->numDocs();
        for (int i = 0; i < n; i++) {
            Document *doc = reader->document(i);
            std::string utf8 = wcharToUtf8(doc->get(_T("path")));
            QString str = QString::fromUtf8(utf8.c_str());
            QCString gbk = QTextCodec::codecForName("GBK")->fromUnicode(str);
            char *name = qstrdup(gbk);
            files.push_back(name);
            delete[] name;
            _CLDELETE(doc);
        }
        ret = 0;
    } catch (CLuceneError &e) {
        printf(e.what());
        ret = -1;
    } catch (...) {
        printf("Unknown error\n");
        ret = -1;
    }
#ifndef __mips__
    if (reader == NULL)
        return ret;
#endif
    reader->close();            // vendor: also when open() failed and reader is NULL
    _CLDELETE(reader);
    return ret;
}

#ifndef NOAH_HOST_PORT           // see above
static void sortNames(char *names[], int n)
{
    int i, j, k;
    char *t;
    for (i = 0; i < n - 1; i++) {
        k = i;
        for (j = i + 1; j < n; j++)
            if (strcmp(names[k], names[j]) > 0)
                k = j;
        if (k != i) {
            t = names[i];
            names[i] = names[k];
            names[k] = t;
        }
    }
}

// all files below path, sorted by strcmp(); the files of the index itself are left out
static void findFiles(const char *path, std::vector<std::string> &files)
{
    char cmd[256];
    char file[256];
    char *names[MAX_FILES];
    char *tmp = tmpnam(NULL);
    sprintf(cmd, "find %s -type f >%s", path, tmp);
    if (0 != system(cmd)) {
        printf("error: error command '%s'!\n", cmd);
        sprintf(cmd, "rm -f %s", tmp);
        system(cmd);
        return;
    }
    FILE *fp = fopen(tmp, "r");
    if (fp == NULL) {
        printf("error: open '%s' fail!\n", tmp);
        remove(tmp);
        return;
    }
    int n = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        if (fgets(cmd, 256, fp) == NULL)
            break;
        int len = strlen(cmd);
        char *e = cmd + len;
        e[-1] = 0;
        strcpy(file, cmd);
        char *p = strrchr(file, '.');
        if (p != NULL && strcmp(p + 1, "cfs") == 0) {
            p = strrchr(file, '/');
            if (p != NULL) {
                file[p - file + 1] = 0;
                if (strcmp(path, DISK_SD) == 0) {
                    if (strcmp(file, INDEX_SD) == 0)
                        continue;
                } else {
                    if (strcmp(file, INDEX_USRDISK) == 0)
                        continue;
                }
            }
        }
        char *name = (char *)malloc(len);
        if (name == NULL) {
            printf("error: no Enough Memory!\n");
            break;
        }
        strcpy(name, cmd);
        names[n] = name;
        n++;
    }
    fclose(fp);
    remove(tmp);
    sortNames(names, n);
    for (int i = 0; i < n; i++) {
        files.push_back(names[i]);
        free(names[i]);
    }
}
#endif

// Reads what saveRemain() wrote.
static int loadRemain(const char *file, std::vector<fNStruct> &list, int *total)
{
    if (access(SE_HOST(file), F_OK) != 0)
        return -1;
    FILE *fp = fopen(SE_HOST(file), "rb");
    if (fp == NULL) {
        printf("open '%s' fail\n", file);
        remove(SE_HOST(file));
        return -1;
    }
    int magic = 0;
    if (!fread(&magic, 4, 1, fp)) {
        printf("error: read '%s' error!\n", file);
        fclose(fp);
        remove(SE_HOST(file));
        return -1;
    }
    if (magic != REMAIN_MAGIC) {
        printf("error: '%s' error!\n", file);
        fclose(fp);
        remove(SE_HOST(file));
        return -1;
    }
    if (!fread(total, 4, 1, fp)) {
        printf("error: read '%s' error!\n", file);
        fclose(fp);
        remove(SE_HOST(file));
        return -1;
    }
    int n = 0;
    if (!fread(&n, 4, 1, fp)) {
        printf("error: read '%s' error!\n", file);
        fclose(fp);
        remove(SE_HOST(file));
        return -1;
    }
    char *pstr = new char[FILE_MAXLEN];
    if (pstr == NULL) {
        printf("error: no Enough Memory!\n");
        fclose(fp);
        return -1;
    }
    int full = fread(pstr, FILE_MAXLEN - 1, 1, fp);
    fclose(fp);
    pstr[FILE_MAXLEN - 1] = 0;
    if (full)
        printf("file too length!\n");
    {
        fNStruct fn;
        char *curP = pstr;
        for (int i = 0; i < n; i++) {
            int len = strlen(curP);
            if (FILE_MAXLEN - 3 <= (curP - pstr) + len) {
                printf("error: FILE_MAXLEN<= (curP-pstr)+strlen(curP)\n");
                delete[] pstr;
                return -1;
            }
            fn.name = curP;
            curP = len + curP + 1;
            fn.mode = *curP;
            curP++;
            list.push_back(fn);
        }
        delete[] pstr;
    }
    return 0;
}

static int getIndexFiles(const char *path, std::vector<iFNStruct> &list)
{
    list.clear();
    if (!IndexReader::indexExists(SE_HOST(path)))
        return 0;
    if (IndexReader::isLocked(SE_HOST(path))) {
        printf("index was Locked!\n");
        IndexReader::unlock(SE_HOST(path));
        return -1;
    }
    IndexReader *reader = IndexReader::open(SE_HOST(path));
    int n = reader->numDocs();
    int time = 0;               // vendor: a file without "modified" gets the time of the one before it
    for (int i = 0; i < n; i++) {
        Document *doc = reader->document(i);
        std::string utf8 = wcharToUtf8(doc->get(_T("path")));
        QString str = QString::fromUtf8(utf8.c_str());
        QCString gbk = QTextCodec::codecForName("GBK")->fromUnicode(str);
        char *name = qstrdup(gbk);
        if (isTxtFile(name))
            time = DateField::stringToTime(doc->get(_T("modified")));
        iFNStruct fn;
        fn.name = name;
        fn.mtime = time;
        list.push_back(fn);
        _CLDELETE(doc);
        delete[] name;
    }
    reader->close();
    _CLDELETE(reader);
    return 0;
}

// vendor: with an empty list the first turn reads list[-1]
#ifdef NOAH_HOST_PORT
static int findName(const std::string &name, const std::vector<std::string> &list)      // no copies
{
    if (list.empty())
        return -1;
#else
static int findName(std::string name, std::vector<std::string> list)
{
#ifndef __mips__
    if (list.empty())
        return -1;
#endif
#endif
    int low = 0;
    int high = list.size() - 1;
    int mid = low + (high - low) / 2 + (high - low) % 2;
    while (1) {
        int r = name.compare(list[mid]);
        if (r == 0)
            return mid;
        if (r < 0) {
            if (mid == low)
                return -1;
            high = mid - 1;
        } else {
            if (mid == high)
                return -1;
            low = mid + 1;
        }
        mid = low + (high - low) / 2 + (high - low) % 2;
    }
}

// The difference between the files of the disk (sorted) and those of the index.
static void compareFiles(std::vector<std::string> files, std::vector<iFNStruct> indexed, std::vector<fNStruct> &list)
{
    int filesNum = files.size();
    int indexedNum = indexed.size();
    int found[filesNum];
    int num = 0;
    std::string name = "";
    for (int i = 0; i < indexedNum; i++) {
        name = indexed[i].name;
        int pos = findName(name, files);
        if (pos < 0) {
            fNStruct fn;
            fn.name = name;
            fn.mode = 'd';
            list.push_back(fn);
        } else {
            int k = num - 1;
            num++;
            for (; k >= 0; k--) {
                if (found[k] < pos) {
                    found[k + 1] = pos;
                    break;
                }
                found[k + 1] = found[k];
            }
            if (k < 0)
                found[0] = pos;
            if (isTxtFile(name.c_str())) {
                struct stat st;
                if (stat(SE_HOST(name.c_str()), &st) == 0 && st.st_mtime != indexed[i].mtime) {
                    fNStruct fn;
                    fn.name = name;
                    fn.mode = 'm';
                    list.push_back(fn);
                }
            }
        }
    }
    int j = 0;
    for (int i = 0; i < num; i++) {
        for (; j < found[i]; j++) {
            fNStruct fn;
            fn.name = files[j];
            fn.mode = 'a';
            list.push_back(fn);
        }
        j++;
    }
    for (; j < filesNum; j++) {
        fNStruct fn;
        fn.name = files[j];
        fn.mode = 'a';
        list.push_back(fn);
    }
}

// done: files of the disk, indexed: those of the index
static int getStatus(const char *disk, int *total, int *indexed)
{
    bool sd = false;
    if (strcmp(disk, DISK_SD) == 0) {
        if (!isSDInserted()) {
            *total = 0;
            *indexed = 0;
            return 0;
        }
        sd = true;
    }
#ifdef NOAH_HOST_PORT
    pthread_mutex_lock(&gMutex);
#else
    if (gThreadState != NSLD_THREAD_NONE)
        pthread_mutex_lock(&gMutex);
#endif
    if (getIndexThreadState() != NSLD_THREAD_NONE && gDiskPath != NULL && strcmp(gDiskPath, disk) == 0) {
        *total = gTotalNum;
        *indexed = *total - gFileList.size();
    } else {
        const char *path = sd ? INDEX_SD : INDEX_USRDISK;
        std::vector<fNStruct> list;
        char file[strlen(path) + strlen(REMAIN_FILE) SE_NUL];
        strcpy(file, path);
        strcat(file, REMAIN_FILE);
        if (loadRemain(file, list, total) == 0) {
            *indexed = *total - list.size();
            list.clear();
        } else {
            list.clear();
            const char *path = sd ? INDEX_SD : INDEX_USRDISK;
            if (IndexReader::indexExists(SE_HOST(path))) {
                IndexReader *reader = NULL;
                try {
                    if (IndexReader::isLocked(SE_HOST(path))) {
                        printf("Index was locked... unlocking it.\n");
                        IndexReader::unlock(SE_HOST(path));
                    }
                    reader = IndexReader::open(SE_HOST(path));
                } catch (...) {
                    char cmd[256];
                    printf("Index file error!\n deleting...\n");
#ifdef NOAH_HOST_PORT
                    noahRemove(QTextCodec::codecForName("GBK")->toUnicode(path));
#else
                    sprintf(cmd, "rm -r %s", path);
                    system(cmd);
#endif
                }
                if (reader != NULL) {
#ifdef NOAH_HOST_PORT       // the vendor's ends the program at an error here
                    *indexed = 0;
                    try {
                        *indexed = reader->numDocs();
                        reader->close();
                    } catch (...) {
                        printf("Index file error!\n");
                    }
#else
                    *indexed = reader->numDocs();
                    reader->close();
#endif
                    _CLDELETE(reader);
                    *total = getFileNum(disk) - 1;
                    if (*total < 0 || *total < *indexed)
                        *total = *indexed;
                    goto end;
                }
            }
            *indexed = 0;
            *total = getFileNum(disk);
            if (*total < 0)
                *total = 0;
end:        ;
        }
    }
#ifdef NOAH_HOST_PORT
    pthread_mutex_unlock(&gMutex);
#else
    if (gThreadState != NSLD_THREAD_NONE)
        pthread_mutex_unlock(&gMutex);
#endif
    return 0;
}


// adds the files of the list with this mode ('a', 'm') to the index
static int addFiles(const char *path, std::vector<fNStruct> &list, char mode)
{
    printf("'%c' start.\n indexPath: %s\n", mode, path);
    int64_t start = Misc::currentTimeMillis();
    if (gThreadState == NSLD_THREAD_RUN && list.size() > 0) {
        StandardAnalyzer an;
        IndexWriter *writer;
        if (IndexReader::indexExists(SE_HOST(path))) {
            if (IndexReader::isLocked(SE_HOST(path))) {
                printf("Index was locked... unlocking it.\n");
                IndexReader::unlock(SE_HOST(path));
            }
            writer = _CLNEW IndexWriter(SE_HOST(path), &an, false);
        } else {
            writer = _CLNEW IndexWriter(SE_HOST(path), &an, true);
        }
        writer->setMaxFieldLength(10000);
        std::string name = "";
        unsigned int i = 0;
        unsigned int count = 0;
        while (1) {
            if (gStop) {
                writer->optimize();
                writer->close();
                _CLDELETE(writer);
                sync();
                const char *save;
                if (strcmp(path, INDEX_SD) == 0)
                    save = INDEX_SD;
                else
                    save = INDEX_USRDISK;
                saveRemain(save, gFileList);
#ifdef NOAH_HOST_PORT
                return 1;               // the state changes at the end of the thread
#else
                gThreadState = NSLD_THREAD_NONE;
                gStop = false;
                return 0;
#endif
            }
            if (gPause) {
                writer->optimize();
                writer->close();
                _CLDELETE(writer);
                sync();
#ifdef NOAH_HOST_PORT
                pauseThread();
#else
                gThreadState = NSLD_THREAD_PAUSE;
                gPause = false;
                pthread_cond_wait(&gPauseCond, &gPauseMutex);       // vendor: the mutex is not locked
                gThreadState = NSLD_THREAD_RUN;
#endif
                if (IndexReader::indexExists(SE_HOST(path))) {
                    if (IndexReader::isLocked(SE_HOST(path))) {
                        printf("Index was locked... unlocking it.\n");
                        IndexReader::unlock(SE_HOST(path));
                    }
                    writer = _CLNEW IndexWriter(SE_HOST(path), &an, false);
                } else {
                    writer = _CLNEW IndexWriter(SE_HOST(path), &an, true);
                }
                writer->setMaxFieldLength(10000);
                count = 0;
                continue;
            }
            if (i >= list.size())
                break;
            if (list[i].mode != mode) {
                i++;
                continue;
            }
            if (count >= 10)
                count = 0;
            if (count == 0) {
                struct statfs sf;
                if (statfs(SE_HOST(gDiskPath), &sf) != 0)
                    break;
                if ((unsigned long long)sf.f_bfree * sf.f_bsize < MIN_FREE)
                    break;
            }
            count++;
            name = list[i].name;
            pthread_mutex_lock(&gMutex);
            list.erase(list.begin() + i);
            pthread_mutex_unlock(&gMutex);
            addFile(name.c_str(), writer);
        }
        writer->optimize();
        writer->close();
        _CLDELETE(writer);
        sync();
    }
    printf("Indexing took: %ld ms.\n\n", Misc::currentTimeMillis() - start);
    printf("'%c' end.\n indexPath: %s\n", mode, path);
    return 0;
}

// Takes the files with 'd' and 'm' out of the index.
static int deleteFiles(const char *path, std::vector<fNStruct> &list)
{
    printf("delete start.\n indexPath: %s\n", path);
    if (!IndexReader::indexExists(SE_HOST(path))) {
        pthread_mutex_lock(&gMutex);
        list.clear();
        pthread_mutex_unlock(&gMutex);
        return -1;
    }
    int64_t start = Misc::currentTimeMillis();
    if (gThreadState == NSLD_THREAD_RUN && list.size() > 0) {
        if (IndexReader::isLocked(SE_HOST(path))) {
            printf("Index was locked... unlocking it.\n");
            IndexReader::unlock(SE_HOST(path));
        }
        IndexReader *reader = IndexReader::open(SE_HOST(path));
        printf("Max Docs: %d\n", reader->maxDoc());
        printf("Valid Docs: %d\n", reader->numDocs());
        std::string name = "";
        unsigned int i = 0;
        while (1) {
            if (gStop) {
                reader->close();
                _CLDELETE(reader);
                optimizeIndex(path);
                const char *save;
                if (strcmp(path, INDEX_SD) == 0)
                    save = INDEX_SD;
                else
                    save = INDEX_USRDISK;
                saveRemain(save, gFileList);
#ifdef NOAH_HOST_PORT
                return 1;               // the state changes at the end of the thread
#else
                gThreadState = NSLD_THREAD_NONE;
                gStop = false;
                return 0;
#endif
            }
            if (gPause) {
                reader->close();
                _CLDELETE(reader);
                optimizeIndex(path);
#ifdef NOAH_HOST_PORT
                pauseThread();
#else
                gThreadState = NSLD_THREAD_PAUSE;
                gPause = false;
                pthread_cond_wait(&gPauseCond, &gPauseMutex);
                gThreadState = NSLD_THREAD_RUN;
#endif
                if (!IndexReader::indexExists(SE_HOST(path))) {
                    pthread_mutex_lock(&gMutex);
                    list.clear();
                    pthread_mutex_unlock(&gMutex);
                    return -1;
                }
                if (IndexReader::isLocked(SE_HOST(path))) {
                    printf("Index was locked... unlocking it.\n");
                    IndexReader::unlock(SE_HOST(path));
                }
                reader = IndexReader::open(SE_HOST(path));
                continue;
            }
            if (i >= list.size())
                break;
            if (list[i].mode == 'a') {
                printf("why do exist add mode?\n");
                i++;
                continue;
            }
            name = list[i].name;
            if (list[i].mode == 'd') {
                pthread_mutex_lock(&gMutex);
                list.erase(list.begin() + i);
                pthread_mutex_unlock(&gMutex);
            } else {
                i++;
            }
            const char *file = name.c_str();
            QString str("");
            str = QTextCodec::codecForName("GBK")->toUnicode(file);
            char *utf8 = qstrdup(str.utf8());
            std::wstring ws = utf8ToWString(utf8);
            Term *term = _CLNEW Term(_T("path"), ws.c_str());
            if (NULL == term) {
                _tprintf(_T("not found file: %s\n"), ws.c_str());
            } else {
                int n = reader->deleteDocuments(term);
                printf("delte file: %s id = %d\n", name.c_str(), n);
                _CLDELETE(term);
                printf("Max Docs: %d\n", reader->maxDoc());
                printf("Valid Docs: %d\n", reader->numDocs());
            }
            delete[] utf8;
        }
        reader->close();
        _CLDELETE(reader);
        optimizeIndex(path);
    }
    printf("Indexing took: %ld ms.\n\n", Misc::currentTimeMillis() - start);
    printf("delete end.\n indexPath: %s\n", path);
    return 0;
}

static int indexDisk(const char *disk)
{
    char cmd[256];
    bool sd;
    if (strcmp(disk, DISK_SD) != 0) {
        sprintf(cmd, "mkdir -p %s", INDEX_USRDISK);
        sd = false;
    } else {
        sprintf(cmd, "mkdir -p %s", INDEX_SD);
        sd = true;
    }
#ifdef NOAH_HOST_PORT
    if (noahMakeDirs(QTextCodec::codecForName("GBK")->toUnicode(sd ? INDEX_SD : INDEX_USRDISK)) != 0) {
        printf("mkdir indexpath fail!\n");
#else
    if (0 != system(cmd)) {
        printf("mkdir indexpath fail!\n");
#endif
        return -1;
    }
    pthread_mutex_lock(&gMutex);
    gDiskPath = disk;
    gFileList.clear();
    strcpy(cmd, sd ? INDEX_SD : INDEX_USRDISK);
    strcat(cmd, REMAIN_FILE);
    if (loadRemain(cmd, gFileList, &gTotalNum) == 0) {
        remove(SE_HOST(cmd));
    } else {
        gFileList.clear();
        std::vector<std::string> files;
        findFiles(disk, files);
        gTotalNum = files.size();
        std::vector<iFNStruct> indexed;
        // vendor bug: at a damaged index getIndexFiles() throws while gMutex is held; indexThread() catches it and locks
        // gMutex again, so the thread and every later getStatus() wait for ever
        int r;
#ifdef NOAH_HOST_PORT       // the vendor's keeps the lock at a damaged index: the program hangs
        try {
            r = getIndexFiles(sd ? INDEX_SD : INDEX_USRDISK, indexed);
        } catch (...) {
            pthread_mutex_unlock(&gMutex);
            throw;
        }
#else
        if (sd)
            r = getIndexFiles(INDEX_SD, indexed);
        else
            r = getIndexFiles(INDEX_USRDISK, indexed);
#endif
        if (r != 0) {
            pthread_mutex_unlock(&gMutex);
            return -1;
        }
        compareFiles(files, indexed, gFileList);
    }
    pthread_mutex_unlock(&gMutex);
    printf("Total File: %ld\n", gFileList.size());
    if (gFileList.size() == 0)
        return 0;
    const char *path = sd ? INDEX_SD : INDEX_USRDISK;
#ifdef NOAH_HOST_PORT
    int r = addFiles(path, gFileList, 'a');
    if (r == 0)
        r = deleteFiles(path, gFileList);
    if (r == 0)
        r = addFiles(path, gFileList, 'm');
    return r;
#else
    if (addFiles(path, gFileList, 'a') != 0)
        return -1;
    if (deleteFiles(path, gFileList) != 0)
        return -1;
    if (addFiles(path, gFileList, 'm') != 0)
        return -1;
#endif
    return 0;
}

static void *indexThread(void *)
{
    int ret;
#ifdef NOAH_HOST_PORT
    pthread_mutex_lock(&gMutex);
    gFileList.clear();
    pthread_mutex_unlock(&gMutex);
#else
    pthread_mutex_init(&gMutex, NULL);
    pthread_mutex_init(&gPauseMutex, NULL);
    pthread_cond_init(&gPauseCond, NULL);
    gThreadState = NSLD_THREAD_NONE;
    gStop = false;
    gPause = false;
    gFileList.clear();
    gThreadState = NSLD_THREAD_RUN;
#endif
    gDiskPath = NULL;
    gTotalNum = 0;
#ifdef NOAH_HOST_PORT
    bool again = true;
start:
#endif
    try {
        ret = 0;
        if (indexDisk(DISK_USR) != 0) {
            ret = -1;
        } else if (gThreadState != NSLD_THREAD_NONE && isSDInserted()) {
            printf("\n\n当前磁盘路径为SD卡\n");
            if (indexDisk(DISK_SD) != 0)
                ret = -1;
        }
    } catch (CLuceneError &e) {
#ifdef NOAH_HOST_PORT
        printf("%s\n", e.what());
        ret = -2;
    } catch (...) {
        printf("Unknown error\n");
        ret = -2;
#else
        printf(e.what());
        ret = -1;
    } catch (...) {
        printf("Unknown error\n");
        ret = -1;
#endif
    }
#ifdef NOAH_HOST_PORT
    if (ret == -2 && again && gDiskPath) {      // a damaged index: a new one, as getStatus() has it
        again = false;
        printf("Index file error!\n deleting...\n");
        pthread_mutex_lock(&gMutex);
        noahRemove(QTextCodec::codecForName("GBK")->toUnicode(strcmp(gDiskPath, DISK_SD) == 0 ? INDEX_SD : INDEX_USRDISK));
        pthread_mutex_unlock(&gMutex);
        goto start;
    }
    pthread_mutex_lock(&gMutex);
    gFileList.clear();
    gDiskPath = NULL;
    gTotalNum = 0;
    gThreadState = NSLD_THREAD_NONE;
    pthread_mutex_unlock(&gMutex);
    return 0;
#else
    pthread_mutex_lock(&gMutex);
    gThreadState = NSLD_THREAD_NONE;
    gThread = 0;
    gStop = false;
    gPause = false;
    gFileList.clear();
    gDiskPath = NULL;
    gTotalNum = 0;
    pthread_mutex_unlock(&gMutex);
    pthread_mutex_destroy(&gMutex);
    pthread_mutex_destroy(&gPauseMutex);
    pthread_cond_destroy(&gPauseCond);
    printf("======index exit!\n");
    return (void *)ret;
#endif
}
