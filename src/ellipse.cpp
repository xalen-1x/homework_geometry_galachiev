#include "ellipse.hpp"

Ellipse::Ellipse(const Point& f1, const Point& f2, double sum_dist)
    : f1(f1), f2(f2), a(sum_dist / 2.0) {}

double Ellipse::LinearEccentricity() const {
    return Distance(f1, f2) / 2.0;
}

double Ellipse::MinorSemiAxis() const {
    double c = LinearEccentricity();
    double diff = a * a - c * c;
    return diff > 0.0 ? std::sqrt(diff) : 0.0;
}

std::pair<Point, Point> Ellipse::Focuses() const {
    return {f1, f2};
}

std::pair<Line, Line> Ellipse::Directrices() const {
    Point center = Center();
    double e = Eccentricity();
    double d = a / e;
    Vector dir = Vector(f1, f2).Normalize();
    Vector norm = dir.Normal();
    Point p1 = center + dir * d;
    Point p2 = center - dir * d;
    return {Line(p1, p1 + norm), Line(p2, p2 + norm)};
}

double Ellipse::Eccentricity() const {
    if (IsEqual(a, 0.0)) {
        return 0.0;
    }
    return LinearEccentricity() / a;
}

Point Ellipse::Center() const {
    return {(f1.x + f2.x) / 2.0, (f1.y + f2.y) / 2.0};
}

double Ellipse::Perimeter() const {
    double e = Eccentricity();
    if (IsEqual(e, 0.0)) {
        return 2.0 * PI * a;
    }
    return 4.0 * a * std::comp_ellint_2(e);
}

double Ellipse::Area() const {
    return PI * a * MinorSemiAxis();
}

bool Ellipse::operator==(const Shape& another) const {
    return another.EqualsToEllipse(*this);
}

bool Ellipse::IsCongruentTo(const Shape& another) const {
    return another.CongruentToEllipse(*this);
}

bool Ellipse::IsSimilarTo(const Shape& another) const {
    return another.SimilarToEllipse(*this);
}

bool Ellipse::ContainsPoint(const Point& point) const {
    return !IsLess(2.0 * a, Distance(point, f1) + Distance(point, f2));
}

void Ellipse::Rotate(const Point& center, double angle) {
    double rad = angle * PI / 180.0;
    f1 = center + Vector(center, f1).Rotate(rad);
    f2 = center + Vector(center, f2).Rotate(rad);
}

void Ellipse::Reflect(const Point& center) {
    f1 = center - Vector(center, f1);
    f2 = center - Vector(center, f2);
}

void Ellipse::Reflect(const Line& axis) {
    Point p1 = axis.Project(f1);
    f1 = p1 + Vector(f1, p1);
    Point p2 = axis.Project(f2);
    f2 = p2 + Vector(f2, p2);
}

void Ellipse::Scale(const Point& center, double coefficient) {
    f1 = center + Vector(center, f1) * coefficient;
    f2 = center + Vector(center, f2) * coefficient;
    a *= std::abs(coefficient);
}

bool Ellipse::EqualsToEllipse(const Ellipse& other) const {
    if (!IsEqual(a, other.a)) {
        return false;
    }
    return (f1 == other.f1 && f2 == other.f2) || (f1 == other.f2 && f2 == other.f1);
}

bool Ellipse::CongruentToEllipse(const Ellipse& other) const {
    return IsEqual(a, other.a) && IsEqual(MinorSemiAxis(), other.MinorSemiAxis());
}

bool Ellipse::SimilarToEllipse(const Ellipse& other) const {
    return IsEqual(Eccentricity(), other.Eccentricity());
}

Circle::Circle(const Point& center, double radius)
    : Ellipse(center, center, 2.0 * radius) {}

double Circle::Radius() const {
    return a;
}
