#include <approximation.hpp>
#include <cmath>
#include <iostream>

namespace approximation {
    void printMatrix(const std::vector<std::vector<double>>& matrix) {
        std::cout << "Matrix:\n";
        for (const auto& row : matrix) {
            for (const auto& elem : row) {
                std::cout << elem << " ";
            }
            std::cout << "\n";
        }
    }

    bool invertMatrix(const std::vector<std::vector<double>>& input, std::vector<std::vector<double>>& output) {
        size_t N = input.size();
        output = std::vector<std::vector<double>>(N, std::vector<double>(N, 0.0));

        // Create an augmented matrix [input | I]
        std::vector<std::vector<double>> augmented(N, std::vector<double>(2 * N, 0.0));
        for (size_t i = 0; i < N; ++i) {
            for (size_t j = 0; j < N; ++j) {
                augmented[i][j] = input[i][j];
            }
            augmented[i][N + i] = 1.0; // Identity matrix
        }

        // Perform Gaussian elimination
        for (size_t i = 0; i < N; ++i) {
            // Find the pivot
            double pivot = augmented[i][i];
            if (std::abs(pivot) < 1e-12) {
                return false; // Singular matrix
            }

            // Normalize the pivot row
            for (size_t j = 0; j < 2 * N; ++j) {
                augmented[i][j] /= pivot;
            }

            // Eliminate other rows
            for (size_t k = 0; k < N; ++k) {
                if (k != i) {
                    double factor = augmented[k][i];
                    for (size_t j = 0; j < 2 * N; ++j) {
                        augmented[k][j] -= factor * augmented[i][j];
                    }
                }
            }
        }

        // Extract the inverse matrix from the augmented matrix
        for (size_t i = 0; i < N; ++i) {
            for (size_t j = 0; j < N; ++j) {
                output[i][j] = augmented[i][N + j];
            }
        }

        return true;
    }



    std::function<double(double)> splineFitOneDimensional(const std::vector<double>& t, const std::vector<double>& z, double lambda) {
        size_t N = t.size();
        std::vector<double> h(N - 1);
        for (size_t i = 0; i < N - 1; i++) {
            h[i] = t[i + 1] - t[i];
        }
        // std::cout << "h: ";
        // for (const auto& val : h) {
        //     std::cout << val << " ";
        // }
        // std::cout << std::endl;

        std::vector<std::vector<double>> Q(N, std::vector<double>(N - 2, 0.0));
        for (size_t i = 0; i < N; i++) {
            for (size_t j = 0; j < N - 2; j++) {
                if (i == j) {
                    Q[i][j] = 1.0/h[i];
                } else if (i == j + 1) {
                    Q[i][j] = -1.0/h[i-1] - 1.0/h[i];
                } else if (i == j + 2) {
                    Q[i][j] = 1.0/h[i-1];
                } else {
                    Q[i][j] = 0.0;
                }
            }
        }
        // std::cout << "Q: ";
        // printMatrix(Q);

        std::vector<std::vector<double>> R(N - 2, std::vector<double>(N - 2, 0.0));
        for (size_t i = 0; i < N - 2; i++) {
            R[i][i] = 2.0 * (h[i] + h[i + 1]);
            if (i < N - 3) {
                R[i][i + 1] = h[i + 1];
                R[i + 1][i] = h[i + 1];
            }
        }
        //std::cout << "R: ";
        //printMatrix(R);

        std::vector<std::vector<double>> R_inv;
        if (!invertMatrix(R, R_inv)) {
            std::cerr << "Matrix R is singular and cannot be inverted." << std::endl;
            return [](double) { return 0.0; };
        }
        // Print the inverse of R
        // std::cout << "R_inv: ";
        // printMatrix(R_inv);


        // K = Q * R_inv * Q^T
        std::vector<std::vector<double>> K(N, std::vector<double>(N, 0.0));
        for (size_t i = 0; i < N; i++) {
            for (size_t j = 0; j < N; j++) {
                for (size_t k = 0; k < N - 2; k++) {
                    for (size_t l = 0; l < N - 2; l++) {
                        K[i][j] += Q[i][k] * R_inv[k][l] * Q[j][l];
                    }
                }
            }
        }
        // std::cout << "K: ";
        // printMatrix(K);


        // H = I + lambda * K
        std::vector<std::vector<double>> H(N, std::vector<double>(N, 0.0));
        for (size_t i = 0; i < N; i++) {
            for (size_t j = 0; j < N; j++) {
                H[i][j] = (i == j ? 1.0 : 0.0) + lambda * K[i][j];
            }
        }
        // std::cout << "H: ";
        // printMatrix(H);

        // S = H^{-1}

        std::vector<std::vector<double>> S;
        if (!invertMatrix(H, S)) {
            std::cerr << "Matrix H is singular and cannot be inverted." << std::endl;
            return [](double) { return 0.0; };
        } 
        // std::cout << "S: ";
        // printMatrix(S);

        std::vector<double> g(N, 0.0);
        for (size_t i = 0; i < N; i++) {
            for (size_t j = 0; j < N; j++) {
                g[i] += S[i][j] * z[j];
            }
        }
        
        
        // gamma_inner = 1 / 6 * R_inv * Q^T * g
        std::vector<double> QT_g(N - 2, 0.0);
        for (size_t i = 0; i < N - 2; ++i) {
            for (size_t j = 0; j < N; ++j) {
                QT_g[i] +=  Q[j][i] * g[j] * 6.0; // Q^T[i][j] ist Q[j][i]
            }
        }

        std::vector<double> gamma_inner(N - 2, 0.0);
        for (size_t i = 0; i < N - 2; ++i) {
            for (size_t j = 0; j < N - 2; ++j) {
                gamma_inner[i] += R_inv[i][j] * QT_g[j];
            }
        }

        std::vector<double> gamma(N, 0.0);
        for (size_t i = 0; i < N; i++) {
            if (0 < i && i < N - 1) {
                gamma[i] = gamma_inner[i - 1];
            } else {
                gamma[i] = 0.0;
            }
        }

        std::vector<double> b(N, 0.0);
        b[0] = (g[1] - g[0]) / h[0] - h[0] * (2.0 * gamma[0] + gamma[1]) / 6.0;
        for (size_t i = 1; i < N - 1; i++) {
            b[i] = b[i - 1] + h[i - 1] * (gamma[i - 1] + gamma[i]) / 2.0;
        }

        return [g, b, gamma, t](double s) {
            if (s < t[0] || s > t.back()) {
                throw std::out_of_range("Input t is out of the range of the provided data points.");
            }
            size_t i = 0;
            while (i < t.size() - 1 && t[i + 1] < s) {
                i++;
            }
            double u = s - t[i];
            return g[i] + b[i] * u + gamma[i] * u * u / 2.0 + (gamma[i + 1] - gamma[i]) * u * u * u / (6.0 * (t[i + 1] - t[i]));
        };
    }

    std::function<double(double)> splineFitOneDimensional(const std::vector<double>& t, const std::vector<double>& z) {
        size_t N = t.size();
        std::vector<double> h(N - 1);
        for (size_t i = 0; i < N - 1; i++) {
            h[i] = t[i + 1] - t[i];
        }
        //std::cout << "h: ";
        // for (const auto& val : h) {
        //    std::cout << val << " ";
        //}
        // std::cout << std::endl;

        std::vector<std::vector<double>> Q(N, std::vector<double>(N - 2, 0.0));
        for (size_t i = 0; i < N; i++) {
            for (size_t j = 0; j < N - 2; j++) {
                if (i == j) {
                    Q[i][j] = 1.0/h[i];
                } else if (i == j + 1) {
                    Q[i][j] = -1.0/h[i-1] - 1.0/h[i];
                } else if (i == j + 2) {
                    Q[i][j] = 1.0/h[i-1];
                } else {
                    Q[i][j] = 0.0;
                }
            }
        }
        // std::cout << "Q: ";
        // printMatrix(Q);

        std::vector<std::vector<double>> R(N - 2, std::vector<double>(N - 2, 0.0));
        for (size_t i = 0; i < N - 2; i++) {
            R[i][i] = 2.0 * (h[i] + h[i + 1]);
            if (i < N - 3) {
                R[i][i + 1] = h[i + 1];
                R[i + 1][i] = h[i + 1];
            }
        }
        // std::cout << "R: ";
        // printMatrix(R);

        std::vector<std::vector<double>> R_inv;
        if (!invertMatrix(R, R_inv)) {
            std::cerr << "Matrix R is singular and cannot be inverted." << std::endl;
            return [](double) { return 0.0; };
        }
        // std::cout << "R_inv: ";
        // printMatrix(R_inv);


        // K = Q * R_inv * Q^T
        std::vector<std::vector<double>> K(N, std::vector<double>(N, 0.0));
        for (size_t i = 0; i < N; i++) {
            for (size_t j = 0; j < N; j++) {
                for (size_t k = 0; k < N - 2; k++) {
                    for (size_t l = 0; l < N - 2; l++) {
                        K[i][j] += Q[i][k] * R_inv[k][l] * Q[j][l];
                    }
                }
            }
        }
        // std::cout << "K: ";
        // printMatrix(K);

        std::function<double(double)> gcvFunction = [N, h, &K, &R_inv, &Q, &t, &z](double lambda) {
            // H = I + lambda * K
            std::vector<std::vector<double>> H(N, std::vector<double>(N, 0.0));
            for (size_t i = 0; i < N; i++) {
                for (size_t j = 0; j < N; j++) {
                    H[i][j] = (i == j ? 1.0 : 0.0) + lambda * K[i][j];
                }
            }
            // std::cout << "H: ";
            // printMatrix(H);

            // S = H^{-1}

            std::vector<std::vector<double>> S;
            if (!invertMatrix(H, S)) {
                std::cerr << "Matrix H is singular and cannot be inverted." << std::endl;
                return 0.0;
            } 
            // std::cout << "S: ";
            // printMatrix(S);

            std::vector<double> g(N, 0.0);
            for (size_t i = 0; i < N; i++) {
                for (size_t j = 0; j < N; j++) {
                    g[i] += S[i][j] * z[j];
                }
            }
            
            
            // gamma_inner = 1 / 6 * R_inv * Q^T * g
            std::vector<double> QT_g(N - 2, 0.0);
            for (size_t i = 0; i < N - 2; ++i) {
                for (size_t j = 0; j < N; ++j) {
                    QT_g[i] +=  Q[j][i] * g[j] * 6.0; // Q^T[i][j] ist Q[j][i]
                }
            }

            std::vector<double> gamma_inner(N - 2, 0.0);
            for (size_t i = 0; i < N - 2; ++i) {
                for (size_t j = 0; j < N - 2; ++j) {
                    gamma_inner[i] += R_inv[i][j] * QT_g[j];
                }
            }

            std::vector<double> gamma(N, 0.0);
            for (size_t i = 0; i < N; i++) {
                if (0 < i && i < N - 1) {
                    gamma[i] = gamma_inner[i - 1];
                } else {
                    gamma[i] = 0.0;
                }
            }

            std::vector<double> b(N, 0.0);
            b[0] = (g[1] - g[0]) / h[0] - h[0] * (2.0 * gamma[0] + gamma[1]) / 6.0;
            for (size_t i = 1; i < N - 1; i++) {
                b[i] = b[i - 1] + h[i - 1] * (gamma[i - 1] + gamma[i]) / 2.0;
            }
            // Calculate the GCV score for the current lambda
            double trace_S = 0.0;
            for (size_t i = 0; i < N; i++) {
                trace_S += S[i][i];
            }
            double residual_sum = 0.0;
            for (size_t i = 0; i < N; i++) {
                residual_sum += std::pow(z[i] - g[i], 2);
            }
            double gcv = residual_sum / (N * (1.0 - trace_S / N) * (1.0 - trace_S / N));
            return gcv;
        };

        // Test different values of lambda to find the rough order of magnitude that minimizes the GCV score
        double best_lambda = 1.0;
        double best_gcv = std::numeric_limits<double>::max();

        // 1. Coarse logarithmic grid search
        for (double lambda = 1e-6; lambda <= 1e6; lambda *= 10) {
            double gcv = gcvFunction(lambda);
            // std::cout << "Lambda: " << lambda << ", GCV: " << gcv << std::endl;
            if (gcv < best_gcv) {
                best_gcv = gcv;
                best_lambda = lambda;
            }
        }
        std::cout << "Best grid lambda for rough order of magnitude: " << best_lambda << ", Best GCV: " << best_gcv << std::endl;

        // 2. Golden-section search for fine-tuning
        double a = best_lambda / 10.0;
        double b = best_lambda * 10.0;
        double gr = (std::sqrt(5.0) + 1.0) / 2.0; // ~1.618

        double c = b - (b - a) / gr;
        double d = a + (b - a) / gr;

        // Evaluate the initial points once
        double f_c = gcvFunction(c);
        double f_d = gcvFunction(d);

        int iteration = 0;
        // We check the overall window size (b - a) for convergence
        while (std::abs(b - a) > 1e-6 && iteration < 100) {
            iteration++;
            
            if (f_c < f_d) {
                b = d;         
                d = c;       
                f_d = f_c;      
                
                c = b - (b - a) / gr; 
                f_c = gcvFunction(c); 
            } else {
                a = c;           
                c = d;           
                f_c = f_d;      
                
                d = a + (b - a) / gr; 
                f_d = gcvFunction(d); 
            }
        }
        double optimal_lambda = (a + b) / 2;
        return splineFitOneDimensional(t, z, optimal_lambda);

    }

    std::function<std::pair<double, double>(double)> splineFitTwoDimensional(const std::vector<double>& t, const std::vector<double>& x, const std::vector<double>& y, double lambda) {
        std::function<double(double)> splineX = splineFitOneDimensional(t, x, lambda);
        std::function<double(double)> splineY = splineFitOneDimensional(t, y, lambda);
        return [splineX, splineY](double s) {
            return std::pair<double, double>(splineX(s), splineY(s));
        };
    }

    std::function<std::pair<double, double>(double)> splineFitTwoDimensional(const std::vector<double>& t, const std::vector<double>& x, const std::vector<double>& y) {
        // Eigentlich muss hier auch eine GCV-Optimierung für lambda durchgeführt werden, ähnlich wie in splineFitOneDimensional, weil lambda bei beiden gleich sein müsste!!!!
        // !!!!!!!!!!!!!!!!!!!!!!!!
        std::cout << "Warning: splineFitTwoDimensional is using default lambda optimization for both dimensions. Consider implementing GCV optimization for both x and y." << std::endl;

        std::function<double(double)> splineX = splineFitOneDimensional(t, x);
        std::function<double(double)> splineY = splineFitOneDimensional(t, y);
        return [splineX, splineY](double s) {
            return std::pair<double, double>(splineX(s), splineY(s));
        };
    }
}