#include <qpainter.h>
#include <qpe/resource.h>
#include "filemanagerbtn.h"

FileManagerBtn::FileManagerBtn(const QString &normal, const QString &down, const QString &disabled,
                               const QString &text, QWidget *parent, const char *name)
    : QPushButton(parent, name)
{
    setWFlags(getWFlags() | WRepaintNoErase);
    if (normal == QString::null)
        pmNormal = QPixmap();
    else
        pmNormal = Resource::loadPixmap(normal);
    if (down == QString::null)
        pmDown = QPixmap();
    else
        pmDown = Resource::loadPixmap(down);
    if (disabled == QString::null)
        pmDisabled = QPixmap();
    else
        pmDisabled = Resource::loadPixmap(disabled);
    label = text;
}

void FileManagerBtn::drawButton(QPainter *p)
{
    int w = width();
    int h = height();
    if (isEnabled()) {
        if (isDown()) {
            if (!pmDown.isNull()) {
                p->drawPixmap(0, 0, pmDown);
            } else {
                QPushButton::drawButton(p);
                return;
            }
        } else {
            if (!pmNormal.isNull()) {
                p->drawPixmap(0, 0, pmNormal);
            } else {
                QPushButton::drawButton(p);
                return;
            }
        }
        p->drawText(0, 0, w, h, AlignCenter, label);
        if (hasFocus())
            p->drawWinFocusRect(2, 2, w - 4, h - 4);
    } else {
        if (pmDisabled.isNull()) {
            p->drawPixmap(0, 0, pmNormal);
            p->setPen(gray);
            p->drawText(0, 0, w, h, AlignCenter, label);
        } else {
            p->drawPixmap(0, 0, pmDisabled);
        }
    }
}
