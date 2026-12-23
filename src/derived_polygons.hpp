#pragma once

#include <utility>
#include "polygon.hpp"
#include "ellipse.hpp"

class Rectangle : public Polygon {
public:
    Rectangle(const Point& p1, const Point& p2, double ratio);

    Point Center() const;

    std::pair<Line, Line> Diagonals() const;
};

class Square : public Rectangle {
public:
    Square(const Point& p1, const Point& p2);

    Circle CircumscribedCircle() const;

    Circle InscribedCircle() const;
};

class Triangle : public Polygon {
public:
    Triangle(const Point& p1, const Point& p2, const Point& p3);

    Circle CircumscribedCircle() const;

    Circle InscribedCircle() const;

    Point Centroid() const;

    Point Orthocenter() const;

    Line EulerLine() const;

    Circle NinePointsCircle() const;
};
