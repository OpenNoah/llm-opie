// HBBookSelector: the start window with one button for each of the ten subjects.
//
// Reconstructed from the MultiLearning binary. Class and function names are the vendor's
// (dynamic symbols), the names of members, parameters and files ours.

#ifndef HBBOOKSELECTOR_H
#define HBBOOKSELECTOR_H

#include <nmqwidget.h>
#include <qmap.h>
#include <qstring.h>

class QGridLayout;
class MLEARNItembtn;
class MLWaiting;

class HBBookSelector : public NMQWidget
{
    Q_OBJECT
public:
    HBBookSelector(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = false);
    ~HBBookSelector();

public slots:
    void procIconViewItemClicked(int index);
    void keyPressEvent(QKeyEvent *e);
    void setCurrentItem(int index);
    void enterIntoLearn();
    void procTimer();
    void startWaiting();
    void stopWaiting();

private:
    void initUI();
    void initIconView();

    QString m_title;
    QMap<long, MLEARNItembtn *> m_items;
    int m_current;
    int m_unused;                   // RE: set, never read
    bool m_clicked;
    int m_col;
    int m_row;
    QGridLayout *m_grid;
    MLWaiting *m_waiting;
    QString m_path;
};

#endif
