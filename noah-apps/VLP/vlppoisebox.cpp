/* vlppoisebox.cpp -- VLPPoiseBox (vendor 0x51B930..0x51DCC0). */

#include "vlppoisebox.h"
#include "vlppoise.h"
#include <stdlib.h>
#include "nk2pub.h"


int     VLPPoiseBox::s_iNum = 0;
QImage* VLPPoiseBox::s_pImgBase = 0;
QImage* VLPPoiseBox::s_ppImgPoise[POISES] = { 0 };

/* The weights in the box: their middles in the picture, their kinds and their
 * pictures (names ours). */
static QPoint s_pntPoise[VLPPoiseBox::POISES] = {
    QPoint(43, 21), QPoint(69, 19), QPoint(88, 19), QPoint(86, 7), QPoint(56, 8), QPoint(21, 14)
};
static const E_POISE_TYPE POISE_TYPE[VLPPoiseBox::POISES] = { EPT_5, EPT_10, EPT_20, EPT_20, EPT_50, EPT_100 };
static const char* s_ppPoiseName[VLPPoiseBox::POISES] = {
    "famh_5", "famh_10", "famh_20", "famh_20", "famh_50", "famh_100"
};

VLPPoise* VLPPoiseBox::selectedPoise()
{
    if (m_iSelected < 0)
        return 0;
    return m_pPoise[m_iSelected];
}

void VLPPoiseBox::redraw()
{
    *m_pImage = s_pImgBase->copy();
    for (int i = 0; i < POISES; i++) {
        if (m_bIn[i])
            paintTransImage(*s_ppImgPoise[i], *m_pImage, 0, s_pntPoise[i].x() - s_ppImgPoise[i]->width() / 2,
                            s_pntPoise[i].y() - s_ppImgPoise[i]->height() / 2, -1, -1);
    }
}

void VLPPoiseBox::readDataOK()
{
    redraw();
}

void VLPPoiseBox::takeInPoise(VLPPoise* p)
{
    for (int i = 0; i < POISES; i++) {
        if (m_pPoise[i] == p) {
            p->setVisible(0);
            if (!m_bIn[i]) {
                m_bIn[i] = 1;
                redraw();
            }
            return;
        }
    }
}

void VLPPoiseBox::takeOutPoise(VLPPoise* p)
{
    for (int i = 0; i < POISES; i++) {
        if (m_pPoise[i] == p) {
            if (m_bIn[i]) {
                m_bIn[i] = 0;
                redraw();
            }
            return;
        }
    }
}

void VLPPoiseBox::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    if (s_pImgBase) {
        delete s_pImgBase;
        s_pImgBase = 0;
    }
    for (int i = 0; i < POISES; i++) {
        if (s_ppImgPoise[i]) {
            delete s_ppImgPoise[i];
            s_ppImgPoise[i] = 0;
        }
    }
}

void VLPPoiseBox::resetLinkPointer(long clear)
{
    VLPUtensil::resetLinkPointer(clear);
    int i;
    if (clear) {
        m_pLink = 0;
        m_iSelected = -1;
        for (i = 0; i < POISES; i++) {
            m_pPoise[i] = 0;
            m_bIn[i] = 1;
        }
        return;
    }
    m_pLink = findUtensil((long)m_pLink);
    for (i = 0; i < POISES; i++)
        m_pPoise[i] = (VLPPoise*)findUtensil((long)m_pPoise[i]);
}

/* The box goes: so do its weights, wherever they are. */
void VLPPoiseBox::removeLinkPoises()
{
    qDebug("[%s:%d]%s", "utensil/vlppoisebox.cpp", 149, "removeLinkPoises");
    for (int i = 0; i < POISES; i++) {
        if (m_pPoise[i]) {
            if (m_pPoise[i]->getFirst())
                m_pPoise[i]->getFirst()->someUtensilWillBeRemoved(m_pPoise[i]);
            g_utensilList.remove(m_pPoise[i]);
            m_pPoise[i] = 0;
        }
    }
}

void VLPPoiseBox::setLinkPoise(int i, VLPPoise* p)
{
    if (i < 0 || i >= POISES || !p)
        return;
    m_pPoise[i] = p;
    p->setPoiseType(POISE_TYPE[i]);
}

VLPPoiseBox::~VLPPoiseBox()
{
    s_iNum--;
    freeOriginImages();
}

/* The weight under (x, y) appears over its place, ready to be taken; the one
 * selected before goes if it was not. */
long VLPPoiseBox::selectPart(int x, int y)
{
    int old = m_iSelected;
    m_iSelected = -1;
    QRect r;
    for (int i = 0; i < POISES; i++) {
        if (m_bIn[i]) {
            r.setSize(s_ppImgPoise[i]->size());
            r.moveCenter(s_pntPoise[i]);
            if (x >= r.left() && x <= r.right() && y >= r.top() && y <= r.bottom()) {
                m_iSelected = i;
                break;
            }
        }
    }
    if (old >= 0 && m_bIn[old])
        m_pPoise[old]->setVisible(0);
    if (m_iSelected >= 0) {
        QRect rect = m_pPoise[m_iSelected]->getRect();
        rect.moveCenter(QPoint(s_pntPoise[m_iSelected].x() + m_rect.left(), s_pntPoise[m_iSelected].y() + m_rect.top()));
        m_pPoise[m_iSelected]->setPosition(rect.left(), rect.top());
        m_pPoise[m_iSelected]->setVisible(1);
    }
    return m_iSelected >= 0;
}

void VLPPoiseBox::loadOriginImages()
{
    if (s_pImgBase)
        return;
    s_pImgBase = new QImage;
    loadResImg(*s_pImgBase, "famahe", 1);
    for (int i = 0; i < POISES; i++) {
        s_ppImgPoise[i] = new QImage;
        loadResImg(*s_ppImgPoise[i], s_ppPoiseName[i], 1);
    }
}

VLPPoiseBox::VLPPoiseBox(int x, int y)
    : VLPUtensil(UT_POISE_BOX, x, y)
{
    s_iNum++;
    loadOriginImages();
    m_pLink = 0;
    m_iSelected = -1;
    for (int i = 0; i < POISES; i++) {
        m_bIn[i] = 1;
        m_pPoise[i] = 0;
    }
    redraw();
    mainImageChanged();
}

void VLPPoiseBox::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_iSelected));
    addUtensilToStringList(list, m_pLink);
    for (int i = 0; i < POISES; i++) {
        list.append(QString::number(m_bIn[i]));
        addUtensilToStringList(list, (VLPUtensil*)m_pPoise[i]);
    }
}

void VLPPoiseBox::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_iSelected = list[n++].toInt();
    m_pLink = (VLPUtensil*)(long)list[n++].toInt();
    for (int i = 0; i < POISES; i++) {
        m_bIn[i] = list[n++].toInt();
        m_pPoise[i] = (VLPPoise*)(long)list[n++].toInt();
    }
}
