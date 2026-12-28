#ifndef NK2BKABOUTME_H
#define NK2BKABOUTME_H

#include <qwidget.h>
#include "NK2BKDefine.h"
#include "pimrecord.h"

class QHBoxLayout;
class QLabel;
class QMessageBox;
class QVBoxLayout;
class NK2BKAMEdit;
class NK2BKAMPic;

// 关于我: picture and data of the writer.
class NK2BKAboutMe : public QWidget
{
    Q_OBJECT
public:
    NK2BKAboutMe(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NK2BKAboutMe();

    void toDealwithAboutMe();
    static QValueList<PimRecordCell> ReadRecordData();

signals:
    void aboutMeChanged();

public slots:
    void NK2BKsavePic();

private slots:
    void saveAboutMe();

private:
    static QValueList<int> getRecordNoList();
    static QStringList getCurRecordData(unsigned long id);
    bool SaveBKAMRecord(long id, QValueList<PimRecordCell> &record);
    void showDBErrorMessage(long error);

    NK2BKAMPic *m_pic;
    NK2BKAMEdit *m_edit;
    QLabel *m_line;
    QHBoxLayout *m_layout;
    QVBoxLayout *m_mainLayout;
    QMessageBox *m_saved;
};

#endif
