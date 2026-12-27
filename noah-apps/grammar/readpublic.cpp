// The helper of grammar's shared header (see readpublic.h).

#include "readpublic.h"
#include <qpixmap.h>
#include <qiconset.h>

// RE: referenced by nothing in the program. The files of a button's three states.
QIconSet createIconSet(const QString &normal, const QString &active, const QString &disabled)
{
    QIconSet set;
    set.setPixmap(QPixmap(normal), QIconSet::Automatic);
    set.setPixmap(QPixmap(active), QIconSet::Automatic, QIconSet::Active);
    set.setPixmap(QPixmap(disabled), QIconSet::Automatic, QIconSet::Disabled);
    return set;
}
