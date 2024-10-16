#ifndef PAINTWINDOW_H
#define PAINTWINDOW_H

#include <QMainWindow>
#include <QPainter>
#include <QPaintEvent>
#include "../Cfiles/structs.h"

class PaintWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit PaintWindow(QWidget *parent = nullptr);
    void setObjectData(const brepObj& obj);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    brepObj object;
};

#endif // PAINTWINDOW_H
