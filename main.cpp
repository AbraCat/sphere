#include "mainwindow.h"

#include <QApplication>
#include <QTimer>

const int planeEdge = 250;
const double Lx = 3.0, Ly = 0.75, Lz = 1.5, fps = 15, angleStep = 3.1415926 * 85.0 / (fps * 30.0 * 2.0);
Vector Imaterial = {0.6, 0.3, 0.9};
// Vector Imaterial = {0.9, 0.9, 0.9};

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;

    SphereItem* sphere1 = w.addPlane({-planeEdge, planeEdge}, {planeEdge, -planeEdge});
    sphere1->setImaterial(Imaterial);

    QTimer timer;
    timer.setInterval(1000 / fps);
    double angle = 0;

    QObject::connect(&timer, &QTimer::timeout, sphere1, [sphere1, &angle]{
        Vector Isource = {0.6 + 0.3 * std::cos(angle), 0.9, 0.3};
        // Vector Isource = {0.9, 0.9, 0.9};

        sphere1->setIsource(Isource);
        sphere1->setIambient(Isource / 3);

        sphere1->setL({Lx * std::cos(angle), Ly * std::sin(angle), Lz});
        angle += angleStep;
        sphere1->update();
    });

    timer.start();
    w.show();
    return a.exec();
}
