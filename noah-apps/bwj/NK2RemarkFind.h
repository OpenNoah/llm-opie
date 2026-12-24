#ifndef NK2REMARKFIND_H
#define NK2REMARKFIND_H

#include <nmqdialog.h>

class QLabel;
class QLineEdit;
class QPushButton;

// Asks for a word and shows the notes that contain it.
class NK2RemarkFind : public NMQDialog
{
    Q_OBJECT
public:
    NK2RemarkFind(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = TRUE);
    ~NK2RemarkFind();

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
    QString getRecordAllData(long id);

    QLineEdit *m_edit;
    QLabel *m_label;
    QPushButton *m_notFound;
};

#endif
