#include "PLObjectImpl.h"

WelcomeWordImpl::~WelcomeWordImpl()
{
}

WelcomeWordImpl::WelcomeWordImpl(int id, int type, QString text, QString sound, QString emotion)
    : m_id(id), m_type(type), m_text(text), m_sound(sound), m_emotion(emotion)
{
}

QString WelcomeWordImpl::getText()
{
    return m_text;
}

QString WelcomeWordImpl::getSound()
{
    return m_sound;
}

QString WelcomeWordImpl::getEmotion()
{
    return m_emotion;
}

int WelcomeWordImpl::getType()
{
    return m_type;
}

int WelcomeWordImpl::getID()
{
    return m_id;
}
