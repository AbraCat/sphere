#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include "sphereitem.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    SphereItem* addPlane(IntVector lftUp, IntVector rgtDown);

private:
    Ui::MainWindow *ui;
    QGraphicsScene* scene;
    std::vector<SphereItem*> planes;
};
#endif // MAINWINDOW_H
