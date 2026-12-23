/*
 * baseparameter.cpp: BaseParameter (see baseparameter.h).
 *
 * Reconstructed from the vendor binary.
 */
#include "baseparameter.h"

BaseParameter::~BaseParameter()
{
}

BaseParameter::BaseParameter(int id, bool keep, QString text, int index, int start,
                             unsigned int flags, bool single, bool restored, bool fromList)
{
    m_id = id;
    m_bKeep = keep;
    m_text = text;
    m_index = index;
    m_flags = flags;
    m_start = start;
    m_bSingle = single;
    m_bRestored = restored;
    m_bFromList = fromList;
}

BaseParameter::BaseParameter(const BaseParameter *p)
{
    SetParameter(p);
}

void BaseParameter::SetParameter(const BaseParameter *p)
{
    if (p) {
        m_id = p->m_id;
        m_bKeep = p->m_bKeep;
        m_text = p->m_text;
        m_index = p->m_index;
        m_flags = p->m_flags;
        m_start = p->m_start;
        m_bSingle = p->m_bSingle;
        m_bRestored = p->m_bRestored;
        m_bFromList = p->m_bFromList;
    }
}
