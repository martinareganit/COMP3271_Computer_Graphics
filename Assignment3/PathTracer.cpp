#include "Renderer.hpp"

namespace a3 {
bool ScatterMirror(const Ray &ray, const HitRecord &hit, Vec3 &direction, Color &weight) {
    // ===== STUDENT_TASK_BEGIN: assignment3_mirror_bonus =====
    // TODO: implement the handout task.
    // Compute ideal mirror reflection r = i - 2 * (i, n) * n.
    // Unit incident direction i and hit normal n is used with no cosine or PDF factor.
    const Vec3 i = Normalize(ray.direction);
    const Vec3 n = Normalize(hit.normal);
    direction = Normalize(i - 2.0 * Dot(i, n) * n);
    weight = hit.material->reflectance;
    return true;
    // ===== STUDENT_TASK_END: assignment3_mirror_bonus =====
}

Color TracePath(const World &world, Ray ray, int max_depth, RNG &rng) {
    // ===== STUDENT_TASK_BEGIN: assignment3_trace_path =====
    // TODO: implement the handout task.
    // Rule for termination is to stop on a miss, front side emission, or after max_depth scattering.
    // Initial camera ray is depth 0.
    Color radiance{0.0, 0.0, 0.0};
    Color throughput{1.0, 1.0, 1.0};
    int bounces = 0;
    
    while (true) {
        HitRecord hit;
        if (!world.Hit(ray, ray_epsilon, infinity, hit)) {
            break;
        }
        if (hit.material == nullptr) {
            break;
        }
        if (hit.material->kind == MaterialKind::Emissive) {
            if (hit.front_face) {
                radiance = radiance + throughput * hit.material->emission;
            }
            break;
        }
        if (bounces >= max_depth) {
            break;
        }
        const Vec3 n = Normalize(hit.normal);
        const Vec3 origin = hit.position + ray_epsilon * n;

        if (hit.material->kind == MaterialKind::Mirror) {
            Vec3 next_dir;
            Color mirror_weight;
            if (!ScatterMirror(ray, hit, next_dir, mirror_weight)) {
                break;
            }
            throughput = throughput * mirror_weight;
            ray = Ray{origin, next_dir};
            ++bounces;
            continue;
        }
        // Cosine weight sampling cancels the cos(theta) / pi factor in the Lambertian ratio.
        // Throughput is then multiplied by rho.
        const Vec3 next_dir = SampleHemisphere(n, rng);
        throughput = throughput * hit.material->reflectance;
        ray = Ray{origin, next_dir};
        ++bounces;
    }
    return radiance;
    // ===== STUDENT_TASK_END: assignment3_trace_path =====
}
} // namespace a3
