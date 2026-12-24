#ifndef CAS_H
#define CAS_H

#include <qwidget.h>

// Main widget of libcas.so (not reconstructed): only what is called here. Its size is the vendor's, its members are unknown.
class CAS : public QWidget
{
public:
    CAS(QWidget *parent, const char *name, WFlags f);
    int Play(char type, int arg1, int arg2, int arg3, int arg4, const char *file, unsigned int offset, unsigned int length,
             int (*read)(FILE *, unsigned char *, int));

private:
    void *m_156[5];
};

#endif
