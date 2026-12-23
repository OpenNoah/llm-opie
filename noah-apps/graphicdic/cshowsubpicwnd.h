/*
 * cshowsubpicwnd.h: CShowSubPicWnd, the picture of one object of another
 * picture.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 564); names are ours.
 */
#ifndef CSHOWSUBPICWND_H
#define CSHOWSUBPICWND_H

#include "cshowpicwnd.h"

class CShowSubPicWnd : public CShowPicWnd
{
    Q_OBJECT
public:
    CShowSubPicWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~CShowSubPicWnd();

public slots:
    virtual void show(UINT32 pic);
    void close();
    void closeEvent(QCloseEvent *e);

private:
    int m_unusedSub;                /* +0x230 never used (vendor) */
};

#endif
