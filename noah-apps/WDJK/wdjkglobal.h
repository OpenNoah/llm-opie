// What the search, the pages and the threads of WDJK share.

#ifndef WDJKGLOBAL_H
#define WDJKGLOBAL_H

#include <qstring.h>
#include <pthread.h>
#include <semaphore.h>
#include <vector>

// One sentence with its translation, both allocated with new[]
struct Tag_Sentence
{
    char *sentence;
    char *translation;
};

typedef std::vector<Tag_Sentence> VTSentence;

extern QString DATAPATH;                        // the Qtopia directory
extern QString DICTPATH;                        // the sentence library in use
extern std::vector<VTSentence *> SentencePages; // the pages read so far, ten sentences each
extern unsigned long MaxPages;
extern unsigned long MaxLines;
extern unsigned long resultNum;
extern unsigned long pagesNum;
extern int gs_dataOffset;
extern pthread_mutex_t recmutex;                // guards SentencePages
extern sem_t SemSearchStop;
extern sem_t TTSThreadStop;


// The search engine, libbtsoft.so, opened at run time
class SearchQuestion;
extern void *ghandle;
extern SearchQuestion *(*BTCreate)();
extern void (*BTDestroy)(SearchQuestion *);
extern SearchQuestion *sqSearch;                // the search the pages are read from

#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
// Centred over the program's window, wherever that is
#define PLACE_POPUP(over) setGeometry(noahPopupRect(over, QRect((320 - width()) / 2, (240 - height()) / 2, width(), height())))
#endif

void init_threadvariable();
void destory_threadvariable();
void getNext10();

#endif // WDJKGLOBAL_H
