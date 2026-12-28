// Looks for a word in the knowledge points (libtutorship.so).
#ifndef STKPSENIORSEARCH_H
#define STKPSENIORSEARCH_H

#include <vector>

#include <qdialog.h>
#include <qstring.h>

#include "stkp.h"

class QLabel;

class ST_KPSeniorSearch : public QDialog
{
    Q_OBJECT
public:
    ST_KPSeniorSearch(QString k, std::vector<tagKp *> *l, std::vector<tagKp *> *r, QWidget *parent = 0, const char *name = 0);
    ~ST_KPSeniorSearch();

    // Puts the points with the word into the second list. Not 0: that failed
    static int KPSeniorSearch(QString k, std::vector<tagKp *> *l, std::vector<tagKp *> *r, QWidget *parent);

protected:
    void timerEvent(QTimerEvent *e);

public slots:
    void procSeniorSearch();

private:
    int closeTimer;                 // 168
    int searchTimer;                // 172
    QLabel *label;                  // 176
    QString keyword;                // 180
    std::vector<tagKp *> *kps;      // 184
    std::vector<tagKp *> *result;   // 188
    std::vector<tagKp *> inName;    // 192
    std::vector<tagKp *> inText;    // 204
    int code;                       // 216
};

#endif
