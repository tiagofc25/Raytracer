#include "geometry/triangle.h"

#include <cmath>
#include <utility>

namespace {

// Below this, the ray is treated as parallel to the triangle.
const double PARALLEL_EPSILON = 1e-12;

}  // namespace

Triangle::Triangle(const Vector& a, const Vector& b, const Vector& c, std::shared_ptr<Material> material)
    : _a(a), _b(b), _c(c), _material(std::move(material)) {}

const Vector& Triangle::a() const { return _a; }
const Vector& Triangle::b() const { return _b; }
const Vector& Triangle::c() const { return _c; }
const Material& Triangle::material() const { return *_material; }

// Möller-Trumbore. A point of the triangle is a + u (b - a) + v (c - a),
// with u >= 0, v >= 0 and u + v <= 1. We solve O + tD = a + u e1 + v e2 for t, u and v.
std::optional<HitInfo> Triangle::intersect(const Ray& ray) const {
    Vector e1 = _b - _a;
    Vector e2 = _c - _a;

    Vector p = ray.direction().cross(e2);
    double determinant = e1.dot(p);
    if (std::abs(determinant) < PARALLEL_EPSILON) {
        return std::nullopt;  // the ray is parallel to the triangle
    }
    double inverse = 1.0 / determinant;

    Vector s = ray.origin() - _a;
    double u = s.dot(p) * inverse;
    if (u < 0.0 || u > 1.0) {
        return std::nullopt;
    }

    Vector q = s.cross(e1);
    double v = ray.direction().dot(q) * inverse;
    if (v < 0.0 || u + v > 1.0) {
        return std::nullopt;
    }

    double t = e2.dot(q) * inverse;
    if (t <= 0.0) {
        return std::nullopt;  // the triangle is behind the ray
    }

    // The normal is perpendicular to two edges; turn it to face the ray.
    Vector normal = e1.cross(e2).normalised();
    if (normal.dot(ray.direction()) > 0.0) {
        normal = normal * -1.0;
    }

    return HitInfo{ray.at(t), normal, _material.get(), t};
}
