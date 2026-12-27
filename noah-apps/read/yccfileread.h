// YccFileRead: reads the packages of read (*.ssl): directory, texts, questions, mock exams.

#ifndef YCCFILEREAD_H
#define YCCFILEREAD_H

#include <stdio.h>
#include <qstring.h>

#define YCC_MAX_LEN 102400          // a text, a question or its explanation

/* What is chosen on the first window: index of the three parts of a package */
enum { YCC_JTJQ = 0, YCC_ZHXL = 1, YCC_MNKS = 2 };  // how to solve, exercises, mock exam

/* The head of a package: offsets are from the start of the file after createMainIndex() */
struct YccMainIndex {
    unsigned int start;             // of the data behind the picture
    unsigned int version;
    unsigned int size;
    unsigned int huf1Offset;
    unsigned int huf1Len;
    unsigned int huf2Offset;
    unsigned int huf2Len;
    unsigned int dir[3];            // the directory of each part
    unsigned int dirList[3];        // in it: the lists
    unsigned int dirName[3];        // in it: the names
    unsigned int jqText;            // the texts of "how to solve"
    unsigned int index[2];          // the lists of texts: exercises, mock exam
    unsigned int text[2];
    unsigned int question[2];
};

/* The questions of one text */
struct YccFileQuestions {
    unsigned int num;
    unsigned int theNum;            // the one that is shown
    unsigned int offset[32];
    int AT[32];                     // the right answer, 1 to 4
    int AD[32];                     // the user's, 0: none
    int state[32];                  // its button in the result, -1: none
};

/* The texts of the chosen entry */
struct YccTestIndex {
    QString unused;
    unsigned int taoTiNum;
    char taoTi[256][256];           // names of the mock exams of a year
    unsigned int taoTiOffset[256];
    unsigned int textOffset[300];
    unsigned int questionOffset[300];
    unsigned int dirIndex;
    unsigned int taoTiIndex;        // the chosen one of the year
    unsigned int index;             // the entry
    unsigned int num;               // its texts
    unsigned int theFileNum;        // the one that is shown
    unsigned char text[YCC_MAX_LEN];
    unsigned char question[YCC_MAX_LEN];
    unsigned char parse[YCC_MAX_LEN];
    YccFileQuestions fdr[300];
};

/* One directory of the package */
struct YccDir {
    unsigned int parent;
    unsigned char type;             // 1: only directories; 4: each entry with its kind
    unsigned int num;
    unsigned int kind[256];
    unsigned int offset[256];
    char name[256][256];
};

extern YccMainIndex mIndex;
extern YccTestIndex tId;
extern YccDir tdd;
extern unsigned int defaultType;
extern int windowCode;
extern int fontSize;
extern unsigned char huf1[1024];
extern unsigned char huf2[1024];
extern FILE *fpr;

/* The next font size: 12, 16, 24 */
int setFontSize(int size);

class YccFileRead
{
public:
    YccFileRead();
    ~YccFileRead();

    int createMainIndex();
    int readHuffmanCode();
    int createDirData(unsigned int offset);
    int createTestTaoTi();
    int createTestIndex();
    int readOneFileAllQuestionIndex(int file);
    int readOneFileData(int file);
    int readOneQuestionData(int question);

    int derypt_index(FILE *fp, int (*read)(void *, unsigned long, unsigned long, unsigned char *, unsigned int *),
                     unsigned long *len, unsigned char *buf);

private:
    int unzip_huffman_str(unsigned char *src, unsigned char *dst, unsigned char end, unsigned char *tab1, unsigned char *tab2);
    unsigned char unzip_byte(unsigned char *tab, unsigned char *src, unsigned long *bit);
};

extern YccFileRead yccFR;

#endif
