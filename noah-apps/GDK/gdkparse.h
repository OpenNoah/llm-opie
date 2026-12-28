// GDKPARSE: finds the lines, circles, regions .. a step of a solution speaks of, for GDKViewHtml's drawing.
// Reconstructed from the GDK binary; names of the members ours.

#ifndef GDKPARSE_H
#define GDKPARSE_H

#include <qstring.h>

struct tagGdkParse {
    int count;
    int a[60];
    int b[60];
    QString s1[30];
    QString s2[30];
    QString s3[30];
    QString s4[30];
    QString s5[30];
};

tagGdkParse GDKPARSE(QString text);

#endif
