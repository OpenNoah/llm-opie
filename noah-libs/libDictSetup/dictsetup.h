/*
 * dictsetup.h: the part of libDictSetup that the dictionary apps use (the
 * shared dictionary settings and their dialog). The library ships without
 * a header: the classes follow the library's own symbols (sizes from the
 * vendor's stack frames and operator new calls), the names of parameters
 * and enumerators are ours.
 */
#ifndef DICTSETUP_H
#define DICTSETUP_H

#include <nmqdialog.h>

enum E_DICTSETUP_FONTSIZE { FONTSIZE_SMALL, FONTSIZE_MEDIUM, FONTSIZE_LARGE };  /* names ours */

/* The settings file (4 bytes). */
class CDictSetup
{
public:
    CDictSetup();
    ~CDictSetup();
    /* The setup options block (newecdic: +0 read as a whole word, +4 the
       pronunciation mode 0..5, +8 the repeat count); the block is the
       library's, the field names are ours. */
    struct Options {
        int i0;
        unsigned int soundMode;
        int repeat;
    };
    Options *GetOptions();
    E_DICTSETUP_FONTSIZE GetFontSize();
    void SetFontSize(E_DICTSETUP_FONTSIZE size);
private:
    void *m_priv;
};

/* The settings dialog (288 bytes). */
class SetupDialog : public NMQDialog
{
    Q_OBJECT
public:
    SetupDialog(QWidget *parent, char *name, bool modal);
private:
    char m_priv[288 - sizeof(NMQDialog)];
};

#endif
