// All that is known about a question, with its films (libqview.so).
#ifndef COPTIONWINDOW_H
#define COPTIONWINDOW_H

#include <qlabel.h>
#include "vmqdialog.h"
#include "vmqskinbutton.h"

class CRubric;
class CTable;
class TableToolTip;

class CStudyButton : public VMQSkinButton
{
    Q_OBJECT
public:
    CStudyButton(const QString &f, const QString &text, QWidget *parent = 0, const char *name = 0);

signals:
    void signal_study(QString &film);

public slots:
    void slot_study();

private:
    QString film;               // 228
};

class CStudyLabel : public QLabel
{
    Q_OBJECT
public:
    CStudyLabel(const QString &f, const QString &text, QWidget *parent = 0, const char *name = 0);

signals:
    void signal_study(QString &film);

public slots:
    void slot_study();

private:
    QString film;               // 228
};

class COptionWindow : public VMQDialog
{
    Q_OBJECT
public:
    COptionWindow(CRubric *r, QWidget *parent = 0, const char *name = 0);
    ~COptionWindow();

    static QString parseBloom(const char *text);
    static QString second2full(int seconds);

protected:
    void paintEvent(QPaintEvent *e);

public slots:
    void slot_return();
    void slot_play(QString &name);
    void procShowCellTip(int row, int col);
    void procShowCellTip(int row, int col, int button, const QPoint &pos);

private:
    void initUI();

    QLabel *lbSubject;          // 200
    QLabel *lbType;             // 204
    QLabel *lbGrade;            // 208
    QLabel *lbTerm;             // 212
    QLabel *lbDifficulty;       // 216
    QLabel *lbTime;             // 220
    QLabel *lbImportance;       // 224
    QLabel *lbScore;            // 228
    QLabel *lbBloom;            // 232
    QLabel *lbStrategies;       // 236
    CRubric *rubric;            // 240
    CTable *table;              // 244
    TableToolTip *tip;          // 248
};

inline QString getBloomName24(int code);

#endif
