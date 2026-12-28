#ifndef NK2BKAMEDIT_H
#define NK2BKAMEDIT_H

#include <qobjectlist.h>
#include <qwidget.h>
#include "NK2BKDefine.h"
#include "mydate.h"
#include "pimrecord.h"

// vendor quirk: dealwithKeyPress() takes a long and has "INT32" in its slot name,
// the signals that are connected to it have an int
#ifdef __mips__
#define INT32 long
#else
#define INT32 int
#endif

class QGridLayout;
class QHBoxLayout;
class QLabel;
class QVBoxLayout;
class NK2BKSelSex;
class NKBButton;
class PELineEdit;
class PELineEditDate;
class PETextEdit;
class PEWidget;

// The data of the writer.
class NK2BKAMEdit : public QWidget
{
    Q_OBJECT
public:
    NK2BKAMEdit(const QValueList<PimRecordCell> &record, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NK2BKAMEdit();

    static QValueList<PimRecordCell> initRecordData();
    QValueList<PimRecordCell> get_PimRecord() const;
    void savePimRecord();
    bool pimEdited();

signals:
    void aboutMeChanged();

private slots:
    void to_SavePimRecord();
    void dealwithKeyPress(INT32 key);
    void to_MultiLineEdit(const QString &text);
    void dealwithSetupDate(MyDate &date);
    void textLen(const QString &text);

protected:
    void resizeEvent(QResizeEvent *e);

private:
    void createEditChildWidget();
    int getAttribID(MyDate &date);
    int getStarID(MyDate &date);

    QLabel *m_title;
    QLabel *m_titleText;
    NKBButton *m_saveBtn;
    QHBoxLayout *m_titleLayout;
    PEWidget *m_widget;
    QGridLayout *m_grid;
    QLabel *m_nameLabel;
    PELineEdit *m_name;
    QLabel *m_sexLabel;
    NK2BKSelSex *m_sex;
    QLabel *m_dateLabel;
    PELineEditDate *m_date;
    QLabel *m_attribLabel;
    QLabel *m_attrib;
    QLabel *m_starLabel;
    QLabel *m_star;
    QLabel *m_textLabel;
    PETextEdit *m_text;
    QVBoxLayout *m_layout;
    QObjectList *m_children;
    QValueList<PimRecordCell> m_record;
};

#endif
