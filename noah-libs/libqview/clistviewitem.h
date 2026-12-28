// The lines of the lists of saved questions, what they stand for, and the packs (libqview.so).
#ifndef CLISTVIEWITEM_H
#define CLISTVIEWITEM_H

#include <qlistview.h>
#include <qstring.h>

// A saved question
struct CRubricReviary
{
    CRubricReviary() {}
    CRubricReviary(const char *p, const char *i, const char *d, const char *s, const char *g, const char *t)
        : packId(p), id(i), date(d), subject(s), grade(g), text(t) {}

    QString packId;
    QString id;
    QString date;
    QString subject;
    QString grade;
    QString text;
};

// A question to be shown again
struct CReviewItem
{
    CReviewItem() : file(QString::null), id(QString::null) {}

    QString file;
    QString id;
};

class CListViewItem : public QCheckListItem
{
public:
    CListViewItem(CRubricReviary &r, QListView *parent);
    ~CListViewItem() {}

    // The text without tags; at most max characters, -1: all
    static QString convertToPlainText(QString &text, int max);

    CRubricReviary item;        // 52
};

#endif
