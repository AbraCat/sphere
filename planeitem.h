#ifndef PLANEITEM_H
#define PLANEITEM_H

#include "myvector.h"

#include <QGraphicsObject>

class Sphere
{
public:
    Sphere();
    Sphere(Vector Im, Vector pos, double r);

    Vector Imaterial, centre;
    double radius;
};

class Source
{
public:
    Source();
    Source(Vector Is, Vector p);

    Vector Isource, pos;
};

class PlaneItem : public QGraphicsObject
{
public:
    PlaneItem();
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;

    void setPosition(IntVector lftUp, IntVector rgtDown);
    void setCentre(IntVector centre);
    void setScale(int pixPerUnit);

    void setV(Vector V);
    void setBG(Vector bgColor);
    void setIambient(Vector Ia);

    std::vector<Sphere>::iterator addSphere(Vector pos, Vector color, double radius);
    std::vector<Source>::iterator addSource(Vector pos, Vector color);

    IntVector planeToObjectCoord(Vector coord);
    Vector objectToPlaneCoord(IntVector coord);

    bool inRect(IntVector point);

private:
    IntVector lftUp, rgtDown, centre;
    int scale, width, height, specularPow;
    double shadowSmooth;

    Vector bgColor, Iambient, V;

    std::vector<Sphere> spheres;
    std::vector<Source> sources;
};

#endif // PLANEITEM_H
