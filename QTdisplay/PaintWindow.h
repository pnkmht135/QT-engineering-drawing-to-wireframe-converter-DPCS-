#ifndef PAINTWINDOW_H
#define PAINTWINDOW_H

#include <QMainWindow>
#include <QPainter>
#include <QPaintEvent>
#include <QPainterPath>
#include "../Cfiles/structs.h"

class PaintWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit PaintWindow(QWidget *parent = nullptr);
    void setObjectData(const brepObj& obj);
    void savePng(QString name);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    brepObj object;
};

class RenderArea : public QWidget
{
    Q_OBJECT

public:
    explicit RenderArea(const QPainterPath &path, QWidget *parent = nullptr)
        : QWidget(parent), path(path), fillRule(Qt::OddEvenFill), rotationAngle(0) {
        // Default values for hardcoded colors and widths
        fillColor = QColorConstants::Svg::blueviolet; // Hardcoded fill color
        penWidth = 1; // Hardcoded pen width
        penColor = QColorConstants::Black; // Hardcoded pen color
    }

    QSize minimumSizeHint() const override {
        return QSize(100, 100); // Minimum size hint
    }

    QSize sizeHint() const override {
        return QSize(850, 600); // Preferred size hint
    }

public slots:

protected:
    void paintEvent(QPaintEvent *event) override {
        QPainter painter(this);
        painter.setPen(QPen(penColor, penWidth)); // Use hardcoded pen color and width
        painter.setBrush(QBrush(fillColor)); // Use hardcoded fill color
        painter.drawPath(path); // Draw the path with the specified settings
    }
private:
        Qt::FillRule fillRule;
        QPainterPath path;
        QColor fillColor; // Hardcoded fill color
        int penWidth; // Hardcoded pen width
        QColor penColor; // Hardcoded pen color
        int rotationAngle;
};

#endif // PAINTWINDOW_H
