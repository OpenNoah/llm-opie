// How the MathML of a symbol is laid out: which tags lead to which box (libAskEdit.so).
#ifndef MATHMLPARSETEMPLET_H
#define MATHMLPARSETEMPLET_H

#include <qstring.h>
#include <qstringlist.h>

class MathMLParseTemplet
{
public:
    MathMLParseTemplet();
    MathMLParseTemplet(const QString &name, const QStringList &templet);
    MathMLParseTemplet(const QString &name, const QStringList &templet, signed char type);
    MathMLParseTemplet(const QString &name, const QStringList &templet, const QString &skip_start, const QString &skip_end, const QStringList &skip_tag);
    MathMLParseTemplet(const QString &name, const QStringList &templet, signed char type, const QString &skip_start, const QString &skip_end, const QStringList &skip_tag);
    ~MathMLParseTemplet();

    signed char getType();
    void setType(signed char type);
    QStringList getSkip_tag();
    void setSkip_start(const QString &tag);
    void setSkip_end(const QString &tag);
    void setName(const QString &name);
    QString getSkip_start();
    QString getSkip_end();
    QString getName();
    QStringList getTemplet();
    void setSkip_tag(const QStringList &tags);
    void setTemplet(const QStringList &templet);

private:
    QString name;
    QStringList templet;        // 4
    signed char type;           // 8
    QStringList skip_tag;       // 12
    QString skip_start;         // 16
    QString skip_end;           // 20
};

typedef QValueList<MathMLParseTemplet> MathMLParseTempletList;

#endif
