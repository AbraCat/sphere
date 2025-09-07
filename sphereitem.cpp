#include "sphereitem.h"

#include <QPainter>

Vector fixedToFree(FixedVector v) { return v.p2 - v.p1; }
FixedVector freeToFixed(Vector v, Vector start) { return {start, start + v}; }

Vector::Vector() {};

Vector::Vector(double x, double y, double z)
{
    this->x = x;
    this->y = y;
    this->z = z;
}

Vector operator+(Vector v1, Vector v2) { return {v1.x + v2.x, v1.y + v2.y, v1.z + v2.z}; }
Vector operator-(Vector v1, Vector v2) { return {v1.x - v2.x, v1.y - v2.y, v1.z - v2.z}; }
Vector operator*(Vector v1, Vector v2) { return {v1.x * v2.x, v1.y * v2.y, v1.z * v2.z}; }

Vector& operator+=(Vector& v1, Vector v2) { v1 = v1 + v2; return v1; }
Vector& operator-=(Vector& v1, Vector v2) { v1 = v1 - v2; return v1; }
Vector& operator*=(Vector& v, double a) { v = v * a; return v; }
Vector& operator/=(Vector& v, double a) { v = v / a; return v; }

Vector operator*(Vector v, double a) { return {v.x * a, v.y * a, v.z * a}; }
Vector operator/(Vector v, double a) { return {v.x / a, v.y / a, v.z / a}; }

double operator*(Vector v) { return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z); }
Vector operator!(Vector v) { return v / (*v); }
double operator^(Vector a, Vector b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

Vector ortog(Vector a, Vector n)
{
    // (a - tn, n) = 0
    // (a, n) - t|n|^2 = 0
    // t = (a, n) / |n|^2
    double t = (a ^ n) / std::pow(*n, 2);
    return a - n * t;
}

SphereItem::SphereItem()
{
    scale = 200;
    specularPow = 15;
    V = {0, 0, 3};
    bgColor = {0, 0, 0};
}

QRectF SphereItem::boundingRect() const
{
    return QRectF(-width / 2 - 1, -height / 2 - 1, width + 2, height + 2);
}

void SphereItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    painter->save();
    painter->setPen(QPen(QBrush(Qt::black), 0));
    painter->setBrush(Qt::black);
    painter->drawRect(-width / 2, -height / 2, width, height);

    painter->setBrush(Qt::transparent);
    for (int i = -width / 2; i < width / 2; ++i)
    {
        for (int j = -height / 2; j < height / 2; ++j)
        {
            Vector p = {i * 1.0 / scale, j * 1.0 / scale, 0};
            Vector color = bgColor;
            if (*p < 1)
            {
                double z = std::sqrt(1 - p.x * p.x - p.y * p.y);
                p.z = z;
                color = Imaterial * Iambient;

                Vector L1 = L - p;
                double cosA = (!L1) ^ (!p);
                if (cosA >= 0) color += Imaterial * Isource * cosA;

                Vector ort = ortog(L1, p);
                Vector L2 = L1 - ort * 2, PV = V - p;
                double cosB = ((!PV) ^ (!L2));
                double coeff = std::pow(cosB, specularPow);
                if (cosB >= 0) color += Isource * coeff;
            }

            color = limitVector(color, 0, 1);
            color *= 255;

            painter->setPen(QColor(color.x, color.y, color.z));
            painter->drawPoint(i, -j);
        }
    }

    painter->restore();
}

FixedVector rotateV(FixedVector v, double angle)
{
    Vector pAdjust = v.p2 - v.p1;

    double sinA = std::sin(angle), cosA = std::cos(angle);
    Vector newAdjust = {pAdjust.x * cosA - pAdjust.y * sinA, pAdjust.x * sinA + pAdjust.y * cosA, pAdjust.z};
    return {v.p1, v.p1 + newAdjust};
}

Vector limitVector(Vector v, double lower, double upper)
{
    if (v.x < lower) v.x = lower;
    if (v.y < lower) v.y = lower;
    if (v.z < lower) v.z = lower;

    if (v.x > upper) v.x = upper;
    if (v.y > upper) v.y = upper;
    if (v.z > upper) v.z = upper;

    return v;
}

void SphereItem::setPosition(IntVector lftUp, IntVector rgtDown)
{
    this->lftUp = lftUp;
    this->rgtDown = rgtDown;

    width = rgtDown.x - lftUp.x;
    height = lftUp.y - rgtDown.y;

    int centreX = (lftUp.x + rgtDown.x) / 2, centreY = (lftUp.y + rgtDown.y) / 2;
    setPos(centreX, -centreY);
}

void SphereItem::setCentre(IntVector centre) { this->centre = centre; }
void SphereItem::setScale(int scale) { this->scale = scale; }

void SphereItem::setL(Vector L) {this->L = L;}
void SphereItem::setV(Vector V) {this->V = V;}

void SphereItem::setBG(Vector bgColor) {this->bgColor = bgColor;}
void SphereItem::setIambient(Vector Ia) {this->Iambient = Ia;}
void SphereItem::setImaterial(Vector Im) {this->Imaterial = Im;}
void SphereItem::setIsource(Vector Is) {this->Isource = Is;}

bool SphereItem::inRect(IntVector point)
{
    return point.x > -width / 2 && point.x < width / 2 && point.y > -height / 2 && point.y < height / 2;
}

IntVector SphereItem::planeToObjectCoord(Vector coord)
{
    IntVector objectCoord;
    objectCoord.x = coord.x * scale + centre.x;
    objectCoord.y = coord.y * scale + centre.y;
    return objectCoord;
}

Vector SphereItem::objectToPlaneCoord(IntVector coord)
{
    Vector planeCoord;
    planeCoord.x = (coord.x - centre.x) * 1.0 / scale;
    planeCoord.y = (coord.y - centre.y) * 1.0 / scale;
    return planeCoord;
}
