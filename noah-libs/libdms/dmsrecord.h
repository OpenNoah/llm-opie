#ifndef DMSRECORD_H
#define DMSRECORD_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <iostream>     // vendor: not used

#include <qlist.h>
#include <qarray.h>
#include <qmap.h>
#include <qobject.h>
#include <qstring.h>
#include <vector>
#include <string.h>

class DMSAction;
class DMSBaseAttribute;
class DMSPopupMenu;
class DMSRecordItem;
class DmsSkinButton;
class QDataStream;
class QEvent;
class QGList;
class QTimer;

class DMSRecord : public QObject
{
    Q_OBJECT
public:
#ifndef __mips__
    // The vendor's constructor leaves members unset that are read later. They are 0 here.
    static void *operator new(size_t size) { return memset(::operator new(size), 0, size); }
#endif
    DMSRecord();
    virtual ~DMSRecord();
    void addCurrOperObj(int, QString);
    void addCurrOperObj(int, QString, int, int);
    void addNewOperObj(int, QString);
    void addEventOperObj(QEvent *);
    void load(QDataStream &);
    int findIdinMenuBar(DMSPopupMenu *, QString);
    void vioceTTS(QString);
    void addCurrOperObj(DMSRecordItem *);
    void addNewOperObj(DMSRecordItem *);
    void addMenuBar(QString, DMSPopupMenu *);
    void addMenuItem(QString, DMSAction *);
    void addToolBar(QString, DmsSkinButton *);
    void stopRecord();
    void hideAllPopupMenu();
    void save(QDataStream &);
    void initRecord(bool);
    void playRecord();
    void pauseRecord();
    void playRecordContinue();
    void initTTS();
    void stopTTS();
    void convertScreen(int &, int &);

public slots:
    void execOperation();

signals:
    void playRecordEnded();

public:
    QList<DMSRecordItem> *  m_36;
    QTimer *                m_40;
    int                     m_44;
    int                     m_48;
    bool                    m_52;
    bool                    m_53;
    bool                    m_54;
    int                     m_56;
    int                     m_60;
    int                     m_64;
    QMap<QString, DMSPopupMenu*> m_68;
    QMap<QString, DmsSkinButton*> m_72;
    QMap<QString, DMSAction*> m_76;
};

class DMSRecordItem
{
public:
    DMSRecordItem(int, QString);
    DMSRecordItem();
    void autoCreateTtsText();
    QString parseGlitterName();
    void load(QDataStream &);
    static DMSBaseAttribute *getObjectFromName(QString);
    void createByteBuffer();
    void parseByteBuffer();
    void save(QDataStream &);
    QString getParameter(int);
    QString getGlitterIndex(int);
    void setTtsText(QString);
    // inline in the vendor's header, names ours
    QString name() { return m_4; }
    QString ttsText() { return m_20; }

public:
    int                     m_0;
    QString                 m_4;
    std::vector<QString>    m_8;
    QString                 m_20;
    int                     m_24;
    QString                 m_28;
    std::vector<QString>    m_32;
    QArray<char>            m_44;
};

#endif
