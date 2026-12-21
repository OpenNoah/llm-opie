/*
 * readafter.h: the part of libreadafter that newecdic uses (the read-after
 * dialog: speak a word, record the user, compare). The library ships
 * without a header: the class follows the library's symbols and vtable
 * (sizeof 264 from the vendor's operator new), the names of parameters and
 * enumerators are ours.
 */
#ifndef READAFTER_H
#define READAFTER_H

#include <nmqdialog.h>

enum Mode { MODE_0, MODE_1, MODE_2 };      /* names ours; newecdic sets 2 */

class ReadAfter : public NMQDialog
{
    Q_OBJECT
public:
    ReadAfter(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0);
    ~ReadAfter();
    void setMode(Mode mode);
    void readWord(const QString &word);
private:
    char m_priv[264 - sizeof(NMQDialog)];
};

#endif
