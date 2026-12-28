#ifndef CONFMGR_H
#define CONFMGR_H

#include <qstring.h>
#include "ideglobal.h"

class ConfMgr
{
public:
    ConfMgr() { m_file = g_ide_cfg_path + QString( "conf" ) + "/"; }
    virtual bool save() = 0;
    virtual bool load() = 0;
    virtual ~ConfMgr() {}

    QString m_file;
};

class GlobalConfMgr : public ConfMgr
{
public:
    GlobalConfMgr()
    {
        m_lastProj = "";
        m_openLastProj = false;
        m_file += "global";
    }
    bool save();
    bool load();
    QString getLastProj() { return m_lastProj; }

    QString m_lastProj;
    bool m_openLastProj;
};

class EditorConfMgr : public ConfMgr
{
public:
    EditorConfMgr()
    {
        m_fontSize = "";
        m_file += "editor";
    }
    bool save();
    bool load();

    QString m_fontSize;
};

#endif
