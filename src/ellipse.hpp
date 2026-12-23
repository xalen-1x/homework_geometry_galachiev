#pragma once

#include <utility>
#include "shape.hpp"

class Ellipse : public Shape {
protected:
    Point f1;
    Point f2;
    double a = 0.0;

    double LinearEccentricity() const;

    double MinorSemiAxis() const;

public:
    Ellipse(const Point& f1, const Point& f2, double sum_dist);

    std::pair<Point, Point> Focuses() const;

    std::pair<Line, Line> Directrices() const;

    double Eccentricity() const;

    Point Center() const;

    double Perimeter() const override;

    double Area() const override;

    bool operator==(const Shape& another) const override;

    bool IsCongruentTo(const Shape& another) const override;

    bool IsSimilarTo(const Shape& another) const override;

    bool ContainsPoint(const Point& point) const override;

    void Rotate(const Point& center, double angle) override;

    void Reflect(const Point& center) override;

    void Reflect(const Line& axis) override;

    void Scale(const Point& center, double coefficient) override;

    bool EqualsToEllipse(const Ellipse& other) const override;

    bool CongruentToEllipse(const Ellipse& other) const override;

    bool SimilarToEllipse(const Ellipse& other) const override;
};

class Circle : public Ellipse {
public:
    Circle(const Point& center, double radius);

    double Radius() const;
};
