#pragma once

#include <cmath>

const double EPS = 1e-5;
const double PI = 3.14159265358979323846;

bool IsEqual(double a, double b);

bool IsLess(double a, double b);

struct Point {
    double x = 0.0;
    double y = 0.0;

    Point() = default;

    Point(double x, double y);

    bool operator==(const Point& other) const;

    bool operator!=(const Point& other) const;
};

double Distance(const Point& a, const Point& b);

class Vector {
public:
    double x = 0.0;
    double y = 0.0;

    Vector() = default;

    Vector(double x, double y);

    Vector(const Point& from, const Point& to);

    Vector operator+(const Vector& other) const;

    Vector operator-(const Vector& other) const;

    Vector operator*(double scalar) const;

    Vector operator/(double scalar) const;

    double Length() const;

    double Dot(const Vector& other) const;

    double Cross(const Vector& other) const;

    Vector Rotate(double angle_rad) const;

    Vector Normalize() const;

    Vector Normal() const;
};

Point operator+(const Point& p, const Vector& v);

Point operator-(const Point& p, const Vector& v);
