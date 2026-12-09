#include "Solver.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <vector>

static bool nearlyEqual(double a, double b, double tolerance = 1e-9) {
    return std::abs(a - b) <= tolerance;
}

int main() {
    {
        // The zero in the first pivot position requires a row swap.
        MNAMatrix matrix(2, 2, 0.0);
        matrix[0][1] = 2.0;
        matrix[1][0] = 1.0;
        matrix[1][1] = 1.0;

        std::vector<double> solution;
        assert(MNAMatrix::solve(matrix, {4.0, 3.0}, solution));
        assert(solution.size() == 2);
        assert(nearlyEqual(solution[0], 1.0));
        assert(nearlyEqual(solution[1], 2.0));
    }

    {
        MNAMatrix matrix(2, 2, 0.0);
        matrix[0][0] = 1.0;
        matrix[0][1] = 2.0;
        matrix[1][0] = 2.0;
        matrix[1][1] = 4.0;

        std::vector<double> solution{99.0};
        assert(!MNAMatrix::solve(matrix, {3.0, 6.0}, solution));
        assert(solution.empty());
    }

    {
        MNAMatrix matrix(2, 2, 0.0);
        std::vector<double> solution{99.0};
        assert(!MNAMatrix::solve(matrix, {1.0}, solution));
        assert(solution.empty());
    }

    {
        MNAMatrix matrix(1, 1, 0.0);
        matrix[0][0] = std::numeric_limits<double>::quiet_NaN();
        std::vector<double> solution;
        assert(!MNAMatrix::solve(matrix, {1.0}, solution));
    }

    {
        MNAMatrix matrix(1, 1, 0.0);
        matrix[0].clear(); // Deliberately malformed public storage.
        std::vector<double> solution;
        assert(!MNAMatrix::solve(matrix, {1.0}, solution));
    }

    std::cout << "All solver tests passed.\n";
    return 0;
}
