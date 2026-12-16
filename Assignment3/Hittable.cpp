#include "Renderer.hpp"

namespace a3 {
bool Sphere::Hit(const Ray &ray, double t_min, double t_max, HitRecord &hit) const {
    // ===== STUDENT_TASK_BEGIN: assignment3_sphere_hit =====
    // TODO: implement the handout task.
    const Vec3 oc = ray.origin - center;
    const double a = Dot(ray.direction, ray.direction);
    if (a <= 0.0) {
        return false;
    }
    const double h = Dot(ray.direction, oc);
    const double c0 = Dot(oc, oc) - radius * radius;
    const double disc = h * h - a * c0;
    if (disc < 0.0) {
        return false;
    }
    const double sqrt_disc = std::sqrt(disc);
    double t = (-h - sqrt_disc) / a;
    if (t < t_min || t > t_max) {
        t = (-h + sqrt_disc) / a;
        if (t < t_min || t > t_max) {
            return false;
        }
    }
    const Vec3 pos = ray.At(t);
    const Vec3 outward_normal = (pos - center) / radius;
    SetHit(ray, t, outward_normal, hit);
    return true;
    // ===== STUDENT_TASK_END: assignment3_sphere_hit =====
}

bool Triangle::Hit(const Ray &ray, double t_min, double t_max, HitRecord &hit) const {
    // ===== STUDENT_TASK_BEGIN: assignment3_triangle_hit =====
    // TODO: implement the handout task.
    const Vec3 e1 = b - a;
    const Vec3 e2 = c - a;

    const Vec3 geo_cross = Cross(e1, e2);
    const double cross_len_sq = Dot(geo_cross, geo_cross);
    if (cross_len_sq <= 1e-30) {
        return false;
    }
    const Vec3 outward_normal = geo_cross / std::sqrt(cross_len_sq);

    const Vec3 pvec = Cross(ray.direction, e2);
    const double det = Dot(e1, pvec);

    if (std::abs(det) <= 1e-12) {
        return false;
    }
    const double inv_det = 1.0 / det;
    const Vec3 tvec = ray.origin - a;
    const double u = Dot(tvec, pvec) * inv_det;
    if (u < 0.0 || u > 1.0) {
        return false;
    }
    const Vec3 qvec = Cross(tvec, e1);
    const double v = Dot(ray.direction, qvec) * inv_det;
    if (v < 0.0 || (u + v) > 1.0) {
        return false;
    }
    const double t = Dot(e2, qvec) * inv_det;
    if (t < t_min || t > t_max) {
        return false;
    }
    SetHit(ray, t, outward_normal, hit);
    return true;
    // ===== STUDENT_TASK_END: assignment3_triangle_hit =====
}
} // namespace a3
