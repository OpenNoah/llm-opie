// YccFileRead: reads the packages of grammar (*.ssl): directory, texts, questions, tests; and the list of
// questions the user answered wrongly.

#ifndef YCCFILEREAD_H
#define YCCFILEREAD_H

#include <stdio.h>
#include <qstring.h>

#define YCC_MAX_LEN 102400          // a text, a question or its explanation

/* What is chosen on the first window */
enum { YCC_ZSD = 0, YCC_MNKS = 2 }; // points of grammar, mock exam

/* The two lists of questions of a text */
enum { YCC_LT = 0, YCC_XT = 1 };    // examples, exercises

/* The head of a package: offsets are from the start of the file after createMainIndex() */
struct YccMainIndex {
    char id[8];                     // four characters, the name of the package's list of errors
    unsigned int start;             // of the data behind the picture
    unsigned int version;
    unsigned int huf1Offset;
    unsigned int huf1Len;
    unsigned int huf2Offset;
    unsigned int huf2Len;
    unsigned int size;
    unsigned int order;             // number of the package
    unsigned int dir;
    unsigned int text;
    unsigned int question[2];       // the questions of the texts: examples, exercises
    unsigned int unused[3];
    unsigned int testId[2];         // the numbers of the tests: by point of grammar, by year
    unsigned int test;
};

/* A list of questions */
struct YccQuestions {
    unsigned int num;
    unsigned int theNum;            // the one that is shown
    unsigned char right[128];       // the right answers, 'A' to 'D'
    unsigned int offset[128];
    unsigned int total;             // so many are asked
    unsigned int choice[128];       // which: chosen by chance
    unsigned char answer[128];      // the user's: exercises 'A' to 'D', test 1 to 4, 0: none
    char title[128][20];            // how the question begins
};

/* What is read of the chosen entry */
struct YccFileData {
    unsigned char text[YCC_MAX_LEN];
    YccQuestions xt;                // exercises
    YccQuestions lt;                // examples
    YccQuestions ks;                // test
    unsigned char question[YCC_MAX_LEN];
    unsigned char parse[YCC_MAX_LEN];
};

/* The second level of the directory */
struct YccSubDir {
    unsigned int num;
    unsigned int offset[64];
    char name[64][256];
};

struct YccDir {
    unsigned int num;
    char name[64][256];
    YccSubDir sub[64];
};

/* A question the user answered wrongly */
struct YccErrorNode {
    unsigned int id;                // offset of the question in the file
    unsigned int ans;               // the right one
    unsigned int year;
    unsigned int month;
    unsigned int day;
    char type[10];
    char title[20];
    YccErrorNode *prev;
    YccErrorNode *next;
};

struct YccErrorList {
    int order;                      // the package's
    int num;
    bool changed;
    YccErrorNode *head;
    YccErrorNode *cur;
    YccErrorNode *the_od;           // the one that is shown
};

extern YccMainIndex mIndex;
extern YccFileData yfi;
extern YccDir tdd;
extern QString zsdName;             // the point of grammar that is shown
extern YccErrorList ODER;
extern unsigned int defaultType;
extern int fontSize;
extern unsigned char huf1[1024];
extern unsigned char huf2[1024];
extern FILE *fpr;

/* The next font size: 12, 16, 24 */
int setFontSize(int size);
int noahReadDiy(void *fp, unsigned long offset, unsigned long len, unsigned char *buf, unsigned long *got);

/* The list of errors: file "<order><id>.bin" on the user disk */
int PimDiskIsFull();
int createFileRW();
void createErrorReview();
int saveErrorPose();
void addOneErrorAnswer(unsigned int id, unsigned int right, unsigned int answer, QString type, QString title);

class YccFileRead
{
public:
    YccFileRead();
    ~YccFileRead();

    int createMainIndex();
    int readHuffmanCode();
    int createDirData();
    int readOneFileData(int file);
    int readQuestion(unsigned int list, int kind);
    bool readOneQuestionData(int offset);
    bool readOneQuestionData(int offset, unsigned char *question, unsigned char *parse);
    int createOneSuitTest(int test);
    int getTestId(int index, int kind);
    int getTaoTiZongShu();

    int derypt_index(FILE *fp, int (*read)(void *, unsigned long, unsigned long, unsigned char *, unsigned int *),
                     unsigned long *len, unsigned char *buf);

private:
    int unzip_huffman_str(unsigned char *src, unsigned char *dst, unsigned char end, unsigned char *tab1, unsigned char *tab2);
    unsigned char unzip_byte(unsigned char *tab, unsigned char *src, unsigned long *bit);
};

extern YccFileRead yccFR;

#endif
