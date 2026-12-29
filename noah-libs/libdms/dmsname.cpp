// Names of new objects: a letter or word per kind, with a number once the letters are used up, and the list of all names in use.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <qdatastream.h>

#include "dmsglobals.h"
#include "dmshandle.h"

// without θ and π
static const QString s_angleNames[] = {
    "α", "β", "γ", "δ", "ε", "ζ", "η", "ι", "κ", "λ", "μ",
    "ν", "ξ", "ο", "ρ", "σ", "τ", "υ", "φ", "χ", "ψ", "ω"
};

// without e, i, o, v, x and y
static const QString s_smallNames[] = {
    "a", "b", "c", "d", "f", "g", "h", "j", "k", "l",
    "m", "n", "p", "q", "r", "s", "t", "u", "w", "z"
};

// without T, V and X
static const QString s_pointNames[] = {
    "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L",
    "M", "N", "O", "P", "Q", "R", "S", "U", "W", "Y", "Z"
};

int indexAngleName = 0;
int indexName_az = 0;
int indexName_AZ = 0;
int indexVectorName = 0;
int indexCalculateName = 0;
int indexMeasureName = 0;
int indexTextName = 0;
int indexImageName = 0;
int indexRatioName = 0;
std::list<QString> m_namelist;

int nameCollionCheck(QString name);

QString allotName(NameType type)
{
    QString name;
    int n;
    switch (type) {
    case NamePoint:
        n = indexName_AZ / 23;
        name = s_pointNames[indexName_AZ % 23];
        if (n > 0)
            name += QString::number(n);
        indexName_AZ++;
        break;
    case NameMeasure:
        name = "Measure" + QString::number(indexMeasureName);
        indexMeasureName++;
        break;
    case NameCalculate:
        name = "Cal" + QString::number(indexCalculateName);
        indexCalculateName++;
        break;
    case NameAngle:
        n = indexAngleName;
        if (m_phandle->m_600 < 2) {
            name = QString("∠") + QString::number(indexAngleName + 1);
        } else {
            name = QString("∠") + s_angleNames[n % 22];
            n = n / 22;
            if (n > 0)
                name += QString::number(n);
        }
        indexAngleName++;
        break;
    case NameVector:
        name = "V";
        name += QString::number(indexVectorName);
        indexVectorName++;
        break;
    case NameText:
        name = "T";
        name += QString::number(indexTextName);
        indexTextName++;
        break;
    case NameImage:
        name = "Image";
        name += QString::number(indexImageName);
        indexImageName++;
        break;
    case NameRatio:
        name = "k";
        name += QString::number(indexRatioName);
        indexRatioName++;
        break;
    default:
        n = indexName_az / 20;
        name = s_smallNames[indexName_az % 20];
        if (n > 0)
            name += QString::number(n);
        indexName_az++;
        break;
    }
    if (nameCollionCheck(name))
        name = allotName(type);
    return name;
}

void loadNameIndex(QDataStream &s)
{
    int version;
    s >> version;
    if (version >= 1) {
        s >> indexAngleName;
        s >> indexName_az;
        s >> indexName_AZ;
        s >> indexVectorName;
        s >> indexCalculateName;
        s >> indexMeasureName;
        s >> indexTextName;
        s >> indexImageName;
        m_namelist.clear();
        int n;
        s >> n;
        QString name;
        for (int i = 0; i < n; i++) {
            s >> name;
            m_namelist.push_back(name);
        }
    }
    if (version >= 2)
        s >> indexRatioName;
}

// 0 if the name was free (and not a constant of the formulas); it is in the list then.
int nameCollionCheck(QString name)
{
    if (name == "e" || name == "PI")
        return 1;
    std::list<QString>::iterator it;
    for (it = m_namelist.begin(); it != m_namelist.end(); ++it) {
        QString s = *it;
        if (s == name)
            return 1;
    }
    m_namelist.push_back(name);
    return 0;
}

void removeObjectName(QString name)
{
    for (std::list<QString>::iterator it = m_namelist.begin(); it != m_namelist.end(); ++it) {
        QString s = *it;
        if (s == name) {
            m_namelist.remove(name);
            break;
        }
    }
    // all of them, whatever the kind of the object was (vendor)
    if (indexAngleName > 0)
        indexAngleName--;
    if (indexName_az > 0)
        indexName_az--;
    if (indexName_AZ > 0)
        indexName_AZ--;
    if (indexVectorName > 0)
        indexVectorName--;
    if (indexCalculateName > 0)
        indexCalculateName--;
    if (indexMeasureName > 0)
        indexMeasureName--;
    if (indexTextName > 0)
        indexTextName--;
    if (indexImageName > 0)
        indexImageName--;
    if (indexRatioName > 0)
        indexRatioName--;
}

void initNameIndex()
{
    indexAngleName = 0;
    indexName_az = 0;
    indexName_AZ = 0;
    indexVectorName = 0;
    indexCalculateName = 0;
    indexMeasureName = 0;
    indexTextName = 0;
    indexImageName = 0;
    indexRatioName = 0;
    m_namelist.clear();
}

// Part of every drawing file; version 2 has indexRatioName at the end.
void saveNameIndex(QDataStream &s)
{
    s << 2;
    s << indexAngleName;
    s << indexName_az;
    s << indexName_AZ;
    s << indexVectorName;
    s << indexCalculateName;
    s << indexMeasureName;
    s << indexTextName;
    s << indexImageName;
    s << (int)m_namelist.size();
    for (std::list<QString>::iterator it = m_namelist.begin(); it != m_namelist.end(); ++it)
        s << *it;
    s << indexRatioName;
}

void decNameIndex(NameType type)
{
    switch (type) {
    case NamePoint:
        if (indexName_AZ > 0)
            indexName_AZ--;
        break;
    case NameAngle:
        if (indexAngleName > 0)
            indexAngleName--;
        break;
    case NameVector:
        if (indexVectorName > 0)
            indexVectorName--;
        break;
    case NameMeasure:
        if (indexMeasureName > 0)
            indexMeasureName--;
        break;
    case NameCalculate:
        if (indexCalculateName > 0)
            indexCalculateName--;
        break;
    case NameText:
        if (indexTextName > 0)
            indexTextName--;
        break;
    case NameImage:
        if (indexImageName > 0)
            indexImageName--;
        break;
    case NameRatio:
        if (indexRatioName > 0)
            indexRatioName--;
        break;
    default:
        if (indexName_az > 0)
            indexName_az--;
        break;
    }
}
