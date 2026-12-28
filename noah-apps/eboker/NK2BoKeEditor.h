#ifndef NK2BOKEEDITOR_H
#define NK2BOKEEDITOR_H

#include <nmqdialog.h>
#include <qobjectlist.h>
#include "NK2BKDefine.h"
#include "pimrecord.h"

// vendor quirk: dealwithKeyPress() takes a long and has "INT32" in its slot name,
// the signals that are connected to it have an int
#ifdef __mips__
#define INT32 long
#else
#define INT32 int
#endif

class QGridLayout;
class QLabel;
class QVBoxLayout;
class PEComboBox;
class PELineEdit;
class PELineEditDate;
class PETextEdit;
class PEWidget;

// 写日志: a page of the diary with weather and recording.
class NK2BoKeEditor : public NMQDialog
{
    Q_OBJECT
public:
    NK2BoKeEditor(const QValueList<PimRecordCell> &record, QWidget *parent = 0, const char *name = 0,
                  bool modal = FALSE, WFlags f = 0, bool hasTaskBar = TRUE);
    ~NK2BoKeEditor();

    QValueList<PimRecordCell> get_PimRecord() const;
    void SaveBoKeRecord(long id, QValueList<PimRecordCell> &record);

    QString GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    QString GetButtonTip(WindowDecorationInterface::Button b);

private slots:
    void to_Record();
    void renameOK(QString &file);
    void to_PlayRec();
    void to_SelEmotion();
    void to_SaveEmotion( const QString &file );
    void to_SavePimRecord();
    void dealwithKeyPress(INT32 key);

protected:
    void keyPressEvent(QKeyEvent *e);
    void closeEvent(QCloseEvent *e);

private:
    QValueList<PimRecordCell> initRecordData();
    void createEditChildWidget();
    void savePimRecord();
    bool pimEdited();
    bool nameExist();
    void showNoName();
    void showRecEdit();
    void showDBErrorMessage(long error);

    PEWidget *m_widget;
    QGridLayout *m_grid;
    QLabel *m_label;
    PELineEdit *m_line;
    PELineEditDate *m_date;
    PEComboBox *m_combo;
    PETextEdit *m_text;
    PELineEdit *m_rec;
    QVBoxLayout *m_layout;
    QObjectList *m_children;
    QValueList<PimRecordCell> m_record;
    unsigned int m_count;
    long m_type;
    QString m_recFile;
    QString m_emotion;
    QString m_oldRecFile;
};

#endif
