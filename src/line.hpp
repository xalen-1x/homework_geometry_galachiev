#pragma once

#include "point_vector.hpp"

class Line {
    double a = 0.0;
    double b = 0.0;
    double c = 0.0;

    void Normalize() {
        double norm = std::hypot(a, b);
        if (norm > EPS) {
            a /= norm;
            b /= norm;
            c /= norm;
        }
        if (a < -EPS || (IsEqual(a, 0.0) && b < -EPS)) {
            a = -a;
            b = -b;
            c = -c;
        }
    }

public:
    Line(const Point& p1, const Point& p2);

    Line(double k, double shift);

    Line(const Point& p, double k);

    bool operator==(const Line& other) const;

    bool operator!=(const Line& other) const;

    double SignedDistance(const Point& p) const;

    Point Project(const Point& p) const;

    Vector Direction() const;

    Vector Normal() const;
};

double Distance(const Point& p, const Line& l);

double Distance(const Line& l, const Point& p);

Point LineIntersection(const Line& l1, const Line& l2);
