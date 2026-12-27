/* libHWRPanel.so: the bought-in recogniser libchshw.so for one letter, small or capital. The members' names are ours. */
#ifndef HWRWRAPPER_H
#define HWRWRAPPER_H

#include <qobject.h>
#include <qstring.h>
#include <qrect.h>

class HWRWrapper : public QObject
{
    Q_OBJECT
public:
    HWRWrapper();
    ~HWRWrapper();

    /* points entries of two shorts (chshw.h). Returns the number of candidates. */
    unsigned short recognize_kernel(unsigned short *trace, int points);
    QString getResult();

    static unsigned int curRecogType;
    static bool isKernelInited;

private:
    void initpanel();
    int initRecogKernel();
    int HWRE_LoadDict(unsigned char **dict);
    void HWRE_FreeDict(unsigned char **dict);
    void ToLowHighSort(char *src, char *dst);

    QRect *m_rect;              /* unused */
    char *m_result;
    char *m_sorted;
    QString m_candidates;
};

#endif
