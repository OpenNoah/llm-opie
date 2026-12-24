#ifndef VLPYUNDONG_H
#define VLPYUNDONG_H

/* vlpYunDong: the settings of a VLPMovingObject, its picture and speeds. 292 bytes. */

#include "nk2dialog.h"
#include "nk2pub.h"
#include <qimage.h>
#include <qcolor.h>

class VLPMovingObject;
class VLLineEdit;
class vlColorLabel;
class NMFileBrowser;
class QLabel;
class QCheckBox;
class QPushButton;

class vlpYunDong : public NK2Dialog
{
    Q_OBJECT
public:
    vlpYunDong(VLPMovingObject* object, QWidget* parent = 0, const char* name = 0);
    ~vlpYunDong();

public slots:
    void btnClickOk();
    void getPicFileName();
    void endOpenFile();
    void drawPic();

private:
    VLLineEdit*    m_pRealSpeed;   /* +236 */
    VLLineEdit*    m_pScreenSpeed; /* +240 */
    vlColorLabel*  m_pColor;       /* +244 the transparent one */
    QLabel*        m_pPicture;     /* +248 */
    QCheckBox*     m_pTrans;       /* +252 */
    QPushButton*   m_pOk;          /* +256 */
    QPushButton*   m_pCancel;      /* +260 */
    QPushButton*   m_pChoice;      /* +264 */
    QString        m_strFile;      /* +268 */
    NMFileBrowser* m_pBrowser;     /* +272 */
    QColor         m_colorBg;      /* +276 */
    VLPMovingObject* m_pObject;    /* +284 */
    QImage         m_imgOrigin;    /* +288 */
};

#endif /* VLPYUNDONG_H */
