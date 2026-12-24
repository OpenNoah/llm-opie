#ifndef VLPTUPIAN_H
#define VLPTUPIAN_H

/* vlpTuPian: the settings of a VLPPicture, its picture. 284 bytes. */

#include "nk2dialog.h"
#include "nk2pub.h"
#include <qimage.h>
#include <qcolor.h>

class VLPPicture;
class VLLineEdit;
class vlColorLabel;
class NMFileBrowser;
class QLabel;
class QCheckBox;
class QPushButton;

class vlpTuPian : public NK2Dialog
{
    Q_OBJECT
public:
    vlpTuPian(VLPPicture* object, QWidget* parent = 0, const char* name = 0);
    ~vlpTuPian();

public slots:
    void btnClickOk();
    void getPicFileName();
    void endOpenFile();
    void drawPic();

private:
    vlColorLabel*  m_pColor;       /* +236 the transparent one */
    QLabel*        m_pPicture;     /* +240 */
    QCheckBox*     m_pTrans;       /* +244 */
    QPushButton*   m_pOk;          /* +248 */
    QPushButton*   m_pCancel;      /* +252 */
    QPushButton*   m_pChoice;      /* +256 */
    QString        m_strFile;      /* +260 */
    NMFileBrowser* m_pBrowser;     /* +264 */
    QColor         m_colorBg;      /* +268 */
    VLPPicture* m_pObject;         /* +276 */
    QImage         m_imgOrigin;    /* +280 */
};

#endif /* VLPTUPIAN_H */
