#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPoint>
#include "../Cfiles/structs.h"
#include "PaintWindow.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    // void paintEvent(QPaintEvent *event) override;

private:
    Ui::MainWindow *ui;
    PaintWindow* paintWindow; // Pointer to the paint window
    brepObj object; // Declare object as a member variable

private slots:
    void on_submitGraphs_clicked();
    void on_Transform_clicked();
    void on_Slice_clicked();
    void on_Project_clicked();
    void on_Save_clicked();
};

#endif // MAINWINDOW_H
