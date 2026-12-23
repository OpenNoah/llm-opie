// DMVXmlParse: a position in an XML file.
//
// Reconstructed from bin/dms.

#include "DMVXmlParse.h"
#include <qfile.h>

DMVXmlParse::DMVXmlParse(QString fileName)
{
    m_ok = false;
    QFile file(fileName);
    if (file.open(IO_ReadOnly)) {
        m_doc.setContent(&file);    // vendor: not checked; the root element is null then
        m_currNode = m_doc.documentElement();
        if (!m_currNode.isNull())
            m_ok = true;
    }
}

DMVXmlParse::~DMVXmlParse()
{
}

// Not called; the vendor's name is not known.
bool DMVXmlParse::firstDir()
{
    if (m_currNode.firstChild().isNull())
        return false;
    m_currNode = m_currNode.firstChild();
    return true;
}

bool DMVXmlParse::backDir()
{
    if (m_currNode.nodeName() != "root") {
        m_lastNode = m_currNode;
        m_currNode = m_currNode.parentNode();
        return true;
    }
    return false;
}

void DMVXmlParse::setRootDir()
{
    m_currNode = m_doc.documentElement();
}

QDomNodeList DMVXmlParse::getCurrDirNodeList()
{
    return m_currNode.childNodes();
}
