/*
 * SearchFileNameByKeyWnd.h: SearchFileNameByKeyWnd, the input of a part of a book's name.
 *
 * Reconstructed from the vendor binary (208 bytes); member names are ours.
 */
#ifndef SEARCHFILENAMEBYKEYWND_H
#define SEARCHFILENAMEBYKEYWND_H

#include "AbstractWnd.h"

class SearchFileNameByKeyWnd : public NMQWidget
{
    Q_OBJECT
public:
    SearchFileNameByKeyWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = false);
    ~SearchFileNameByKeyWnd();

signals:
    void SearchKeyWords(const QString &words);

public slots:
    void procConfirmSelect();

protected:
    void keyPressEvent(QKeyEvent *e);
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e) { e->accept(); }

private:
    NMLineEdit *m_edit;
    NMQPushButton *m_button;
};

#endif
