#include "shape.hpp"

bool Shape::operator!=(const Shape& another) const {
    return !(*this == another);
}

bool Shape::EqualsToPolygon(const Polygon&) const {
    return false;
}

bool Shape::EqualsToEllipse(const Ellipse&) const {
    return false;
}

bool Shape::CongruentToPolygon(const Polygon&) const {
    return false;
}

bool Shape::CongruentToEllipse(const Ellipse&) const {
    return false;
}

bool Shape::SimilarToPolygon(const Polygon&) const {
    return false;
}

bool Shape::SimilarToEllipse(const Ellipse&) const {
    return false;
}
