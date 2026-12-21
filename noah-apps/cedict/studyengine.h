/*
 * studyengine.h: the part of libStudyEngine that cedict uses (the word
 * list of the 诺亚词霸 dictionary). The library ships without a header: the
 * class follows the library's symbols (236 bytes from the vendor's operator
 * new call), the parameter names are ours.
 */
#ifndef CEDICT_STUDYENGINE_H
#define CEDICT_STUDYENGINE_H

#include <nmqwidget.h>

class StudyWordList : public NMQWidget
{
    Q_OBJECT
public:
    StudyWordList(QString word, unsigned int index, QWidget *parent = 0,
                  const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
private:
    char m_priv[236 - sizeof(NMQWidget)];
};

#endif
