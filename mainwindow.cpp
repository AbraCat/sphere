#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "sphereitem.h"

#include <QGraphicsView>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QGraphicsView* view = new QGraphicsView();
    scene = new QGraphicsScene;
    view->setScene(scene);
    setCentralWidget(view);

    planes = std::vector<SphereItem*>();
}

MainWindow::~MainWindow()
{
    delete ui;
    delete scene;
}

SphereItem* MainWindow::addPlane(IntVector lftUp, IntVector rgtDown)
{
    SphereItem* plane = new SphereItem();
    plane->setPosition(lftUp, rgtDown);

    planes.push_back(plane);
    scene->addItem(plane);

    return plane;
}
