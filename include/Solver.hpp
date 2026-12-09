#ifndef SOLVER_HPP
#define SOLVER_HPP

#include <vector>
#include <cmath>
#include <algorithm>
#include <iostream>
#include <stdexcept>

using namespace std;

class MNAMatrix {
public:
    int rows;
    int cols;
    vector<vector<double>> data;

    MNAMatrix(int r = 0, int c = 0, double val = 0.0)
        : rows(r), cols(c), data(r, vector<double>(c, val)) {}

    void resize(int r, int c, double val = 0.0) {
        rows = r;
        cols = c;
        data.assign(r, vector<double>(c, val));
    }

    vector<double>& operator[](int r) { return data[r]; }
    const vector<double>& operator[](int r) const { return data[r]; }

    static bool solve(const MNAMatrix& A, const vector<double>& rhs, vector<double>& x) {
        // Never leave a previous solution in the output when this solve fails.
        x.clear();

        const int n = A.rows;
        if (n <= 0 || A.cols != n ||
            static_cast<int>(rhs.size()) != n ||
            static_cast<int>(A.data.size()) != n) {
            return false;
        }

        // Validate the public matrix storage before indexing it.
        for (int i = 0; i < n; ++i) {
            if (static_cast<int>(A.data[i].size()) != n || !isfinite(rhs[i])) {
                return false;
            }
            for (int j = 0; j < n; ++j) {
                if (!isfinite(A[i][j])) return false;
            }
        }

        vector<vector<double>> aug(n, vector<double>(n + 1, 0.0));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                aug[i][j] = A[i][j];
            }
            aug[i][n] = rhs[i];
        }

        // Forward elimination with partial pivoting.
        for (int i = 0; i < n; ++i) {
            int pivot = i;
            double maxVal = abs(aug[i][i]);
            for (int k = i + 1; k < n; ++k) {
                if (abs(aug[k][i]) > maxVal) {
                    maxVal = abs(aug[k][i]);
                    pivot = k;
                }
            }

            if (!isfinite(maxVal) || maxVal < 1e-12) return false;

            if (pivot != i) swap(aug[i], aug[pivot]);

            for (int k = i + 1; k < n; ++k) {
                const double factor = aug[k][i] / aug[i][i];
                for (int j = i; j <= n; ++j) {
                    aug[k][j] -= factor * aug[i][j];
                }
            }
        }

        vector<double> solution(n, 0.0);
        for (int i = n - 1; i >= 0; --i) {
            double sum = aug[i][n];
            for (int j = i + 1; j < n; ++j) {
                sum -= aug[i][j] * solution[j];
            }
            if (!isfinite(aug[i][i]) || abs(aug[i][i]) < 1e-12) return false;
            solution[i] = sum / aug[i][i];
            if (!isfinite(solution[i])) return false;
        }

        x.swap(solution);
        return true;
    }
};

#endif // SOLVER_HPP
