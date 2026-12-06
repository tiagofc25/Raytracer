#include <memory>

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "geometry/ray.h"
#include "geometry/triangle.h"
#include "material/flat_shader.h"

namespace {

std::shared_ptr<Material> anyMaterial() {
    return std::make_shared<FlatShader>(Colour(1, 1, 1));
}

// A triangle in the plane z = 5, facing the origin.
// At height y, its left edge is at x = -1 + (y + 1) / 2, right edge x = 1 - (y + 1) / 2.
Triangle triangleAtZ5(std::shared_ptr<Material> material) {
    return Triangle(Vector(-1, -1, 5), Vector(1, -1, 5), Vector(0, 1, 5), material);
}

}  // namespace

TEST_CASE("A ray through the middle of a triangle hits it") {
    std::shared_ptr<Material> material = anyMaterial();
    Triangle triangle = triangleAtZ5(material);
    Ray ray(Vector(0, 0, 0), Vector(0, 0, 1));

    std::optional<HitInfo> hit = triangle.intersect(ray);

    REQUIRE(hit.has_value());
    REQUIRE(hit->t == Catch::Approx(5));
    REQUIRE(hit->point.x() == Catch::Approx(0));
    REQUIRE(hit->point.y() == Catch::Approx(0));
    REQUIRE(hit->point.z() == Catch::Approx(5));
    // (b - a) x (c - a) = (2, 0, 0) x (1, 2, 0) = (0, 0, 4), turned to face the ray.
    REQUIRE(hit->normal.x() == Catch::Approx(0));
    REQUIRE(hit->normal.y() == Catch::Approx(0));
    REQUIRE(hit->normal.z() == Catch::Approx(-1));
    REQUIRE(hit->material == material.get());
}

TEST_CASE("A ray near a corner, but inside, hits the triangle") {
    // Direction (0.1, -0.1, 1): at z = 5 the point is (0.5, -0.5, 5).
    // At y = -0.5 the triangle goes from x = -0.75 to x = 0.75, so 0.5 is inside.
    Triangle triangle = triangleAtZ5(anyMaterial());
    Ray ray(Vector(0, 0, 0), Vector(0.1, -0.1, 1));

    std::optional<HitInfo> hit = triangle.intersect(ray);

    REQUIRE(hit.has_value());
    REQUIRE(hit->t == Catch::Approx(5));
    REQUIRE(hit->point.x() == Catch::Approx(0.5));
    REQUIRE(hit->point.y() == Catch::Approx(-0.5));
}

TEST_CASE("A ray that crosses the triangle's plane outside its edges misses it") {
    // At z = 5 the point is (0.9, 0.5, 5); at y = 0.5 the triangle ends at x = 0.25.
    Triangle triangle = triangleAtZ5(anyMaterial());
    Ray ray(Vector(0, 0, 0), Vector(0.18, 0.1, 1));

    REQUIRE_FALSE(triangle.intersect(ray).has_value());
}

TEST_CASE("A ray parallel to a triangle misses it") {
    Triangle triangle = triangleAtZ5(anyMaterial());
    Ray ray(Vector(0, 0, 0), Vector(1, 0, 0));

    REQUIRE_FALSE(triangle.intersect(ray).has_value());
}

TEST_CASE("A triangle behind the ray is not hit") {
    Triangle triangle = triangleAtZ5(anyMaterial());
    Ray ray(Vector(0, 0, 0), Vector(0, 0, -1));

    REQUIRE_FALSE(triangle.intersect(ray).has_value());
}

TEST_CASE("Seen from behind, the normal still faces the ray") {
    Triangle triangle = triangleAtZ5(anyMaterial());
    Ray ray(Vector(0, 0, 10), Vector(0, 0, -1));

    std::optional<HitInfo> hit = triangle.intersect(ray);

    REQUIRE(hit.has_value());
    REQUIRE(hit->t == Catch::Approx(5));
    REQUIRE(hit->normal.z() == Catch::Approx(1));
}
