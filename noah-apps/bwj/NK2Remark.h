#ifndef NK2REMARK_H
#define NK2REMARK_H

#include <qvaluelist.h>
#include <nmqdialog.h>
#include <sqlite3.h>

class QVBoxLayout;
class NK2RemarkListView;

extern sqlite3 *ptDBHandle;

#define REMARK_DB       "/mnt/UsrDisk/工具/备忘记事/备忘记事.db"
#define REMARK_TABLE    "Remark"

// The window of 备忘记事: the list of the notes.
class NK2Remark : public NMQDialog
{
    Q_OBJECT
public:
    NK2Remark(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = TRUE);
    ~NK2Remark();

    bool dataBaseisOK();
    static QString getDBErrorMessage(long error);

    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    QString GetButtonTip(WindowDecorationInterface::Button b);

private slots:
    void to_RemarkDelRecord();
    void ToNK2RemarkFindRecord();
    void slots_DataBaseChaged();

private:
    void pim_ShowThirdLine();
    void creat_Connect();
    bool InitDataBase();
    int createDataBase();
    void showDBErrorMessage(long error);
    QValueList<int> getRecordNoList();
    void listAllRecord();

    NK2RemarkListView *m_list;
    QVBoxLayout *m_layout;
    bool b_DataBase;
};

#endif
