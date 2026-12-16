#include "Renderer.hpp"
#include <numeric>

namespace a3 {
bool AABB::Hit(const Ray &ray, double t_min, double t_max) const {
    // ===== STUDENT_TASK_BEGIN: assignment3_aabb_hit =====
    // TODO: implement the handout task.
    // Reject reversed ray intervals or invalid bounding boxes early.
    if (t_min > t_max) {
        return false;
    }
    if (minimum.x > maximum.x || minimum.y > maximum.y || minimum.z > maximum.z) {
        return false;
    }
    // Intersect each axis slab with [t_min, t_max] to avoid division by zero.
    // As well as to keep touching intervals (t_max >= t_min) valid.
    for (int axis = 0; axis < 3; axis++) {
        const double origin_c = ray.origin[axis];
        const double dir_c = ray.direction[axis];
        const double box_min = minimum[axis];
        const double box_max = maximum[axis];

        if (dir_c == 0.0) {
            if (origin_c < box_min || origin_c > box_max) {
                return false;
            }
            continue;
        }
        const double inv_d = 1.0 / dir_c;
        double t0 = (box_min - origin_c) * inv_d;
        double t1 = (box_max - origin_c) * inv_d;
        if (t0 > t1) {
            const double temp = t0;
            t0 = t1;
            t1 = temp;
        }
        if (t0 > t_min) {
            t_min = t0;
        }
        if (t1 < t_max) {
            t_max = t1;
        }
        if (t_max < t_min) {
            return false;
        }
    }
    return true;
    // ===== STUDENT_TASK_END: assignment3_aabb_hit =====
}

// Provided BVH construction and traversal. Only AABB::Hit is a student task.
void BVH::Build() {
    nodes.clear();
    indices.resize(primitives.size());
    std::iota(indices.begin(), indices.end(), std::size_t{0});
    if (!indices.empty()) BuildRange(0, indices.size());
}

int BVH::BuildRange(std::size_t begin, std::size_t end) {
    int index = static_cast<int>(nodes.size());
    nodes.emplace_back();
    AABB bounds, centroids;
    for (std::size_t i = begin; i < end; ++i) {
        AABB b = primitives[indices[i]]->Bounds();
        bounds.Expand(b);
        Vec3 c = b.Centroid();
        centroids.Expand({c, c});
    }
    nodes[index].bounds = bounds;
    if (end - begin <= 4) {
        nodes[index].start = begin;
        nodes[index].count = end - begin;
    } else {
        Vec3 extent = centroids.maximum - centroids.minimum;
        int axis = 0;
        if (extent.y > extent[axis]) axis = 1;
        if (extent.z > extent[axis]) axis = 2;
        std::size_t middle = begin + (end - begin) / 2;
        // Median by index always makes progress, even if all centroids coincide.
        std::nth_element(
            indices.begin() + begin, indices.begin() + middle, indices.begin() + end,
            [&](std::size_t a, std::size_t b) {
                double ca = primitives[a]->Bounds().Centroid()[axis];
                double cb = primitives[b]->Bounds().Centroid()[axis];
                return ca < cb || (ca == cb && primitives[a]->id < primitives[b]->id);
            });
        int left = BuildRange(begin, middle);
        int right = BuildRange(middle, end);
        // Use indices, not vector references invalidated by recursive emplace_back.
        nodes[index].left = left;
        nodes[index].right = right;
    }
    return index;
}

bool BVH::Hit(const Ray &ray, double lo, double hi, HitRecord &hit, QueryStats *stats) const {
    return !nodes.empty() && HitNode(0, ray, lo, hi, hit, stats);
}

bool BVH::HitNode(
    int index, const Ray &ray, double lo, double hi, HitRecord &hit, QueryStats *stats) const {
    const BVHNode &node = nodes[index];
    if (stats) ++stats->aabb_tests;
    if (!node.bounds.Hit(ray, lo, hi)) return false;
    bool found = false;
    HitRecord best, candidate;
    if (node.count) {
        for (std::size_t i = node.start; i < node.start + node.count; ++i) {
            if (IntersectPrimitive(*primitives[indices[i]], ray, lo, hi, candidate, stats)
                && (!found || PreferHit(candidate, best))) {
                best = candidate;
                hi = best.t;
                found = true;
            }
        }
    } else {
        if (HitNode(node.left, ray, lo, hi, best, stats)) {
            hi = best.t;
            found = true;
        }
        if (HitNode(node.right, ray, lo, hi, candidate, stats)
            && (!found || PreferHit(candidate, best))) {
            best = candidate;
            found = true;
        }
    }
    if (found) hit = best;
    return found;
}
} // namespace a3
