// "Searching": a search asked for by another program (see JZSXExtMsg).

#ifndef WDJKTIP_H
#define WDJKTIP_H

#include <qdialog.h>
#include <qlabel.h>
#include <qstring.h>

class WDJKTip : public QDialog
{
    Q_OBJECT
public:
    WDJKTip(QWidget *parent = 0, const char *name = 0);
    ~WDJKTip();
    void setTipInfo(const QString &keyword, const QString &path);
protected:
    void timerEvent(QTimerEvent *e);
public slots:
    void procShowAndFresh();
private:
    void initParams();
    static bool IsChinese(const QChar *c);
    static bool IsChineseComma(const unsigned char *s);
    static int  IsChineseOtherSymbol(const unsigned char *s);
    static bool IsChineseAlpha(const unsigned char *s);
    static bool IsChineseNumeral(const unsigned char *s);

    QLabel *m_label;
    int     m_timer;
    QString m_keyword;
    QString m_path;                     // of the sentence library
    bool    m_chinese;                  // the keyword has a Chinese character
};

#endif // WDJKTIP_H
