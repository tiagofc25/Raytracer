#pragma once

#include <memory>
#include <optional>

#include "geometry/shape.h"
#include "material/material.h"
#include "math/vector.h"

// A flat triangle with three corners. It has no inside, so it can be seen from both sides.
class Triangle : public Shape {
public:
    Triangle(const Vector& a, const Vector& b, const Vector& c, std::shared_ptr<Material> material);

    const Vector& a() const;
    const Vector& b() const;
    const Vector& c() const;
    const Material& material() const;

    std::optional<HitInfo> intersect(const Ray& ray) const override;

private:
    Vector _a;
    Vector _b;
    Vector _c;
    std::shared_ptr<Material> _material;
};
