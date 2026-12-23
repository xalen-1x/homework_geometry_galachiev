#include "derived_polygons.hpp"

Rectangle::Rectangle(const Point& p1, const Point& p2, double ratio) {
    double r = std::max(ratio, 1.0 / ratio);
    Vector diag(p1, p2);
    double d_len = diag.Length();

    double short_side = d_len / std::hypot(1.0, r);
    double long_side = short_side * r;

    double angle = std::atan2(long_side, short_side);
    Vector to_left_vertex = diag.Normalize().Rotate(angle) * short_side;

    Point v2 = p1 + to_left_vertex;
    Point v4 = p2 - to_left_vertex;

    vertices = {p1, v2, p2, v4};
}

Point Rectangle::Center() const {
    return {(vertices[0].x + vertices[2].x) / 2.0, (vertices[0].y + vertices[2].y) / 2.0};
}

std::pair<Line, Line> Rectangle::Diagonals() const {
    return {Line(vertices[0], vertices[2]), Line(vertices[1], vertices[3])};
}

Square::Square(const Point& p1, const Point& p2) : Rectangle(p1, p2, 1.0) {}

Circle Square::CircumscribedCircle() const {
    return Circle(Center(), Distance(vertices[0], vertices[2]) / 2.0);
}

Circle Square::InscribedCircle() const {
    return Circle(Center(), Distance(vertices[0], vertices[1]) / 2.0);
}

Triangle::Triangle(const Point& p1, const Point& p2, const Point& p3)
    : Polygon({p1, p2, p3}) {}

Circle Triangle::CircumscribedCircle() const {
    const Point& a_pt = vertices[0];
    const Point& b_pt = vertices[1];
    const Point& c_pt = vertices[2];

    Point mid_ab{(a_pt.x + b_pt.x) / 2.0, (a_pt.y + b_pt.y) / 2.0};
    Point mid_bc{(b_pt.x + c_pt.x) / 2.0, (b_pt.y + c_pt.y) / 2.0};

    Line perp_ab(mid_ab, mid_ab + Vector(a_pt, b_pt).Normal());
    Line perp_bc(mid_bc, mid_bc + Vector(b_pt, c_pt).Normal());

    Point center = LineIntersection(perp_ab, perp_bc);
    return Circle(center, Distance(center, a_pt));
}

Circle Triangle::InscribedCircle() const {
    const Point& a_pt = vertices[0];
    const Point& b_pt = vertices[1];
    const Point& c_pt = vertices[2];

    double a = Distance(b_pt, c_pt);
    double b = Distance(a_pt, c_pt);
    double c = Distance(a_pt, b_pt);
    double p = a + b + c;

    Point center{
        (a * a_pt.x + b * b_pt.x + c * c_pt.x) / p,
        (a * a_pt.y + b * b_pt.y + c * c_pt.y) / p
    };
    double r = 2.0 * Area() / p;
    return Circle(center, r);
}

Point Triangle::Centroid() const {
    return {
        (vertices[0].x + vertices[1].x + vertices[2].x) / 3.0,
        (vertices[0].y + vertices[1].y + vertices[2].y) / 3.0
    };
}

Point Triangle::Orthocenter() const {
    Point o_pt = CircumscribedCircle().Center();
    const Point& a_pt = vertices[0];
    const Point& b_pt = vertices[1];
    const Point& c_pt = vertices[2];
    return {a_pt.x + b_pt.x + c_pt.x - 2.0 * o_pt.x, a_pt.y + b_pt.y + c_pt.y - 2.0 * o_pt.y};
}

Line Triangle::EulerLine() const {
    Point g_pt = Centroid();
    Point o_pt = CircumscribedCircle().Center();
    if (g_pt != o_pt) {
        return Line(g_pt, o_pt);
    }
    return Line(g_pt, g_pt + Vector(1.0, 0.0));
}

Circle Triangle::NinePointsCircle() const {
    Circle circum = CircumscribedCircle();
    Point o_pt = circum.Center();
    Point h_pt = Orthocenter();
    Point center{(o_pt.x + h_pt.x) / 2.0, (o_pt.y + h_pt.y) / 2.0};
    return Circle(center, circum.Radius() / 2.0);
}
