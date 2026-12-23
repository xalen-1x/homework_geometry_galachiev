#pragma once

#include <vector>
#include <algorithm>
#include <initializer_list>
#include "shape.hpp"

class Polygon : public Shape {
protected:
    std::vector<Point> vertices;

    bool CheckSimilarity(const Polygon& other, bool check_congruence) const;

public:
    Polygon() = default;

    Polygon(const std::vector<Point>& vertices);

    Polygon(std::initializer_list<Point> vertices);

    size_t VerticesCount() const;

    const std::vector<Point>& GetVertices() const;

    bool IsConvex() const;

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

    bool EqualsToPolygon(const Polygon& other) const override;

    bool CongruentToPolygon(const Polygon& other) const override;

    bool SimilarToPolygon(const Polygon& other) const override;
};
