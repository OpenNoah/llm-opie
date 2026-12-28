#ifndef AVTNOTE_H
#define AVTNOTE_H

#include <qdom.h>
#include <qlist.h>
#include <qpointarray.h>
#include <qstring.h>
#include <qvaluelist.h>

/* The tools of the notes */
enum { TOOL_PEN = 1, TOOL_FLU = 3, TOOL_ERASER = 4 };

/* One stroke over the text */
class AVTNote
{
public:
    AVTNote() {}

    void resetRect();
    QRect boundingRect();
    QRect lastRect();
    void fillDistList();
    bool contains(const QPoint &p);
    void optimize();

    int penWidth() { return tool == TOOL_PEN ? 3 : tool == TOOL_FLU ? 16 : 1; }

    int tool;
    QPointArray points;
    QRect rect;
    QValueList<double> dists;   // from point to point, and a little more: contains()
};

/* The notes of all texts in one XML file: <root><note flag="..."><item tool="1"><p x="" y=""/>...</item></note></root> */
class AVTNoteDriver
{
public:
    AVTNoteDriver();
    ~AVTNoteDriver();

    void setDataFileName(const QString &name);
    void loadNoteList(const QString &flag);
    void saveNoteList();
    bool addNote(AVTNote *note);
    bool delNote(AVTNote *note);
    QList<AVTNote> *noteList() { return &notes; }

private:
    void createFile();
    void updateToFile();

    QDomDocument doc;
    QString fileName;
    QDomNode noteNode;
    QList<AVTNote> notes;
    bool modified;
};

#endif
