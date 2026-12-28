#ifndef MSFAVORITES_H
#define MSFAVORITES_H

#include <qwidget.h>
#include <qstring.h>
#include <qlist.h>
#include <qdom.h>


// A question in favfile.xml: path of the lesson, number, reasons, and which training question (-1: none)
struct favSubject
{
    favSubject()
    {
        m_strPath = QString::null;
        m_iTest = -1;
        m_strLabel = QString::null;
        m_iConfig = -1;
    }

    QString m_strPath;
    int m_iTest;
    QString m_strLabel;
    int m_iConfig;
};

class MSFavorites : public QWidget
{
    Q_OBJECT
public:
    MSFavorites(QWidget *parent = 0, char * = 0, WFlags f = 0);
    ~MSFavorites();
    void sort(int *, int);
    static void LabelToFav(int *, int);
    int getLabelIndex(int, int);
    void getValidSubList(const int &);
    void getValidSubList(const QString &);
    void load();
    QString getLabelString();
    void DeleteDataFromFile(int *, int);
    void removeFavoritesSub(int *, int);
    int getPathIndex(const QString &, int);
    int getRightIndex(int, QDomNode);
    favSubject ReadDataFromFile(int);
    int ReadDataFromFile();
    void createSubElement(QDomNode);
    int saveDataToFile();
    void getFavoritesSaveData(int &, int);
    void setSection(QString section) { m_strSection = section; }
    void setErrorType(int type) { m_iErrorType = type; }

public:
    QList<favSubject> m_items;
    favSubject m_item;
    QString m_strFile;
    QDomDocument m_doc;
    QDomNode m_xml;
    QDomElement m_root;
    QDomElement m_favorites;
    QDomElement m_publish;
    QDomElement m_grade;
    QString m_strSavePath;
    int m_iSaveTest;
    QString m_strSaveLabel;
    int m_iSaveConfig;
    int m_iReserved;
    int m_iErrorType;
    QString m_strSection;

    static int *subLabel;
    static int labelcount;
    static int *accordNum;
    static int *accordFlag;
    static int accordCount;
    static QString ChapterName;
};

#endif
