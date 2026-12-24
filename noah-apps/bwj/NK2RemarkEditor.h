#ifndef NK2REMARKEDITOR_H
#define NK2REMARKEDITOR_H

#include <qobjectlist.h>
#include <nmqdialog.h>
#include "pimrecord.h"

// RE: vendor quirk: dealwithKeyPress() takes a long and has "INT32" in its slot name,
// the signals that are connected to it have an int
#define INT32 long

class QGridLayout;
class QLabel;
class QVBoxLayout;
class PELineEdit;
class PELineEditDate;
class PETextEdit;
class PEWidget;

// Edits the fields of a record.
class NK2RemarkEditor : public NMQDialog
{
    Q_OBJECT
public:
    NK2RemarkEditor(const QValueList<PimRecordCell> &record, QWidget *parent = 0, const char *name = 0,
                    bool modal = FALSE, WFlags f = 0, bool hasTaskBar = TRUE);
    ~NK2RemarkEditor();

    QValueList<PimRecordCell> get_PimRecord() const;

    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    QString GetButtonTip(WindowDecorationInterface::Button b);

private slots:
    void to_SavePimRecord();
    void to_ClearEditRecord();
    void dealwithKeyPress(INT32 key);

protected:
    void keyPressEvent(QKeyEvent *e);
    void closeEvent(QCloseEvent *e);

private:
    void createEditChildWidget();
    bool pimEdited();
    void clearEditRecord();
    void savePimRecord();
    bool nameExist();
    void showNoName();

    PEWidget *m_widget;
    QGridLayout *m_grid;
    QLabel *m_label;
    PELineEdit *m_line;
    PELineEditDate *m_date;
    PETextEdit *m_text;
    QVBoxLayout *m_layout;
    const QObjectList *m_children;      // of m_widget: layout, then label and edit of every field
    QValueList<PimRecordCell> m_record;
    uint m_count;
    long m_type;
};

#endif
