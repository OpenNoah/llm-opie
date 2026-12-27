// Looks for the sentence library on the disk and the card.

#ifndef CMSGWINDOW_H
#define CMSGWINDOW_H

#include <qdialog.h>
#include <qlabel.h>
#include <qstring.h>
#include <qstringlist.h>

class CMsgWindow : public QDialog
{
    Q_OBJECT
public:
    CMsgWindow(QWidget *parent = 0, const char *name = 0);
protected:
    void showEvent(QShowEvent *e);
    void timerEvent(QTimerEvent *e);
private:
    bool CheckPackage(const QString &path);
    int SearchSpecifPath(const char *dir, QStringList *list);
    void SearchPackage();

    int     m_missingTimer;          // closes the box
    int     m_foundTimer;            // closes the box
    int     m_searchTimer;
    QLabel *m_pLabel;
};

#endif // CMSGWINDOW_H
