/***************************************************************************
 *                                                                         *
 *   DrawPad - a drawing program for Opie Environment                      *
 *                                                                         *
 *   (C) 2002 by S. Prud'homme <prudhomme@laposte.net>                     *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/

#include "texttool.h"

#include "drawpad.h"
#include "drawpadcanvas.h"
#include "page.h"

#include <qlayout.h>
#include <qlineedit.h>
#include <qpushbutton.h>

TextToolDialog::TextToolDialog(QWidget* parent, const char* name)
    : NMQDialog(parent, name, false, 0, true) // np1501: a dialog of the vendor, with buttons
{
    setCaption(tr("插入文本"));
    clearWFlags(WStyle_Minimize | WStyle_ContextHelp);
    setFixedSize(150, 80);
    SetCustomButtons(0);

    m_pLineEdit = new QLineEdit(this);
    m_pLineEdit->setDefInputMethods(16383, 16);

    QVBoxLayout* mainLayout = new QVBoxLayout(this, 4, 6);

    mainLayout->addWidget(m_pLineEdit);

    QHBoxLayout* layout = new QHBoxLayout(this, 4, 6);
    mainLayout->addLayout(layout);

    m_pEnterBtn = new QPushButton(this);
    m_pEnterBtn->setText(tr("确定"));
    m_pEnterBtn->setDefault(true);
    layout->addWidget(m_pEnterBtn);

    m_pCancelBtn = new QPushButton(this);
    m_pCancelBtn->setText(tr("取消"));
    m_pCancelBtn->setAccel(Key_Escape);
    layout->addWidget(m_pCancelBtn);

    connect(m_pEnterBtn, SIGNAL(clicked()), this, SLOT(accept()));
    connect(m_pCancelBtn, SIGNAL(clicked()), this, SLOT(reject()));
}

TextToolDialog::~TextToolDialog()
{
}

QString TextToolDialog::text()
{
    return m_pLineEdit->text();
}

TextTool::TextTool(DrawPad* drawPad, DrawPadCanvas* drawPadCanvas)
    : Tool(drawPad, drawPadCanvas)
{
}

TextTool::~TextTool()
{
}

void TextTool::mousePressEvent(QMouseEvent* e)
{
    TextToolDialog textToolDialog(m_pDrawPad);

    if (textToolDialog.exec(false) == QDialog::Accepted && !textToolDialog.text().isEmpty()) {
        m_pDrawPadCanvas->backupPage();

        QPainter painter;
        painter.begin(m_pDrawPadCanvas->currentPage()->pixmap());
        painter.setPen(m_pDrawPad->pen());
        painter.drawText(e->x(), e->y(), textToolDialog.text());
        painter.end();

        m_pDrawPadCanvas->viewport()->update();
    }
}

void TextTool::mouseReleaseEvent(QMouseEvent* e)
{
    Q_UNUSED(e)
}

void TextTool::mouseMoveEvent(QMouseEvent* e)
{
    Q_UNUSED(e)
}
