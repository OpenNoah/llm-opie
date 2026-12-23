#ifndef DMSSHOWWIDGET_H
#define DMSSHOWWIDGET_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqwidget.h"
#include <qdom.h>
#include <qstring.h>

class QEvent;
class QObject;
class QTabWidget;
class QTextView;

class DMSShowWidget : public NMQWidget
{
    Q_OBJECT
public:
    DMSShowWidget(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    virtual ~DMSShowWidget();
    virtual bool eventFilter(QObject *, QEvent *);
    void setXMLFile(QString);
    void loadXMLFile(QString);
    QString dealHtmlSubSup(QString);
    QString string2img(QString, QString, int);
    void initUI();
    QString getNodeText(QDomDocument &, QString);

public slots:
    void clickedSyncBtn();
    void clickedParseBtn();
    void clickedExtraBtn();
    void clickedOperBtn();

public:
    int                     m_200[4];    // not seen in use
    bool                    m_216;    // only written
    QString                 m_220;
    QString                 m_224;
    QString                 m_228;
    QString                 m_232;
    QString                 m_236;
    QString                 m_240;
    QString                 m_244;
    QString                 m_248;
    QString                 m_252;
    QTabWidget *            m_256;
    QTextView *             m_260;
    QTextView *             m_264;
    QTextView *             m_268;
    QTextView *             m_272;
};

#endif
