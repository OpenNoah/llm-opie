#include "hwrwrapper.h"
#ifdef NOAH_HOST_PORT
#include "hwrletters.h"

/* The bought-in recogniser is there for the device only: ours, hwrletters.cpp, in its place */
unsigned int HWRWrapper::curRecogType;
bool HWRWrapper::isKernelInited;

unsigned short HWRWrapper::recognize_kernel(unsigned short *trace, int points)
{
    char letters[3];
    const int n = noahRecognizeLetter((const short *)trace, points, letters, 2);
    m_candidates = letters;
    return n;
}

HWRWrapper::~HWRWrapper()
{
}

HWRWrapper::HWRWrapper()
    : QObject(0, 0)
{
}
#else
#include "chshw.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned int HWRWrapper::curRecogType;
bool HWRWrapper::isKernelInited;
char pRam[14336];
unsigned char *pRom;
THWAttribute attr;

/* Swaps the bytes: QChar has the high byte first */
void HWRWrapper::ToLowHighSort(char *src, char *dst)
{
    unsigned short *p = (unsigned short *)src;
    while (*p++ != 0) {
        dst[0] = *((char *)p - 1);
        dst[1] = *src;
        src = (char *)p;
        dst += 2;
    }
}

/* Vendor bug: on an error the last result stays, and the panel takes it again. */
unsigned short HWRWrapper::recognize_kernel(unsigned short *trace, int points)
{
    printf("---recognize_kernel: enter \n");
    if (!isKernelInited) {
        printf("---pl recognize_kernel leave:Kernel not Inited\n");
        return 0;
    }
    memset(m_result, 0, 30);
    memset(m_sorted, 0, 30);
    char *copy = new char[points * sizeof(SamplePoint)];
    memset(copy, 0, points * sizeof(SamplePoint));
    memcpy(copy, trace, points * sizeof(SamplePoint));
    short n = HWRecognize((SamplePoint *)copy, &attr, (ushort *)m_result);
    if (n > 0) {
        ToLowHighSort(m_result, m_sorted);
        m_candidates = QString((QChar *)m_sorted, n);
    } else {
        printf("---HWRecognize recognize_kernel:HWRecognize error\n");
    }
    printf("---HWRecognize recognize_kernel: return ret=%d\n", n);
    printf("m_candidate_chars = %s\n", (const char *)m_candidates.local8Bit());
    delete copy;
    return n;
}

HWRWrapper::~HWRWrapper()
{
    delete m_rect;
    if (m_result)
        delete[] m_result;
    if (m_sorted)
        delete[] m_sorted;
    HWRE_FreeDict(&pRom);
    isKernelInited = false;
}

HWRWrapper::HWRWrapper()
    : QObject(0, 0)
{
    initpanel();
}

void HWRWrapper::initpanel()
{
    m_rect = new QRect;
    m_result = new char[64];
    m_sorted = new char[64];
    initRecogKernel();
}

int HWRWrapper::initRecogKernel()
{
    if (isKernelInited)
        return 0;
    if (HWRE_LoadDict(&pRom) != 0) {
        isKernelInited = false;
        printf("***pl fail in hanwang kernel init .\n");
        return -2;
    }
    attr.iRange = HW_RANGE_ALPHA;
    attr.pRam = pRam;
    attr.iCandidateNum = 5;
    attr.pRom = (char *)pRom;
    printf("+++ pl hanwang kernel init success\n");
    isKernelInited = true;
    return 0;
}

int HWRWrapper::HWRE_LoadDict(unsigned char **dict)
{
    char path[256];
    memset(path, 0, sizeof(path));
    strcpy(path, getenv("OPIEDIR"));
    strcat(path, "/3rdParty/");
    strcat(path, "CHS_Unicode_LittleEndian.dic");
    FILE *fp = fopen(path, "rb");
    if (fp == NULL) {
        printf("+++ open hanwang .dic fail!\n");
        return -1;
    }
    fseek(fp, 0, SEEK_END);
    int size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    unsigned char *data = (unsigned char *)malloc(size);
    if (data == NULL) {
        printf("+++ hw: can't load dic\n");
        fclose(fp);
        return -2;
    }
    fread(data, 1, size, fp);
    fclose(fp);
    *dict = data;
    return 0;
}

void HWRWrapper::HWRE_FreeDict(unsigned char **dict)
{
    if (dict != NULL && *dict != NULL) {
        free(*dict);
        *dict = NULL;
    }
}

#endif

QString HWRWrapper::getResult()
{
    return m_candidates;
}
