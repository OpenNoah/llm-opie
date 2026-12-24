#ifndef NK2FINA_H
#define NK2FINA_H

#include <qvaluelist.h>
#include <nmqdialog.h>
#include <sqlite3.h>

class QVBoxLayout;
class NK2FinaListView;

extern sqlite3 *ptDBHandle;

#define FINA_DB         "/mnt/UsrDisk/工具/理财高手/理财高手.db"
#define FINA_TABLE      "Fina"

// The window of 理财高手: the list of the records.
class NK2Fina : public NMQDialog
{
    Q_OBJECT
public:
    NK2Fina(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = TRUE);
    ~NK2Fina();

    bool dataBaseisOK();
    static QString getDBErrorMessage(long error);

    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    QString GetButtonTip(WindowDecorationInterface::Button b);

private slots:
    void to_FinaDelRecord();
    void ToNK2FinaCount();
    void listAllRecord();

private:
    void pim_ShowThirdLine();
    void creat_Connect();
    bool InitDataBase();
    int createDataBase();
    void showDBErrorMessage(long error);
    QValueList<int> getRecordNoList();

    NK2FinaListView *m_list;
    QVBoxLayout *m_layout;
    bool b_DataBase;
};

#endif
