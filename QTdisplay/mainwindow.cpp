#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QPainter>
#include <QPaintEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Set two points for demonstration
    m_point1 = QPoint(50, 50); // Starting point
    m_point2 = QPoint(200, 150); // Ending point
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);

    painter.setPen(QPen(Qt::black, 3)); // Set pen color and width
    painter.drawLine(m_point1, m_point2); // Draw the line between the two points
}

MainWindow::~MainWindow()
{
    delete ui;
}
