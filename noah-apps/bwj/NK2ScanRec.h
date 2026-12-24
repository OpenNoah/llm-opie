#ifndef NK2SCANREC_H
#define NK2SCANREC_H

#include <qstringlist.h>
#include <nmqdialog.h>

class QVBoxLayout;
class PETextView;

// Shows a note.
class NK2ScanRec : public NMQDialog
{
    Q_OBJECT
public:
    enum Key { New = 1, Amend = 2, Delete = 3 };

    NK2ScanRec(const QStringList &data, QWidget *parent = 0, const char *name = 0, bool modal = FALSE,
               WFlags f = 0, bool hasTaskBar = TRUE);
    ~NK2ScanRec();

    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    QString GetButtonTip(WindowDecorationInterface::Button b);

signals:
    void NK2ScanRecKey(int key);

private slots:
    void toNK2NewRec();
    void toNK2AmendRec();
    void toNK2DelRec();

private:
    static QString formatData2ScanText(const QStringList &data);

    PETextView *m_view;
    QVBoxLayout *m_layout;
    QString m_text;
};

#endif
