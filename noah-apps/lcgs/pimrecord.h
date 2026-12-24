#ifndef PIMRECORD_H
#define PIMRECORD_H

#include <qstringlist.h>
#include <qvaluelist.h>

// Kinds of fields; the editor takes everything else for a single line.
enum PimFieldType { PimCombo = 1, PimName = 2, PimDate = 13, PimSum = 18, PimText = 16 };

// One field of a record: kind, label and content.
class PimRecordCell
{
public:
    PimRecordCell() {}
    PimRecordCell(long type, const QString &name, const QString &value)
        : m_type(type), m_name(name), m_value(value) {}
    PimRecordCell(long type, const QString &name, const QString &value, const QStringList &list)
        : m_type(type), m_name(name), m_value(value), m_list(list) {}

    long getType() const { return m_type; }
    QString getName() const { return m_name; }
    QString getValue() const { return m_value; }
    QStringList getList() const { return m_list; }

private:
    long m_type;
    QString m_name;
    QString m_value;
    QStringList m_list;             // the choices of a combo box
};

#endif
