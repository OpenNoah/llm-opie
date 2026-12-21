/*
 * dictsetup.cpp: libDictSetup, the settings file (see dictsetup.h).
 * Reconstructed from the vendor library (NP1501); behaviour and layout follow
 * its code.
 */
#include <stdlib.h>
#include <string.h>
#include <qpe/config.h>
#include "dictsetup.h"

CDictSetup::CDictSetup()
{
    m_config = new Config(QString((QString(getenv("OPIEDIR")) + "/Settings/" + "dictSetup.conf").ascii()),
                          Config::File);
    m_config->setGroup("dictSetup");
}

CDictSetup::~CDictSetup()
{
    delete m_config;
}

CDictSetup::Options *CDictSetup::GetOptions()
{
    Options *opt = (Options *)malloc(sizeof(Options));
    memset(opt, 0, sizeof(Options));
    int v;
    v = m_config->readNumEntry("SoundModel", 0);
    opt->i0 = v;
    v = m_config->readNumEntry("RereadNum", 5);
    opt->soundMode = v;
    v = m_config->readNumEntry("RereadModel", 0);
    opt->repeat = v;
    v = m_config->readNumEntry("FontSize", 1);
    opt->fontSize = v;
    v = m_config->readNumEntry("FlashSound", 0);
    opt->flashSound = v;
    return opt;
}

void CDictSetup::DefaultConfig()
{
    m_config->writeEntry("SoundModel", 0);
    m_config->writeEntry("RereadNum", 5);
    m_config->writeEntry("RereadModel", 0);
    m_config->writeEntry("FlashSound", 0);
    m_config->writeEntry("FontSize", 1);
}

void CDictSetup::SetFontSize(E_DICTSETUP_FONTSIZE size)
{
    m_config->writeEntry("FontSize", size);
}

E_DICTSETUP_FONTSIZE CDictSetup::GetFontSize()
{
    return (E_DICTSETUP_FONTSIZE)m_config->readNumEntry("FontSize", 1);
}
