#ifndef SPHEREITEM_H
#define SPHEREITEM_H

#include <QGraphicsObject>

class IntVector
{
public:
    int x, y, z;
};

class Vector
{
public:
    Vector();
    Vector(double x, double y, double z);

    double x, y, z;
};

class FixedVector
{
public:
    Vector p1, p2;
};

Vector operator+(Vector v1, Vector v2);
Vector operator-(Vector v1, Vector v2);
Vector operator*(Vector v1, Vector v2);

Vector& operator+=(Vector& v1, Vector v2);
Vector& operator-=(Vector& v1, Vector v2);
Vector& operator*=(Vector& v, double a);
Vector& operator/=(Vector& v, double a);

Vector operator*(Vector v, double a);
Vector operator/(Vector v, double a);

double operator*(Vector v);
Vector operator!(Vector v);
double operator^(Vector a, Vector b);

Vector ortog(Vector a, Vector n);

Vector fixedToFree(FixedVector v);
FixedVector freeToFixed(Vector v, Vector start);
FixedVector rotateV(FixedVector v, double angle);
Vector limitVector(Vector v, double lower, double upper);

class SphereItem : public QGraphicsObject
{
public:
    SphereItem();
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;

    void setPosition(IntVector lftUp, IntVector rgtDown);
    void setCentre(IntVector centre);
    void setScale(int pixPerUnit);

    void setL(Vector L);
    void setV(Vector V);
    void setBG(Vector bgColor);
    void setIambient(Vector Ia);
    void setImaterial(Vector Im);
    void setIsource(Vector Is);

    IntVector planeToObjectCoord(Vector coord);
    Vector objectToPlaneCoord(IntVector coord);

    bool inRect(IntVector point);

private:
    IntVector lftUp, rgtDown, centre;
    int scale, width, height, specularPow;

    Vector bgColor, Iambient, Imaterial, Isource;
    Vector L, V;
};

#endif // SPHEREITEM_H
