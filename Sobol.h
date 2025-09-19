#ifndef SOBOL_H
#define SOBOL_H

#include <vector>

namespace Sobol {
    // Generates a Sobol sequence.
    // dim: dimension of the sequence
    // n: number of points to generate
    // Returns a vector of vectors, where each inner vector is a point in the sequence.
    std::vector<std::vector<double>> generate_points(unsigned dim, unsigned n);
}

#endif // SOBOL_H
