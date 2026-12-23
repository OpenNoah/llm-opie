#ifndef VLMBACKPIXMAPSET_H
#define VLMBACKPIXMAPSET_H

#include "nk2dialog.h"
#include "vlmcanvasview.h"   /* BACKGROUND_PIXMAP_STYLE */
#include <qbuttongroup.h>

class NMFileBrowser;
class QGroupBox;
class QLineEdit;
class QPushButton;
class QWidget;

/* vlmBackPixmapSet: the 设置底图 dialog, file and placement of the background picture
 * Vendor unit from 0x487c70; 512 bytes. */
class vlmBackPixmapSet : public NK2Dialog
{
    Q_OBJECT
public:
    int getType();
    QString getFileName();
    ~vlmBackPixmapSet();
    vlmBackPixmapSet(QWidget* parent = 0, const char* name = 0);

public slots:
    void choiceType(int);
    void choiceFile();
    void endOpenFile();

private:
    int              m_i236; /* +236 */
    QLineEdit*       m_edit240; /* +240 */
    QString          m_s244; /* +244 */
    QPushButton*     m_button248; /* +248 */
    QPushButton*     m_button252; /* +252 */
    QPushButton*     m_button256; /* +256 */
    QButtonGroup     m_group260; /* +260 */
    QGroupBox*       m_groupBox504; /* +504 */
    NMFileBrowser*   m_browser508; /* +508 */
};

#endif /* VLMBACKPIXMAPSET_H */
