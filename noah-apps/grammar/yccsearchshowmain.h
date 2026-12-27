// YccSearchShowMain: the texts that were found, as links.

#ifndef YCCSEARCHSHOWMAIN_H
#define YCCSEARCHSHOWMAIN_H

#include <qstring.h>
#include "gram.h"
#include <nmqdialog.h>

class QLabel;
class QHBoxLayout;
class QVBoxLayout;
class QScrollBar;
class WSTextBrowser;
class yccButton;

class YccSearchShowMain : public NMQDialog
{
    Q_OBJECT
public:
    YccSearchShowMain(QString key, QString file, QWidget *parent = 0, QString title = QString::null, bool modal = FALSE,
                      WFlags f = 0, bool hasTaskBar = FALSE);
    ~YccSearchShowMain();

public slots:
    void clickList(const QString &href);
    void clickStep(int value);
    void lastButClk();
    void nextButClk();

protected:
    void showEvent(QShowEvent *e);

private:
    void inint(QString key, QString file);      // searches and shows
    GramHandle searchInit(QString file);
    QString createTitle(QString name, int id, QString key);
    QString createData(char *text, QString key);
    void showTau();                     // enables the buttons for the page before and after

    yccButton *m_last;              // +212
    yccButton *m_next;              // +216
    QLabel *m_bar;                  // +220
    QLabel *m_number;               // +224 "第n页 共n页"
    WSTextBrowser *m_view;          // +228
    QVBoxLayout *m_layout;          // +232
    QHBoxLayout *m_barLayout;       // +236
    GramHandle m_gram;              // +240
    int m_count;                    // +244 texts found
    int m_page;                     // +248
    int m_pages;                    // +252
    int m_pageHeight;               // +256
    int m_lineStep;                 // +260
    int m_pos;                      // +264
    int m_height;                   // +268
    QString m_inName;               // +272 the texts with the key in the name
    QString m_inText;               // +276 the others
    QString m_key;                  // +280
    QString m_file;                 // +284
    QScrollBar *m_scroll;           // +288
};

#endif
