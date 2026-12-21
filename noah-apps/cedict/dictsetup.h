/*
 * dictsetup.h: the part of libDictSetup that cedict uses (the shared
 * dictionary settings and their dialog). The library ships without a
 * header: the classes follow the library's own symbols (sizes from the
 * vendor's stack frames and operator new calls), the names of parameters
 * and enumerators are ours.
 */
#ifndef CEDICT_DICTSETUP_H
#define CEDICT_DICTSETUP_H

#include <nmqdialog.h>

enum E_DICTSETUP_FONTSIZE { FONTSIZE_SMALL, FONTSIZE_MEDIUM, FONTSIZE_LARGE };  /* names ours */

/* The settings file (4 bytes). */
class CDictSetup
{
public:
    CDictSetup();
    ~CDictSetup();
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
