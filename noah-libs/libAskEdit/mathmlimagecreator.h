// MathML to a PNG file (libAskEdit.so).
#ifndef MATHMLIMAGECREATOR_H
#define MATHMLIMAGECREATOR_H

#include <qstring.h>

class InputHandle;

class MathMLImageCreator
{
public:
    MathMLImageCreator();
    MathMLImageCreator(const QString &fontFace);
    ~MathMLImageCreator();

    QString create(const QString &path, QString mathml);
    QString outputImage(int width, int height, QString mathml);
    QString getFilename(int width, int height);
    QString formatNum(int n);
    void checkRootDir();
    static QString replace(QString s);

private:
    InputHandle *handle;
    QString rootDir;            // 4
    QString fontFace;           // 8
};

#endif
