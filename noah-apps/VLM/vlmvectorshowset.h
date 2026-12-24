#ifndef VLMVECTORSHOWSET_H
#define VLMVECTORSHOWSET_H

#include <nmqdialog.h>
#include "nk2pub.h"

class QPushButton;
class QWidget;
class VLMNumLineEdit;
class vlColorLabel;

/* vlmVectorShowSet: the 矢量显示设置 dialog, scales and colours of the drawn vectors
 * Vendor unit from 0x482390; 360 bytes. */
class vlmVectorShowSet : public NMQDialog
{
    Q_OBJECT
public:
    ~vlmVectorShowSet();
    vlmVectorShowSet(QWidget* parent = 0, const char* name = 0, bool modal = false,
        WFlags fl = 0, bool hasTaskBar = false);

public slots:
    void clickOk();

private:
    vlColorLabel*    m_color212; /* +212 */
    vlColorLabel*    m_color216; /* +216 */
    vlColorLabel*    m_color220; /* +220 */
    vlColorLabel*    m_color224; /* +224 */
    vlColorLabel*    m_color228; /* +228 */
    vlColorLabel*    m_color232; /* +232 */
    vlColorLabel*    m_color236; /* +236 */
    vlColorLabel*    m_color240; /* +240 */
    vlColorLabel*    m_color244; /* +244 */
    vlColorLabel*    m_color248; /* +248 */
    vlColorLabel*    m_color252; /* +252 */
    void*            m_unused256[21];  /* +256 no unit uses them */
    VLMNumLineEdit*  m_edit340; /* +340 */
    VLMNumLineEdit*  m_edit344; /* +344 */
    VLMNumLineEdit*  m_edit348; /* +348 */
    QPushButton*     m_button352; /* +352 */
    QPushButton*     m_button356; /* +356 */
};

#endif /* VLMVECTORSHOWSET_H */
