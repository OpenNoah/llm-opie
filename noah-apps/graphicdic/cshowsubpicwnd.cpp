/*
 * cshowsubpicwnd.cpp: CShowSubPicWnd (see cshowsubpicwnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qlabel.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include "cshowsubpicwnd.h"
#include "gdglobal.h"
#include "tjengine.h"

#define PIC_DATA_SIZE 0x34800       /* room for a picture's record */

CShowSubPicWnd::CShowSubPicWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : CShowPicWnd(parent, name, f, hasTaskBar)
{
}

CShowSubPicWnd::~CShowSubPicWnd()
{
    if (m_pParam) {
        if (m_pParam->pixmap) {
            delete m_pParam->pixmap;
            m_pParam->pixmap = 0;
        }
        free(m_pParam);
        m_pParam = 0;
    }
}

/* Vendor bugs: as in CShowPicWnd::show. */
void CShowSubPicWnd::show(UINT32 pic)
{
    printf("===========CShowSubPicWnd::show==============\n");
    int len = PIC_DATA_SIZE;
    unsigned char *data = (unsigned char *)malloc(len);
    memset(data, 0, len);
    TJ_GetLinkedPicData(pic, (char *)data, &len);
    SetParam(data, len);
    free(data);
    m_pBtnSound->hide();
    m_pBtnSwitch->hide();
#ifdef NOAH_HOST_RESIZE
    ShowPic();
#else
    DrawSignArea();
    m_pPixmap = new QPixmap(*m_pParam->pixmap);
    m_pLabel->setPixmap(*m_pParam->pixmap);
    showMaximized();
#endif
}

void CShowSubPicWnd::close()
{
    printf("===========CShowSubPicWnd::close=============\n");
    m_pBtnSound->hide();
    m_pBtnSwitch->hide();
    QWidget::close();
}

void CShowSubPicWnd::closeEvent(QCloseEvent *e)
{
    close();
    QWidget::closeEvent(e);
}
