// "Right" or "wrong", with a picture, for a second.

#ifndef WDJKANSWERRESULT_H
#define WDJKANSWERRESULT_H

#include <nmqdialog.h>
#include <qlabel.h>

enum T_INFO_Type { INFO_RIGHT, INFO_WRONG };

class WDJKAnswerResult : public NMQDialog
{
    Q_OBJECT
public:
    WDJKAnswerResult(T_INFO_Type type, QWidget *parent = 0, const char *name = 0);
    ~WDJKAnswerResult();
signals:
    void resultClose();
protected slots:
    void procTimeOut();
    void initUIForShow(const T_INFO_Type type);
private:
    QLabel *m_pPicture;
    QLabel *m_pText;
};

#endif // WDJKANSWERRESULT_H
