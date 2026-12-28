// EditBase: what BooknameAsk and KPointAsk have in common: the buttons to search and to delete.

#ifndef EDITBASE_H
#define EDITBASE_H

#include <qstring.h>
#include <qwidget.h>

class EKQSkinButton;
class QVBox;

class EditBase : public QWidget
{
    Q_OBJECT
public:
    EditBase(QWidget *parent = 0, char *name = 0);
    ~EditBase();

signals:
    void ErrViewClicked();
    void StartAskSignal(bool ok, QString &text);
    void SavePkgClicked();

protected slots:
    virtual void StartSearch();
    virtual void delete_clk();

protected:
    void keyPressEvent(QKeyEvent *e);

    EKQSkinButton *m_search;
    EKQSkinButton *m_delete;
    QVBox *m_buttons;
};

#endif
