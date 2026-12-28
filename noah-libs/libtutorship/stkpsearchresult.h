// The knowledge points with a word in them, ten on a page (libtutorship.so).
#ifndef STKPSEARCHRESULT_H
#define STKPSEARCHRESULT_H

#include <vector>

#include <qstring.h>

#include "stkp.h"
#include "stqdialog.h"

class QHBox;
class QLabel;
class STQSkinButton;
class WSTextBrowser;

class ST_KPSearchResult : public STQDialog
{
    Q_OBJECT
public:
    ST_KPSearchResult(QString k, QString z, std::vector<tagKp *> *r, QWidget *parent = 0, const char *name = 0);

    static void showWindow(QString k, QString z, std::vector<tagKp *> *r, QWidget *parent);

protected:
    void timerEvent(QTimerEvent *e);

protected slots:
    void procLinkClicked(const QString &link);
    void procNextPage();
    void procPriorPage();

private:
    void organiseData();
    void loadPageByIndex();

    QString keyword;                // 200
    QString zip;                    // 204
    std::vector<tagKp *> *result;   // 208
    int page;                       // 212: from 1
    int pages;                      // 216
    WSTextBrowser *view;            // 220
    QHBox *bar;                     // 224
    QLabel *label;                  // 228
    STQSkinButton *btnNext;         // 232
    STQSkinButton *btnPrior;        // 236
};

#endif
