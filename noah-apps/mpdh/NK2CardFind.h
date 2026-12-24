#ifndef NK2CARDFIND_H
#define NK2CARDFIND_H

#include <qvaluelist.h>
#include <nmqdialog.h>
#include "cardtables.h"

class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;

// Asks for a word and a column and shows the cards that contain it.
class NK2CardFind : public NMQDialog
{
    Q_OBJECT
public:
    NK2CardFind(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = TRUE);
    ~NK2CardFind();

    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    QString GetButtonTip(WindowDecorationInterface::Button b);

private slots:
    void slots_DataBaseChaged();
    void to_FindRecord();
    void to_Close();

signals:
    void DataBaseChaged();

private:
    void creat_Connect();
    QValueList<int> getFindRecNoList();

    QComboBox *m_combo;
    QLineEdit *m_edit;
    QPushButton *m_notFound;
    QLabel *m_label;
    QLabel *m_label2;
};

#endif
