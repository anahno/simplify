#include "Sobol.h"
#include <stdexcept>
#include <cmath>

// A simple implementation of a Sobol sequence generator.
// Based on the work of Stephen Joe and Frances Y. Kuo.
// Direction numbers are from https://web.maths.unsw.edu.au/~fkuo/sobol/
namespace Sobol {

namespace {
// Pre-computed direction numbers (up to a certain dimension)
const unsigned MAX_DIM = 10;
unsigned v[MAX_DIM][32];

void initialize_direction_numbers() {
    // A minimal set of direction numbers for demonstration.
    // In a real application, you might load these from a file.
    unsigned temp_v[MAX_DIM][32] = {
        // dim 1
        {0, 0x80000000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        // dim 2
        {0, 0x80000000, 0x40000000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        // dim 3
        {0, 0x80000000, 0xc0000000, 0x60000000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        // ... add more as needed
    };
    for(unsigned i = 0; i < MAX_DIM; ++i) {
        for(unsigned j = 0; j < 32; ++j) {
            v[i][j] = temp_v[i][j];
        }
    }
}

} // anonymous namespace

std::vector<std::vector<double>> generate_points(unsigned dim, unsigned n)
{
    if (dim == 0 || dim > MAX_DIM) {
        throw std::runtime_error("Sobol: Dimension is out of range.");
    }

    initialize_direction_numbers();

    std::vector<std::vector<double>> points(n, std::vector<double>(dim));
    std::vector<unsigned> x(dim, 0);
    double scale = std::pow(2.0, -32);

    for (unsigned i = 0; i < n; ++i) {
        unsigned c = 1;
        unsigned value = i;
        while ((value & 1) == 0) {
            value >>= 1;
            c++;
        }
        for (unsigned j = 0; j < dim; ++j) {
            x[j] ^= v[j][c-1];
            points[i][j] = x[j] * scale;
        }
    }

    return points;
}

} // namespace Sobol
