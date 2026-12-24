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

#ifndef DRAWPAD_H
#define DRAWPAD_H

#include <qbrush.h>
#include <qcolor.h>
#include <qpen.h>
#include <qstring.h>
#include <qwidget.h>

class DrawPadCanvas;
class Tool;

class QClipboard;

// np1501: the drawing, without menu and tool bars; those are in NK2Artist and NK2ArtistTool
class DrawPad : public QWidget
{
    Q_OBJECT

public:
    DrawPad(QWidget* parent = 0, const char* name = 0, WFlags fl = 0);
    ~DrawPad();

    Tool* tool() { return m_pTool; }
    QPen pen() { return m_pen; }
    QBrush brush() { return m_brush; }

    bool antiAliasing();

    // np1501
    QColor color() { return m_color; }
    QString fileName() { return m_fileName; }
    bool isEdited() { return m_edited; }
    void resumeBakTool();

signals:
    void sendSaveFileSignal();
    void sendStampToolChange(int mode);

public slots:
    void pastePixmap();
    void cutPixmap();
    void copyPixmap();
    void savePixmap(const QString& fileName);
    void newPixmap();
    void loadPixmap(const QString& fileName);
    void setPainterMode(int mode, int item);
    void setStamp(const QString& name);
    void setPainterColor(const QColor& color);
    void setEditFlag();
    bool saveEditFile();
    void dealSpecial();

#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent* e);
#endif

private slots:
    void changeToolTo();
    void finishStartup();

    void newPage();
    void clearPage();
    void deletePage();

    void slotAppMessage( const QCString&, const QByteArray& );

    void setPointTool();
    void setLineTool();
    void setRectangleTool();
    void setFilledRectangleTool();
    void setClearedRectangleTool();
    void setEllipseTool();
    void setFilledEllipseTool();
    void setClearedEllipseTool();
    void setTextTool();
    void setFillTool();
    void setEraseTool();
    void setSelectedRectangleTool();

    void changePenWidth(int value);
    void changePenColor(const QColor& color);
    void changeBrushColor(const QColor& color);

    void updateView();

    void deleteAll();
    void importPage();
    void exportPage();
    void thumbnailView();
    void pageInformation();

private:
    void loadConfig();
    void saveConfig();
    void initUI();
    QString getPicturePath();

    QString m_fileName;
    QString m_format;

    DrawPadCanvas* m_pDrawPadCanvas;

    Tool* m_pTool;
    Tool* m_pBakTool; // put aside while something is pasted
    QPen m_pen;
    QBrush m_brush;

    QClipboard* m_pClipboard;
    QColor m_color;
    bool m_edited;
    int m_copies; // pictures cut or copied
};

#endif // DRAWPAD_H
