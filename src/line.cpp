#include "line.hpp"

Line::Line(const Point& p1, const Point& p2) {
    a = p1.y - p2.y;
    b = p2.x - p1.x;
    c = p1.x * p2.y - p2.x * p1.y;
    Normalize();
}

Line::Line(double k, double shift) {
    a = k;
    b = -1.0;
    c = shift;
    Normalize();
}

Line::Line(const Point& p, double k) {
    a = k;
    b = -1.0;
    c = p.y - k * p.x;
    Normalize();
}

bool Line::operator==(const Line& other) const {
    return IsEqual(a, other.a) && IsEqual(b, other.b) && IsEqual(c, other.c);
}

bool Line::operator!=(const Line& other) const {
    return !(*this == other);
}

double Line::SignedDistance(const Point& p) const {
    return a * p.x + b * p.y + c;
}

Point Line::Project(const Point& p) const {
    double dist = SignedDistance(p);
    return {p.x - a * dist, p.y - b * dist};
}

Vector Line::Direction() const {
    return {-b, a};
}

Vector Line::Normal() const {
    return {a, b};
}

double Distance(const Point& p, const Line& l) {
    return std::abs(l.SignedDistance(p));
}

double Distance(const Line& l, const Point& p) {
    return Distance(p, l);
}

Point LineIntersection(const Line& l1, const Line& l2) {
    Vector n1 = l1.Normal();
    Vector n2 = l2.Normal();
    double det = n1.x * n2.y - n1.y * n2.x;
    double c1 = -l1.SignedDistance({0.0, 0.0});
    double c2 = -l2.SignedDistance({0.0, 0.0});
    return {(c1 * n2.y - c2 * n1.y) / det, (n1.x * c2 - n2.x * c1) / det};
}
