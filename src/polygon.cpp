#include "polygon.hpp"

Polygon::Polygon(const std::vector<Point>& vertices) : vertices(vertices) {}

Polygon::Polygon(std::initializer_list<Point> vertices) : vertices(vertices) {}

size_t Polygon::VerticesCount() const {
    return vertices.size();
}

const std::vector<Point>& Polygon::GetVertices() const {
    return vertices;
}

bool Polygon::IsConvex() const {
    size_t n = vertices.size();
    if (n < 3) {
        return false;
    }
    int sign = 0;
    for (size_t i = 0; i < n; ++i) {
        Vector v1(vertices[i], vertices[(i+1) % n]);
        Vector v2(vertices[(i+1) % n], vertices[(i+2) % n]);
        double cross = v1.Cross(v2);
        if (!IsEqual(cross, 0.0)) {
            int cur_sign = (cross > 0) ? 1 : -1;
            if (sign == 0) {
                sign = cur_sign;
            } else if (sign != cur_sign) {
                return false;
            }
        }
    }
    return true;
}

double Polygon::Perimeter() const {
    double perim = 0.0;
    size_t n = vertices.size();
    for (size_t i = 0; i < n; ++i) {
        perim += Distance(vertices[i], vertices[(i+1) % n]);
    }
    return perim;
}

double Polygon::Area() const {
    double area = 0.0;
    size_t n = vertices.size();
    for (size_t i = 0; i < n; ++i) {
        const Point& p1 = vertices[i];
        const Point& p2 = vertices[(i+1) % n];
        area += (p1.x * p2.y - p2.x * p1.y);
    }
    return std::abs(area) / 2.0;
}

bool Polygon::operator==(const Shape& another) const {
    return another.EqualsToPolygon(*this);
}

bool Polygon::IsCongruentTo(const Shape& another) const {
    return another.CongruentToPolygon(*this);
}

bool Polygon::IsSimilarTo(const Shape& another) const {
    return another.SimilarToPolygon(*this);
}

bool Polygon::EqualsToPolygon(const Polygon& other) const {
    size_t n = vertices.size();
    if (n != other.vertices.size()) {
        return false;
    }
    if (n == 0) {
        return true;
    }

    for (size_t shift = 0; shift < n; ++shift) {
        bool match_fwd = true;
        bool match_rev = true;
        for (size_t i = 0; i < n; ++i) {
            if (vertices[i] != other.vertices[(shift+i) % n]) {
                match_fwd = false;
            }
            if (vertices[i] != other.vertices[(shift+n-i) % n]) {
                match_rev = false;
            }
        }
        if (match_fwd || match_rev) {
            return true;
        }
    }
    return false;
}

bool Polygon::CheckSimilarity(const Polygon& other, bool check_congruence) const {
    size_t n = vertices.size();
    if (n != other.vertices.size()) {
        return false;
    }
    if (n < 3) {
        return true;
    }

    double p1 = Perimeter();
    double p2 = other.Perimeter();
    if (IsEqual(p1, 0.0) || IsEqual(p2, 0.0)) {
        return false;
    }

    if (check_congruence && !IsEqual(p1, p2)) {
        return false;
    }

    double k = check_congruence ? 1.0 : (p1 / p2);

    for (int dir : {1, -1}) {
        for (int sign_flip : {1, -1}) {
            for (size_t shift = 0; shift < n; ++shift) {
                bool flag = true;
                for (size_t i = 0; i < n; ++i) {
                    size_t j = (dir == 1) ? (shift + i) % n : (shift + n - i) % n;
                    size_t j_prev = (dir == 1) ? (j + n - 1) % n : (j + 1) % n;
                    size_t j_next = (dir == 1) ? (j + 1) % n : (j + n - 1) % n;

                    Vector a1(vertices[i], vertices[(i + n - 1) % n]);
                    Vector a2(vertices[i], vertices[(i + 1) % n]);
                    Vector b1(other.vertices[j], other.vertices[j_prev]);
                    Vector b2(other.vertices[j], other.vertices[j_next]);

                    if (!IsEqual(a1.Length(), b1.Length() * k) ||
                        !IsEqual(a2.Length(), b2.Length() * k)) {
                        flag = false;
                        break;
                    }

                    Vector na1 = a1.Normalize();
                    Vector na2 = a2.Normalize();
                    Vector nb1 = b1.Normalize();
                    Vector nb2 = b2.Normalize();

                    if (!IsEqual(na1.Dot(na2), nb1.Dot(nb2)) ||
                        !IsEqual(na1.Cross(na2), nb1.Cross(nb2) * sign_flip)) {
                        flag = false;
                        break;
                    }
                }
                if (flag) {
                    return true;
                }
            }
        }
    }
    return false;
}


bool Polygon::CongruentToPolygon(const Polygon& other) const {
    return CheckSimilarity(other, true);
}

bool Polygon::SimilarToPolygon(const Polygon& other) const {
    return CheckSimilarity(other, false);
}

bool Polygon::ContainsPoint(const Point& point) const {
    size_t n = vertices.size();
    bool inside = false;
    for (size_t i = 0, j = n - 1; i < n; j = i++) {
        const Point& p1 = vertices[j];
        const Point& p2 = vertices[i];

        Vector v1(p1, point);
        Vector v2(point, p2);
        if (IsEqual(v1.Cross(v2), 0.0) && !IsLess(v1.Dot(v2), 0.0)) {
            return true;
        }

        if (((p2.y > point.y) != (p1.y > point.y)) &&
            (point.x < (p1.x - p2.x) * (point.y - p2.y) / (p1.y - p2.y) + p2.x)) {
            inside = !inside;
        }
    }
    return inside;
}

void Polygon::Rotate(const Point& center, double angle) {
    double rad = angle * PI / 180.0;
    for (size_t i = 0; i < vertices.size(); ++i) {
        vertices[i] = center + Vector(center, vertices[i]).Rotate(rad);
    }
}

void Polygon::Reflect(const Point& center) {
    for (size_t i = 0; i < vertices.size(); ++i) {
        vertices[i] = center - Vector(center, vertices[i]);
    }
}

void Polygon::Reflect(const Line& axis) {
    for (size_t i = 0; i < vertices.size(); ++i) {
        Point proj = axis.Project(vertices[i]);
        vertices[i] = proj + Vector(vertices[i], proj);
    }
}

void Polygon::Scale(const Point& center, double coefficient) {
    for (size_t i = 0; i < vertices.size(); ++i) {
        vertices[i] = center + Vector(center, vertices[i]) * coefficient;
    }
}
