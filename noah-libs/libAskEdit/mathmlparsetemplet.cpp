// How the MathML of a symbol is laid out (libAskEdit.so).
#include "mathmlparsetemplet.h"
#include "mathmltemplets.h"

#include <qxml.h>
#include <qspinbox.h>

MathMLParseTemplet::MathMLParseTemplet()
{
    name = MT_SKIP_TAG;
    templet = QStringList(QString::null);
    type = -1;
    skip_tag = QStringList(QString::null);
    skip_start = QString::null;
    skip_end = QString::null;
}

MathMLParseTemplet::MathMLParseTemplet(const QString &name, const QStringList &templet, signed char type)
{
    this->name = name;
    this->templet = templet;
    this->type = type;
    skip_tag = QStringList(QString::null);
    skip_start = QString::null;
    skip_end = QString::null;
}

MathMLParseTemplet::MathMLParseTemplet(const QString &name, const QStringList &templet, signed char type, const QString &skip_start, const QString &skip_end, const QStringList &skip_tag)
{
    this->name = name;
    this->templet = templet;
    this->type = type;
#ifndef __mips__
    type = -1;
#endif
    this->skip_tag = skip_tag;
    this->skip_start = skip_start;
    this->skip_end = skip_end;
}

MathMLParseTemplet::MathMLParseTemplet(const QString &name, const QStringList &templet)
{
    this->name = name;
    this->templet = templet;
    type = -1;
    skip_tag = QStringList(QString::null);
    skip_start = QString::null;
    skip_end = QString::null;
}

// RE: vendor: the type is not set here.
MathMLParseTemplet::MathMLParseTemplet(const QString &name, const QStringList &templet, const QString &skip_start, const QString &skip_end, const QStringList &skip_tag)
{
#ifndef __mips__
    type = -1;
#endif
    this->name = name;
    this->templet = templet;
    this->skip_tag = skip_tag;
    this->skip_start = skip_start;
    this->skip_end = skip_end;
}

MathMLParseTemplet::~MathMLParseTemplet()
{
}

signed char MathMLParseTemplet::getType()
{
    return type;
}

void MathMLParseTemplet::setType(signed char type)
{
    this->type = type;
}

QStringList MathMLParseTemplet::getTemplet()
{
    return templet;
}

QString MathMLParseTemplet::getName()
{
    return name;
}

QString MathMLParseTemplet::getSkip_end()
{
    return skip_end;
}

QString MathMLParseTemplet::getSkip_start()
{
    return skip_start;
}

void MathMLParseTemplet::setName(const QString &name)
{
    this->name = name;
}

void MathMLParseTemplet::setSkip_end(const QString &tag)
{
    skip_end = tag;
}

void MathMLParseTemplet::setSkip_start(const QString &tag)
{
    skip_start = tag;
}

QStringList MathMLParseTemplet::getSkip_tag()
{
    return skip_tag;
}

void MathMLParseTemplet::setTemplet(const QStringList &templet)
{
    this->templet = templet;
}

void MathMLParseTemplet::setSkip_tag(const QStringList &tags)
{
    skip_tag = tags;
}
