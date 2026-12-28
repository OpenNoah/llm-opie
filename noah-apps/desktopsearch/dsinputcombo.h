// desktopsearch (np1501): the input field with the list of the last searches. np1501/notes/60-system-programs.md
#ifndef DSINPUTCOMBO_H
#define DSINPUTCOMBO_H

#include <qcombobox.h>
#include <qlineedit.h>
#include <qlistbox.h>

class DSInputCombo : public QComboBox
{
    Q_OBJECT
public:
    DSInputCombo(QWidget *parent = 0);
    ~DSInputCombo();
    QString searchKey();
    void setClueText();

signals:
    void sigReceiveEnter();

protected:
    void resizeEvent(QResizeEvent *);
    bool eventFilter(QObject *, QEvent *);

protected slots:
    void clearFlag();

private:
    bool m_clue;                // the field shows the request to enter a key
    QListBox *m_listBox;
    QLineEdit *m_edit;
};

#endif
