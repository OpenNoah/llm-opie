// The calls other programs make (libAskEdit.so).
#ifndef EXTASKEDIT_H
#define EXTASKEDIT_H

#include <stddef.h>
#include <qstring.h>
#include <qstringlist.h>

class InputHandle;
class QColor;
class QPainter;
class QWidget;

class ExtAskEdit
{
public:
    // Writes the formula to a PNG file in "path" and gives its name back.
    static QString GetImage(const QString &mathml, const QString &path);
    // Lets the user write a formula (the last one comes from the configuration file); its picture goes to "path". Gives the new MathML and the name of its picture back.
    static QStringList ShowAskEdit(const QString &path, QWidget *parent);
};

// A formula that is ready to be drawn.
struct DMSAskEditInfo
{
    ptrdiff_t handle;           // RE: an InputHandle, or 0; vendor: int, too small for a pointer in 64 bit
    int width;
    int height;
};

extern "C" {
QString NK2_GetImage(const QString &mathml, const QString &path);
QStringList NK2_ShowAskEdit(const QString &path, QWidget *parent);

DMSAskEditInfo DMSGetAskEditInfo(DMSAskEditInfo *old, QString &mathml);
void DMSDrawShap(QPainter &p, DMSAskEditInfo *info);
void DMSDrawShapEx(QPainter &p, DMSAskEditInfo *info, const QColor &color);
void DMSFreeAskEditInfo(DMSAskEditInfo *info);
}

#endif
