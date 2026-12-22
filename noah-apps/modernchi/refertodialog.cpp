/*
 * refertodialog.cpp: XHSYReferToDialog, the see-also/synonym/antonym list
 * (see refertodialog.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qlistbox.h>
#include "refertodialog.h"
#include "display.h"

/* The entry indexes of the listed words (display() lists up to 100). */
static int s_indices[100];

void XHSYReferToDialog::procSelected(QListBoxItem *item)
{
    if (!item)
        return;
    int cur = m_pList->index(item);
    if (cur == -1)
        return;
    m_index = s_indices[cur];
    g_isListWndFlag = FALSE;
    hide();
    XHSYDisplay *display = (XHSYDisplay *)parent();
    display->reDisplay(m_index);
    display->show();
}

/* The entry window goes back to the entry it was opened on. */
void XHSYReferToDialog::closeEvent(QCloseEvent *e)
{
    XHSYDisplay *display = (XHSYDisplay *)parent();
    display->m_index = display->m_listIndex;
    display->display();
    display->show();
    NMQWidget::closeEvent(e);
}

bool XHSYReferToDialog::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Escape)
            return close();
        if (ke->key() == Key_Enter)
            procReturnPress();
    }
    return NMQWidget::event(e);
}

/* Shows the entry of the current word in the entry window. */
void XHSYReferToDialog::procReturnPress()
{
    int cur = m_pList->currentItem();
    if (cur == -1)
        return;
    m_index = s_indices[cur];
    g_isListWndFlag = FALSE;
    hide();
    XHSYDisplay *display = (XHSYDisplay *)parent();
    display->reDisplay(m_index);
    display->show();
}

XHSYReferToDialog::XHSYReferToDialog(int imageIndex, QWidget *parent, char *name, WFlags f,
                                     bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pParser(0), m_pList(0), m_imageIndex(imageIndex)
{
    m_pList = new QListBox(this, 0, 0);
    m_pList->setGeometry(0, 0, 320, 214);
    connect(m_pList, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procSelected(QListBoxItem * )));
    m_pList->setCurrentItem(0);
    QString imageDir;
    imageDir = QString(getenv("OPIEDIR")) + "/pics/np1000/dict/";
    if (!m_pParser)
        m_pParser = new XHSYParser(imageDir, 16);
    move(-1, -1);
    QWidget::show();
    setFixedSize(320, 214);
    clearWFlags(WStyle_Minimize);
    setCaption(tr("现代汉语"));
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
}

XHSYReferToDialog::~XHSYReferToDialog()
{
    if (m_pParser) {
        delete m_pParser;
        m_pParser = 0;
    }
    if (m_pList) {
        delete m_pList;
        m_pList = 0;
    }
}

/* Lists the headwords of list id (at most 100). With an image index only
   that see-also entry is listed; an image index past the list returns
   without freeing the headword buffer (vendor). */
/* Not identical to the vendor code (same length): s2 and s3 swapped,
   which moves a few instructions; a switch on id was further off.
   emu.py: 60 seeds for each id (0, 1, 2), 0 mismatching. */
void XHSYReferToDialog::display(E_RERFER_WINDOW_ID id)
{
    int count = 100;
    QString unused("");
    m_synoIndex = 0;
    m_reveIndex = 0;
    m_index = 0;
    char *buf = (char *)malloc(0x101);
    memset(buf, 0, 0x101);
    m_pList->clear();
    memset(s_indices, 0, 100);     /* 100 bytes: the first 25 only (vendor) */
    if (m_seeNum > 100 || m_synoNum > 100 || m_reveNum > 100) {
        free(buf);
        return;
    }
    if (id == REFER_SEEALSO) {
        if (m_imageIndex != -1) {
            if ((unsigned int)m_imageIndex >= m_seeNum)
                return;
            m_index = XH_GetSeeDataFromAddr(m_seeAddr, m_imageIndex);
            if (m_index == -1) {
                free(buf);
                return;
            }
            memset(buf, 0, 0x101);
            if (XH_GetNextNFrmIndex(m_index, 1, buf, &count) == 0) {
                free(buf);
                return;
            }
            QString s("");
            s = m_pParser->ParseHeadword(buf + 2);
            m_pList->insertItem(s, -1);
            s_indices[0] = m_index;
        } else {
            for (unsigned int i = 0; i < m_seeNum; i++) {
                m_index = XH_GetSeeDataFromAddr(m_seeAddr, i);
                if (m_index == -1) {
                    free(buf);
                    return;
                }
                memset(buf, 0, 0x101);
                if (XH_GetNextNFrmIndex(m_index, 1, buf, &count) == 0) {
                    free(buf);
                    return;
                }
                QString s("");
                s = m_pParser->ParseHeadword(buf + 2);
                m_pList->insertItem(s, -1);
                s_indices[i] = m_index;
            }
        }
    } else if (id == REFER_SYNONYM) {
        for (unsigned int i = 0; i < (unsigned int)m_synoNum; i++) {
            m_synoIndex = XH_GetSynoDataFromAddr(m_synoAddr, i);
            if (m_synoIndex == -1) {
                free(buf);
                return;
            }
            memset(buf, 0, 0x101);
            if (XH_GetNextNFrmIndex(m_synoIndex, 1, buf, &count) == 0) {
                free(buf);
                return;
            }
            QString s("");
            s = m_pParser->ParseHeadword(buf + 2);
            m_pList->insertItem(s, -1);
            s_indices[i] = m_synoIndex;
        }
    } else {
        for (unsigned int i = 0; i < (unsigned int)m_reveNum; i++) {
            m_reveIndex = XH_GetReveDataFromAddr(m_reveAddr, i);
            if (m_reveIndex == -1) {
                free(buf);
                return;
            }
            memset(buf, 0, 0x101);
            if (XH_GetNextNFrmIndex(m_reveIndex, 1, buf, &count) == 0) {
                free(buf);
                return;
            }
            QString s("");
            s = m_pParser->ParseHeadword(buf + 2);
            m_pList->insertItem(s, -1);
            s_indices[i] = m_reveIndex;
        }
    }
    free(buf);
    m_pList->setCurrentItem(0);
}

void XHSYReferToDialog::displayWidget(int num, int addr, E_RERFER_WINDOW_ID id)
{
    m_seeNum = 0;
    m_synoNum = 0;
    m_reveNum = 0;
    if (id == REFER_SEEALSO) {
        m_seeAddr = addr;
        m_seeNum = num;
    } else if (id == REFER_SYNONYM) {
        m_synoAddr = addr;
        m_synoNum = num;
    } else {
        m_reveAddr = addr;
        m_reveNum = num;
    }
    display(id);
    QWidget::show();
}
