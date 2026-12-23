/* vlcnoteedit.h: the editor of a note (注释). */
#ifndef VLCNOTEEDIT_H
#define VLCNOTEEDIT_H

#include "nk2dialog.h"

class vlcNoteEdit : public NK2Dialog
{
    Q_OBJECT
public:
    vlcNoteEdit(QWidget* parent = 0, const char* name = 0);
    ~vlcNoteEdit();

private:
    int m_w236[78];   /* 548 B; the members are not reconstructed yet */
};

#endif /* VLCNOTEEDIT_H */
