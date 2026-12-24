#ifndef NK2CARDSCANREC_H
#define NK2CARDSCANREC_H

#include <qstringlist.h>
#include <nmqdialog.h>
#include "cardtables.h"

class QVBoxLayout;
class PETextView;

// Shows a card.
class NK2CardScanRec : public NMQDialog
{
    Q_OBJECT
public:
    enum Key { New = 1, Amend = 2, Delete = 3 };

    NK2CardScanRec(const QStringList &data, QWidget *parent = 0, const char *name = 0, bool modal = FALSE,
               WFlags f = 0, bool hasTaskBar = TRUE);
    ~NK2CardScanRec();

    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    QString GetButtonTip(WindowDecorationInterface::Button b);

signals:
    void NK2CardScanRecKey(int key);

private slots:
    void toNK2CardNewRec();
    void toNK2CardAmendRec();
    void toCardDelRec();

private:
    void creatTextView();
    static QString formatData2ScanText(const QStringList &data);

    PETextView *m_view;
    QVBoxLayout *m_layout;
    QString m_picture;
    QString m_text;
};

#endif
