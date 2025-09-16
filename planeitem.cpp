#include "planeitem.h"

#include <QPainter>

PlaneItem::PlaneItem()
{
    specularPow = 15;
    shadowSmooth = 3;
    V = {0, 0, 3};
    bgColor = {0, 0, 0};
    centre = {0, 0, 0};

    spheres = std::vector<Sphere>();
    sources = std::vector<Source>();

    spheres.reserve(10);
    sources.reserve(10);
}

QRectF PlaneItem::boundingRect() const
{
    return QRectF(-width / 2 - 1, -height / 2 - 1, width + 2, height + 2);
}

bool d = false;

void PlaneItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    painter->save();
    painter->setPen(QPen(QBrush(Qt::black), 0));
    painter->setBrush(QColor(Qt::black));
    painter->drawRect(-width / 2, -height / 2, width, height);

    painter->setBrush(Qt::transparent);

    for (Sphere sphere: spheres)
    {
        IntVector topLeft = planeToObjectCoord(sphere.centre - Vector(sphere.radius, sphere.radius, 0));

        for (int i = topLeft.x; i < topLeft.x + 2 * sphere.radius * scale; ++i)
        {
            for (int j = topLeft.y; j < topLeft.y + 2 * sphere.radius * scale; ++j)
            {
                Vector color = bgColor;

                Vector centre2d = sphere.centre;
                centre2d.z = 0;
                Vector p2d = objectToPlaneCoord({i, j, 0}) - centre2d;
                double distToCentre = *p2d;

                if (distToCentre < sphere.radius)
                {
                    double Pz = std::sqrt(sphere.radius * sphere.radius - distToCentre * distToCentre);
                    Vector p = p2d;
                    p.z = Pz;
                    color = sphere.Imaterial * Iambient;

                    for (Source source: sources)
                    {
                        Vector L = source.pos - sphere.centre;
                        Vector L1 = L - p;

                        // bool fullShadow = false;
                        double shadowCoeff = 1;
                        for (Sphere s2: spheres)
                        {
                            if (&s2 == &sphere) break;

                            Vector PC2 = s2.centre - (p + sphere.centre);
                            if (((!L1) ^ (!PC2)) <= 0) continue;

                            double shadowDist = dist(s2.centre, sphere.centre + p, L - p);
                            if (shadowDist > s2.radius) continue;
                            shadowCoeff *= std::atan(shadowSmooth * shadowDist) / (3.1415926 / 2);
                            // d = 1;
                            // shadowCoeff *= shadowDist / s2.radius;
                        }

                        double cosA = (!L1) ^ (!p);
                        if (cosA >= 0) color += sphere.Imaterial * source.Isource * cosA * shadowCoeff;

                        // if (i == 5 && j == 0)
                        // {
                        //     printf("dist: %lf\n", distToCentre);
                        //     source.pos.print();
                        //     p.print();
                        //     L1.print();
                        // }

                        // Vector ort = ortog(L1, p);
                        // Vector L2 = L1 - ort * 2, PV = (V - sphere.centre) - p;
                        // double cosB = ((!PV) ^ (!L2));
                        // double coeff = std::pow(cosB, specularPow);
                        // if (cosB >= 0) color += source.Isource * coeff;
                    }
                }

                color = limitVector(color, 0, 1);
                color *= 255;
                painter->setPen(QColor(color.x, color.y, color.z));
                // if (!shadow) painter->setPen(QColor(0, 0, 255));
                if (d)
                {
                    painter->setPen(QColor(0, 0, 255));
                    d = false;
                }
                painter->drawPoint(i, -j);

                // if (d) d = false;
            }
        }
    }

    painter->restore();
}

void PlaneItem::setPosition(IntVector lftUp, IntVector rgtDown)
{
    this->lftUp = lftUp;
    this->rgtDown = rgtDown;

    width = rgtDown.x - lftUp.x;
    height = lftUp.y - rgtDown.y;

    int centreX = (lftUp.x + rgtDown.x) / 2, centreY = (lftUp.y + rgtDown.y) / 2;
    setPos(centreX, -centreY);
}

void PlaneItem::setCentre(IntVector centre) { this->centre = centre; }
void PlaneItem::setScale(int scale) { this->scale = scale; }

void PlaneItem::setV(Vector V) {this->V = V;}

void PlaneItem::setBG(Vector bgColor) {this->bgColor = bgColor;}
void PlaneItem::setIambient(Vector Ia) {this->Iambient = Ia;}

Sphere::Sphere()
{
    Imaterial = centre = {0, 0, 0};
    radius = 1;
}

Sphere::Sphere(Vector Im, Vector pos, double r)
{
    this->Imaterial = Im;
    this->centre = pos;
    this->radius = r;
}

Source::Source()
{
    Isource = {0, 0, 0};
    pos = {0, 0, 0};
}

Source::Source(Vector Is, Vector p)
{
    this->Isource = Is;
    this->pos = p;
}

std::vector<Sphere>::iterator PlaneItem::addSphere(Vector pos, Vector color, double radius)
{
    spheres.push_back(Sphere(color, pos, radius));
    return spheres.end() - 1;
}

std::vector<Source>::iterator PlaneItem::addSource(Vector pos, Vector color)
{
    sources.push_back(Source(color, pos));
    return sources.end() - 1;
}

bool PlaneItem::inRect(IntVector point)
{
    return point.x > -width / 2 && point.x < width / 2 && point.y > -height / 2 && point.y < height / 2;
}

IntVector PlaneItem::planeToObjectCoord(Vector coord)
{
    IntVector objectCoord;

    objectCoord.x = coord.x * scale + centre.x;
    objectCoord.y = coord.y * scale + centre.y;
    objectCoord.z = 0;

    return objectCoord;
}

Vector PlaneItem::objectToPlaneCoord(IntVector coord)
{
    Vector planeCoord;
    planeCoord.x = (coord.x - centre.x) * 1.0 / scale;
    planeCoord.y = (coord.y - centre.y) * 1.0 / scale;
    return planeCoord;
}
