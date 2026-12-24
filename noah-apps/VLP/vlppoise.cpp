/* vlppoise.cpp -- VLPPoise (vendor 0x51DCC0..0x51F2D0). */

#include "vlppoise.h"
#include "vlppoisebox.h"
#include <stdlib.h>
#include "nk2pub.h"


int     VLPPoise::s_iNum = 0;
QImage* VLPPoise::s_ppImgPoise[EPT_COUNT] = { 0 };

/* In grams (names ours). */
static const int POISE_WEIGHT[EPT_COUNT] = { 5, 10, 20, 50, 100 };
static const char* s_ppPoiseName[EPT_COUNT] = { "fama_5", "fama_10", "fama_20", "fama_50", "fama_100" };

double VLPPoise::weight()
{
    return POISE_WEIGHT[m_type];
}

void VLPPoise::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    for (int i = 0; i < EPT_COUNT; i++) {
        if (s_ppImgPoise[i]) {
            delete s_ppImgPoise[i];
            s_ppImgPoise[i] = 0;
        }
    }
}

void VLPPoise::resetLinkPointer(long clear)
{
    VLPUtensil::resetLinkPointer(clear);
    if (clear) {
        m_pBox = 0;
        return;
    }
    m_pBox = (VLPPoiseBox*)findUtensil((long)m_pBox);
}

/* Put down somewhere (or, with 0, taken away) it leaves its box (or goes back
 * into it). */
void VLPPoise::beLinkedByFirstUtensil(VLPUtensil* u)
{
    if (u) {
        m_pBox->takeOutPoise(this);
    } else {
        m_pBox->takeInPoise(this);
    }
    m_pFirst = u;
}

void VLPPoise::setVisible(long b)
{
    m_bVisible = b;
    if (!b)
        setPosition(-100, -100);
}

void VLPPoise::setPoiseType(E_POISE_TYPE type)
{
    if ((unsigned int)type >= EPT_COUNT)
        return;
    m_type = type;
    *m_pImage = s_ppImgPoise[type]->copy();
    mainImageChanged();
}

VLPPoise::~VLPPoise()
{
    s_iNum--;
    freeOriginImages();
}

void VLPPoise::loadOriginImages()
{
    if (s_iNum != 1)
        return;
    for (int i = 0; i < EPT_COUNT; i++) {
        s_ppImgPoise[i] = new QImage;
        loadResImg(*s_ppImgPoise[i], s_ppPoiseName[i], 1);
    }
}

void VLPPoise::init()
{
    s_iNum++;
    loadOriginImages();
    setPoiseType(m_type);
}

VLPPoise::VLPPoise(VLPPoiseBox* box, int x, int y)
    : VLPUtensil(UT_POISE, x, y)
{
    m_pBox = box;
    m_type = EPT_5;
    init();
}

VLPPoise::VLPPoise(E_POISE_TYPE type, VLPPoiseBox* box, int x, int y)
    : VLPUtensil(UT_POISE, x, y)
{
    m_pBox = box;
    m_type = type;
    init();
}

void VLPPoise::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number((int)m_type));
    addUtensilToStringList(list, (VLPUtensil*)m_pBox);
}

void VLPPoise::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_type = (E_POISE_TYPE)list[n++].toInt();
    m_pBox = (VLPPoiseBox*)(long)list[n++].toInt();
    setPoiseType(m_type);
}
