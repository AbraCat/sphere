#include "mainwindow.h"

#include <QApplication>
#include <QTimer>

const int planeEdge = 350;

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;

    PlaneItem* plane = w.addPlane({-planeEdge, planeEdge}, {planeEdge, -planeEdge});
    plane->setScale(200);

    Vector Isource = {0.9, 0.9, 0.3};
    plane->setIambient(Isource / 3);

    std::vector<Sphere>::iterator sphere1 = plane->addSphere({-0.75, 0, 0}, {0.6, 0.3, 0.9}, 1);
    std::vector<Sphere>::iterator sphere2 = plane->addSphere({1, 0, 0}, {0.6, 0.3, 0.9}, 0.5);
    // std::vector<Sphere>::iterator sphere3 = plane->addSphere({0, 0.75, 0}, {0.6, 0.3, 0.9}, 0.5);

    double h = 1.3;
    std::vector<Source>::iterator source1 = plane->addSource({2, 0, h}, Isource);
    std::vector<Source>::iterator source2 = plane->addSource({0, -2, h}, {0, 0, 0});

    double angle1 = 0, angle2 = 0;
    // QTimer timer;
    // timer.setInterval(1000 / 10);
    // QObject::connect(&timer, &QTimer::timeout, plane, [plane, source1, source2, &angle1, &angle2]{
    //     source1->pos = Vector(2 * std::cos(angle1), 2 * std::sin(angle1), 0.75);
    //     source2->pos = Vector(-2 * std::cos(angle2), -2 * std::sin(angle2), 0.75);

    //     angle1 += 0.3;
    //     angle2 += 0.1;

    //     plane->update();
    // });
    // timer.start();

    source1->pos = Vector(2 * std::cos(angle1), 2 * std::sin(angle1), h);
    source2->pos = Vector(-2 * std::cos(angle2), -2 * std::sin(angle2), h);
    plane->update();

    w.show();
    return a.exec();
}
