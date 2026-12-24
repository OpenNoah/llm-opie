#ifndef NK2CARDEDITOR_H
#define NK2CARDEDITOR_H

#include <qobjectlist.h>
#include <nmqdialog.h>
#include "pimrecord.h"
#include "cardtables.h"

// RE: vendor quirk: dealwithKeyPress() takes a long and has "INT32" in its slot name,
// the signals that are connected to it have an int
#define INT32 long

class QGridLayout;
class QLabel;
class QVBoxLayout;
class PEComboBox;
class PELineEdit;
class PELineEditDate;
class PELineEditPic;
class PEScrollView;

// Edits the fields of a card.
class NK2CardEditor : public NMQDialog
{
    Q_OBJECT
public:
    NK2CardEditor(const QValueList<PimRecordCell> &record, QWidget *parent = 0, const char *name = 0,
                    bool modal = FALSE, WFlags f = 0, bool hasTaskBar = TRUE);
    ~NK2CardEditor();

    QValueList<PimRecordCell> get_PimRecord() const;

    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    QString GetButtonTip(WindowDecorationInterface::Button b);

private slots:
    void to_SavePimRecord();
    void to_ClearEditRecord();
    void dealwithKeyPress(INT32 key);
    void activated_Ph(int index);
    void picSelected(const QString &file);

protected:
    void keyPressEvent(QKeyEvent *e);
    void resizeEvent(QResizeEvent *e);
    void closeEvent(QCloseEvent *e);

private:
    void createEditChildWidget();
    void addChildInContainer();
    bool pimEdited();
    void clearEditRecord();
    void savePimRecord();
    bool nameExist();
    void showNoName();

    PEScrollView *m_scroll;
    QWidget *m_page;
    QGridLayout *m_grid;
    QLabel *m_label;
    PELineEdit *m_line;
    PELineEditDate *m_date;
    PELineEditPic *m_picture;
    PEComboBox *m_combo;
    QVBoxLayout *m_layout;
    const QObjectList *m_children;      // of m_page: layout, then label and edit of every field
    QValueList<PimRecordCell> m_record;
    uint m_count;
    int m_row;
    int m_type;
    QString m_file;                     // the picture
    bool m_cleared;                     // the fields have been cleared: the card counts as edited
};

#endif
