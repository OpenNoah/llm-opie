// DMVXmlParse: a position in an XML file (config.xml of a package).
#ifndef DMVXMLPARSE_H
#define DMVXMLPARSE_H

#include <qstring.h>
#include <qdom.h>

class DMVXmlParse
{
public:
    DMVXmlParse(QString fileName);
    ~DMVXmlParse();
    bool firstDir();
    bool backDir();
    void setRootDir();
    QDomNodeList getCurrDirNodeList();
    bool isOk() const { return m_ok; }
    QDomNode getCurrNode() { return m_currNode; }
    QDomNode getLastNode() { return m_lastNode; }
    void setCurrNode(QDomNode node) { m_currNode = node; }

private:
    QDomDocument m_doc;
    QDomNode m_currNode;
    QDomNode m_lastNode;
    bool m_ok;
};

#endif
