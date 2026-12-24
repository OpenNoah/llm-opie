#ifndef NK2CARD_H
#define NK2CARD_H

#include <qvaluelist.h>
#include <nmqdialog.h>
#include "cardtables.h"

class QVBoxLayout;
class NK2CardListView;

// The window of 名片电话: the list of the cards.
class NK2Card : public NMQDialog
{
    Q_OBJECT
public:
    NK2Card(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = TRUE);
    ~NK2Card();

    bool dataBaseisOK();
    static QString getDBErrorMessage(long error);

    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    QString GetButtonTip(WindowDecorationInterface::Button b);

private slots:
    void to_CardDelRecord();
    void ToNK2CardFind();
    void ToNK2CardSetup();
    void slots_DataBaseChaged();
    void listAllRecord(int type);
    void to_SaveSetup(int type, int setup);

private:
    void pim_ShowThirdLine();
    void creat_Connect();
    bool InitDataBase();
    int createDataBase();
    void showDBErrorMessage(long error);
    QValueList<int> getRecordNoList(long type);
    void saveSetupData();
    void getSetupData();

    NK2CardListView *m_list;
    int m_reserved;             // never used
    QVBoxLayout *m_layout;
    bool b_DataBase;
};

#endif
