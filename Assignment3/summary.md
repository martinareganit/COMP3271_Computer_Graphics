# Assignment 3 Summary Explanation
## Julianna Martina Mercado Reganit 3036266741

### Cosine Sampling Weight
For a diffuse surface with reflectance rho, the BRDF is rho / pi and the cosine weight hemisphere sampling uses the probability density function cos(theta) / pi. In the sample Monte Carlo, the cos(theta) and pi terms cancel out that leaves just rho. With this, each diffuse bounce multiplies the path throughput by rho without needing extra cosine or PDF factors.

### BVH Building Process
BVH::Build initializes an array of primitive indices and recursively constructs the tree using BVH::BuildRange. For each slice of primitives, it computes both the bounding box and of primitive centroids. If there are 4 or fewer primitives, it creates a leaf node. Otherwise, it chooses the axis with the largest centroid spread that splits at the midpoint with std::nth_element and builds the left and right child nodes.

### Noise Level Comparison
At a low sample count like 8 spp, the rendered image is visibly noisy and contains dark or grainy pixels because too few paths reach the area light or capture indirect bounces. At a higher sample count such as 128 spp, the average of more camera rays per pixel reduces the Monte Carlo variance. In turn, this produces smooth indirect illumination and red or green color bleeding on white walls while keeping overall image brightness unchanged.

### Checker Results 
Running `xmake run assignment3 --check` passed all required check groups (0 failed) as well as the optional perfect mirror check. Specifically, it verified primitive intersections, cosine sampling statistics, AABB slab edge cases, BVH structure, brute force versus BVH ray equivalence, diffuse transport, and render output equivalence.

### Benchmark Results
The benchmark tested 4108 primitives across 10000 fixed primary rays (median of 3 runs) and confirmed identical ray checksums (`31298.562564`) between brute force and BVH modes. Using the BVH reduced primitive intersection tests by `623.699992x` and achieved a `17.765059x` query time speedup.

| Mode | Primitive tests | AABB tests | Median query time (ms) | Build time (ms) |
| :--- | :--- | :--- | :--- | :--- |
| Brute force | 41080000 | 0 | 60.989667 | N/A |
| BVH | 65865 | 340038 | 3.433125 | 1.664375 |

### Bonus: Perfect Mirror Reflection
For cornell_mirror, ScatterMirror computes the ideal reflected direction from the incoming ray and hit normal without any cosine or PDF factor, and TracePath multiplies throughput by the mirror reflectance (0.95, 0.95, 0.95) while counting each reflection toward the depth limit. The bonus render `outputs/mirror.ppm` (256 x 256, 128 spp, depth 8, seed 3271, rendered in 6.289727 s) displays sharp mirror reflections of the Cornell box walls, ceiling light, and interior box on the sphere.