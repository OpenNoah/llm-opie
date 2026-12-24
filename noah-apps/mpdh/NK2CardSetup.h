#ifndef NK2CARDSETUP_H
#define NK2CARDSETUP_H

#include <nmqdialog.h>
#include "cardtables.h"

class QButtonGroup;
class QGridLayout;
class QLabel;
class QRadioButton;
class QVBoxLayout;

// Which cards the list shows and which number of them.
class NK2CardSetup : public NMQDialog
{
    Q_OBJECT
public:
    NK2CardSetup(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = TRUE);
    ~NK2CardSetup();

    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    QString GetButtonTip(WindowDecorationInterface::Button b);

private slots:
    void SaveSetup();
    void leftSetFocus(int id);
    void rightSetFocus(int id);

signals:
    void NK2CardSetupOK(int type, int setup);

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    QLabel *m_label;
    QButtonGroup *m_kinds;
    QButtonGroup *m_numbers;
    QRadioButton *m_radio;
    QVBoxLayout *m_layout;
    QGridLayout *m_grid;
};

#endif
