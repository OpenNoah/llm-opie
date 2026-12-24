#ifndef PIMRECORD_H
#define PIMRECORD_H

#include <qstringlist.h>
#include <qvaluelist.h>

// Kinds of fields.
enum PimFieldType {
    PimCombo = 1, PimName = 2, PimMobile = 3, PimHomeTel = 5, PimEmail = 7, PimAddress = 10, PimQQ = 12,
    PimDate = 13, PimPicture = 14, PimRemark = 16, PimBlog = 19, PimMSN = 20
};

// One field of a record: kind, icon and content.
class PimRecordCell
{
public:
    PimRecordCell() {}
    PimRecordCell(int type, const QString &name, const QString &value)
        : m_type(type), m_name(name), m_value(value) {}
    PimRecordCell(int type, const QString &name, const QString &value, const QStringList &list)
        : m_type(type), m_name(name), m_value(value), m_list(list) {}

    int getType() const { return m_type; }
    QString getName() const { return m_name; }
    QString getValue() const { return m_value; }
    QStringList getList() const { return m_list; }

private:
    int m_type;
    QString m_name;                 // file name of the icon
    QString m_value;
    QStringList m_list;             // the choices of a combo box
};

#endif
