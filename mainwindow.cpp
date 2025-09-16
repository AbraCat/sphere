#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "planeitem.h"

#include <QGraphicsView>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QGraphicsView* view = new QGraphicsView();
    scene = new QGraphicsScene;
    view->setScene(scene);
    setCentralWidget(view);

    planes = std::vector<PlaneItem*>();
}

MainWindow::~MainWindow()
{
    delete ui;
    delete scene;
}

PlaneItem* MainWindow::addPlane(IntVector lftUp, IntVector rgtDown)
{
    PlaneItem* plane = new PlaneItem();
    plane->setPosition(lftUp, rgtDown);

    planes.push_back(plane);
    scene->addItem(plane);

    return plane;
}
