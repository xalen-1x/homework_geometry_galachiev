#include "point_vector.hpp"

bool IsEqual(double a, double b) {
    return std::abs(a - b) < EPS;
}

bool IsLess(double a, double b) {
    return a < b - EPS;
}

Point::Point(double x, double y) : x(x), y(y) {}

bool Point::operator==(const Point& other) const {
    return IsEqual(x, other.x) && IsEqual(y, other.y);
}

bool Point::operator!=(const Point& other) const {
    return !(*this == other);
}

double Distance(const Point& a, const Point& b) {
    return Vector(a, b).Length();
}

Vector::Vector(double x, double y) : x(x), y(y) {}

Vector::Vector(const Point& from, const Point& to) : x(to.x - from.x), y(to.y - from.y) {}

Vector Vector::operator+(const Vector& other) const {
    return {x + other.x, y + other.y};
}

Vector Vector::operator-(const Vector& other) const {
    return {x - other.x, y - other.y};
}

Vector Vector::operator*(double scalar) const {
    return {x * scalar, y * scalar};
}

Vector Vector::operator/(double scalar) const {
    return {x / scalar, y / scalar};
}

double Vector::Length() const {
    return std::hypot(x, y);
}

double Vector::Dot(const Vector& other) const {
    return x * other.x + y * other.y;
}

double Vector::Cross(const Vector& other) const {
    return x * other.y - y * other.x;
}

Vector Vector::Rotate(double angle_rad) const {
    double c = std::cos(angle_rad);
    double s = std::sin(angle_rad);
    return {x * c - y * s, x * s + y * c};
}

Vector Vector::Normalize() const {
    double len = Length();
    if (len > 1e-12) {
        return *this / len;
    }
    return {0.0, 0.0};
}

Vector Vector::Normal() const {
    return {-y, x};
}

Point operator+(const Point& p, const Vector& v) {
    return {p.x + v.x, p.y + v.y};
}

Point operator-(const Point& p, const Vector& v) {
    return {p.x - v.x, p.y - v.y};
}
