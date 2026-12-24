// The widgets of the mathematics programs cas and dms for libnflash_nor_ctrl.so, which opens this library to show
// exercises in a film and takes the functions by name.

#include <stdio.h>
#include <string.h>

#include "cas.h"
#include "dms.h"

typedef int (*ReadFunction)(FILE *, unsigned char *, int);

extern "C" {

void deleteMath(QWidget *widget)
{
    if (strcmp("DMS", widget->className()) == 0) {
        printf("==============delete DMS==========\n");
        delete (DMS *)widget;
    } else {
        printf("==============delete CAS==========\n");
        delete (CAS *)widget;
    }
}

int casPlay(CAS *cas, char type, int arg1, int arg2, int arg3, int arg4, const char *file, unsigned int offset,
            unsigned int length, ReadFunction read)
{
    int result = cas->Play(type, arg1, arg2, arg3, arg4, file, offset, length, read);
    cas->show();
    return result;
}

CAS *newCas(QWidget *parent, const char *name)
{
    return new CAS(parent, name, 0);
}

int dmsPlay(DMS *dms, char type, int arg1, int arg2, int arg3, int arg4, const char *file, unsigned int offset,
            unsigned int length, ReadFunction read)
{
    dms->Play(type, arg1, arg2, arg3, arg4, file, offset, length, read);
    dms->show();
    return 1;
}

DMS *newDMS(QWidget *parent, const char *name)
{
    return new DMS(parent, name, 0);
}

}
