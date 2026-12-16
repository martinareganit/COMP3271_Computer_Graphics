#include "Renderer.hpp"

namespace a3 {
Vec3 SampleHemisphere(Vec3 normal, RNG &rng) {
    // ===== STUDENT_TASK_BEGIN: assignment3_sample_hemisphere =====
    // TODO: implement the handout task.
    // Draw two uniform samples in [0, 1)from rng for repeatable runs.
    // Cosine PDF p(omega) = cos(theta) / pi cancels cosine and pi in the Lambertian ratio.
    const double u1 = rng.Uniform();
    const double u2 = rng.Uniform();

    // Sample uniform disk area with r = sqrt(u1) and angle phi = 2 * pi * u2. 
    // Lift to z = sqrt(1 - u1) so directions near the normal are sampled often on the upper hemisphere.
    const double pi = 3.14159265358979323846;
    const double r = std::sqrt(u1);
    const double phi = 2.0 * pi * u2;
    const double x = r * std::cos(phi);
    const double y = r * std::sin(phi);
    const double z = std::sqrt(std::max(0.0, 1.0 - u1));

    // Normalize the shading normal and pick a helper axis not near parallel to it.
    // Cross products form a valid orthonormal basis (t, b, n) even if normal is close to a coordinate axis.
    const Vec3 n = Normalize(normal);
    Vec3 helper;
    if (std::abs(n.x) < 0.9) {
        helper = Vec3{1.0, 0.0, 0.0};
    } else {
        helper = Vec3{0.0, 1.0, 0.0};
    }
    const Vec3 b = Normalize(Cross(n, helper));
    const Vec3 t = Cross(b, n);

    // Convert local coordinates (x, y, z) into world coordinates and return the unit vector.
    normal = Normalize(t * x + b * y + n * z);
    return normal;
    // ===== STUDENT_TASK_END: assignment3_sample_hemisphere =====
}
} // namespace a3
