#ifndef MSERRFAVORITE_H
#define MSERRFAVORITE_H

#include <qwidget.h>
#include <qdom.h>
#include <qstring.h>

class MSErrFavorite : public QWidget
{
    Q_OBJECT
public:
    MSErrFavorite(QWidget *parent = 0, char * = 0, WFlags f = 0);
    ~MSErrFavorite();
    void load();
    bool isSubCapture(int);
    void setSubFlag(int, int, int);
    bool isSectionCapture(const QString &);
    int getErrCurrCount(QString);
    int getErrFavCount();
    int clearCurrSection();
    int searchIndexFromFile(int);
    int ReadDataFromFile(int);
    int ReadDataFromFile();
    void createSubElement(QDomNode, int);
    int SaveERRData(int *, int);
    void createSubElement(QDomNode);
    int saveDataToFile();
    void getErrFavoritesSaveData(int);

public:
    QString m_strFile;
    int m_iSub1;
    int m_iSub2;
    QDomDocument m_doc;
    QDomNode m_xml;
    QDomElement m_root;
    QDomElement m_error;
    QDomElement m_publish;
    QDomElement m_grade;
    QDomElement m_chapter;
    QDomElement m_section;
    int m_iErrIndex;
    int *m_pErrList;

    static int *sublist;
    static int subcount;
    static QString m_currChapter;
    static QString m_currSection;
};

#endif
