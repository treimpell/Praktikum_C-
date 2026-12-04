#include <approximation.hpp>
#include <cmath>
#include <iostream>
#include <figure.hpp>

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
        for (size_t i = 0; i < N; i++) {
            // Find the pivot
            double pivot = augmented[i][i];
            if (std::abs(pivot) < 1e-12) {
                return false; // Singular matrix
            }

            // Normalize the pivot row
            for (size_t j = 0; j < 2 * N; j++) {
                augmented[i][j] /= pivot;
            }

            // Eliminate other rows
            for (size_t k = 0; k < N; k++) {
                if (k != i) {
                    double factor = augmented[k][i];
                    for (size_t j = 0; j < 2 * N; j++) {
                        augmented[k][j] -= factor * augmented[i][j];
                    }
                }
            }
        }

        // Extract the inverse matrix from the augmented matrix
        for (size_t i = 0; i < N; i++) {
            for (size_t j = 0; j < N; j++) {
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

    std::vector<double> calculateT2D(const std::vector<double>& x, const std::vector<double>& y) {
        size_t N = x.size();
        std::vector<double> t(N, 0.0);
        for (size_t i = 1; i < N; i++) {
            t[i] = t[i - 1] + std::sqrt(std::pow(x[i] - x[i - 1], 2) + std::pow(y[i] - y[i - 1], 2));
        }
        return t;
    }

    std::function<std::pair<double, double>(double)> splineFitTwoDimensional(const std::vector<double>& t, const std::vector<double>& x, const std::vector<double>& y, double lambda) {
        std::function<double(double)> splineX = splineFitOneDimensional(t, x, lambda);
        std::function<double(double)> splineY = splineFitOneDimensional(t, y, lambda);
        return [splineX, splineY](double s) {
            return std::pair<double, double>(splineX(s), splineY(s));
        };
    }

    std::function<std::pair<double, double>(double)> splineFitTwoDimensional(const std::vector<double>& t, const std::vector<double>& x, const std::vector<double>& y) {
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
            return std::function<std::pair<double, double>(double)>([](double) { return std::pair<double, double>(0.0, 0.0); });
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

        std::function<double(double)> gcvFunction = [N, h, &K, &R_inv, &Q, &t, &x, &y](double lambda) {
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

            std::vector<double> gX(N, 0.0);
            for (size_t i = 0; i < N; i++) {
                for (size_t j = 0; j < N; j++) {
                    gX[i] += S[i][j] * x[j];
                }
            }

            std::vector<double> gY(N, 0.0);
            for (size_t i = 0; i < N; i++) {
                for (size_t j = 0; j < N; j++) {
                    gY[i] += S[i][j] * y[j];
                }
            }
            
            
            // gamma_inner = 1 / 6 * R_inv * Q^T * g
            std::vector<double> QT_gX(N - 2, 0.0);
            for (size_t i = 0; i < N - 2; i++) {
                for (size_t j = 0; j < N; j++) {
                    QT_gX[i] +=  Q[j][i] * gX[j] * 6.0; // Q^T[i][j] ist Q[j][i]
                }
            }

            std::vector<double> QT_gY(N - 2, 0.0);
            for (size_t i = 0; i < N - 2; i++) {
                for (size_t j = 0; j < N; j++) {
                    QT_gY[i] +=  Q[j][i] * gY[j] * 6.0; // Q^T[i][j] ist Q[j][i]
                }
            }

            std::vector<double> gammaX_inner(N - 2, 0.0);
            for (size_t i = 0; i < N - 2; i++) {
                for (size_t j = 0; j < N - 2; j++) {
                    gammaX_inner[i] += R_inv[i][j] * QT_gX[j];
                }
            }

            std::vector<double> gammaY_inner(N - 2, 0.0);
            for (size_t i = 0; i < N - 2; i++) {
                for (size_t j = 0; j < N - 2; j++) {
                    gammaY_inner[i] += R_inv[i][j] * QT_gY[j];
                }
            }

            std::vector<double> gammaX(N, 0.0);
            for (size_t i = 0; i < N; i++) {
                if (0 < i && i < N - 1) {
                    gammaX[i] = gammaX_inner[i - 1];
                } else {
                    gammaX[i] = 0.0;
                }
            }

            std::vector<double> gammaY(N, 0.0);
            for (size_t i = 0; i < N; i++) {
                if (0 < i && i < N - 1) {
                    gammaY[i] = gammaY_inner[i - 1];
                } else {
                    gammaY[i] = 0.0;
                }
            }

            std::vector<double> bX(N, 0.0);
            bX[0] = (gX[1] - gX[0]) / h[0] - h[0] * (2.0 * gammaX[0] + gammaX[1]) / 6.0;
            for (size_t i = 1; i < N - 1; i++) {
                bX[i] = bX[i - 1] + h[i - 1] * (gammaX[i - 1] + gammaX[i]) / 2.0;
            }

            std::vector<double> bY(N, 0.0);
            bY[0] = (gY[1] - gY[0]) / h[0] - h[0] * (2.0 * gammaY[0] + gammaY[1]) / 6.0;
            for (size_t i = 1; i < N - 1; i++) {
                bY[i] = bY[i - 1] + h[i - 1] * (gammaY[i - 1] + gammaY[i]) / 2.0;
            }

            // Calculate the GCV score for the current lambda
            double trace_S = 0.0;
            for (size_t i = 0; i < N; i++) {
                trace_S += S[i][i];
            }
            double residual_sum = 0.0;
            for (size_t i = 0; i < N; i++) {
                residual_sum += std::pow((x[i] - gX[i]), 2) + std::pow((y[i] - gY[i]), 2);
            }
            double gcv = residual_sum / (N * (1.0 - trace_S / N) * (1.0 - trace_S / N));
            return gcv;
        };

        // Test different values of lambda to find the rough order of magnitude that minimizes the GCV score
        double best_lambda = 1.0;
        double best_gcv = std::numeric_limits<double>::max();
        for (double lambda = 1e-6; lambda <= 1e6; lambda *= 10.0) {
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
        double d = a + (b - a) / gr;
        double c = b - (b - a) / gr;

        double f_c = gcvFunction(c);
        double f_d = gcvFunction(d);

        int iteration = 0;
        while (std::abs(b - a) > 1e-6 * best_lambda && iteration < 100) {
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

        std::function<double(double)> splineX = splineFitOneDimensional(t, x, optimal_lambda);
        std::function<double(double)> splineY = splineFitOneDimensional(t, y, optimal_lambda);
        return [splineX, splineY](double s) {
            return std::pair<double, double>(splineX(s), splineY(s));
        };
    }

    std::function<std::pair<double, double>(double)> splineFitTwoDimensional(const std::vector<double>& x, const std::vector<double>& y, double lambda) {
        std::vector<double> t = calculateT2D(x, y);
        return splineFitTwoDimensional(t, x, y, lambda);
    }

    std::function<std::pair<double, double>(double)> splineFitTwoDimensional(const std::vector<double>& x, const std::vector<double>& y) {
        std::vector<double> t = calculateT2D(x, y);
        return splineFitTwoDimensional(t, x, y);
    }

    void plotSplineFit2D(const std::vector<double>& x, const std::vector<double>& y, double lambda, const std::string& filename) {
        // Plot the points
        figure::Figure fig;
        std::vector<std::pair<double, double>> points(x.size());
        for (size_t i = 0; i < x.size(); i++) {
            points[i] = std::make_pair(x[i], y[i]);
        }
        figure::ScatterPlot pointPlot(points);
        fig.addScatterPlot(pointPlot);

        // Fit the spline
        std::vector<double> t = calculateT2D(x, y);
        double tMin = t.front();
        double tMax = t.back();
        auto spline = splineFitTwoDimensional(x, y, lambda);
        figure::CurvePlot2D splinePlot(spline, tMin, tMax, 1000);
        fig.addCurvePlot(splinePlot);
        fig.show(filename);

    }

    void plotSplineFit2D(const std::vector<double>& x, const std::vector<double>& y, const std::string& filename) {
        // Plot the points
        figure::Figure fig;
        std::vector<std::pair<double, double>> points(x.size());
        for (size_t i = 0; i < x.size(); i++) {
            points[i] = std::make_pair(x[i], y[i]);
        }
        figure::ScatterPlot pointPlot(points);
        fig.addScatterPlot(pointPlot);

        // Fit the spline
        std::vector<double> t = calculateT2D(x, y);
        double tMin = t.front();
        double tMax = t.back();
        auto spline = splineFitTwoDimensional(x, y);
        figure::CurvePlot2D splinePlot(spline, tMin, tMax, 1000);
        fig.addCurvePlot(splinePlot);
        fig.show(filename);

    }

    std::vector<std::pair<double, double>> getPointOrderGreedy2D(const std::vector<double>& x, const std::vector<double>& y) {
        size_t N = x.size();
        std::vector<bool> visited(N, false);
        std::vector<std::pair<double, double>> orderedPoints;
        std::vector<double> stepDistances(N, 0.0);
        orderedPoints.reserve(N);

        // Search for the leftmost point to start
        size_t leftmostIndex = 0;
        for (size_t i = 1; i < N; i++) {
            if (x[i] < x[leftmostIndex]) {
                leftmostIndex = i;
            }
        }

        // Start from the first point
        size_t currentIndex = leftmostIndex;
        orderedPoints.emplace_back(x[currentIndex], y[currentIndex]);
        visited[currentIndex] = true;
        // Get first new index from just the greedy distance method
        double minDistance = std::numeric_limits<double>::max();
        size_t nextIndex = currentIndex;
        for (size_t i = 0; i < N; i++) {
            if (!visited[i]) {
                double distance = std::pow(x[i] - x[currentIndex], 2) + std::pow(y[i] - y[currentIndex], 2);
                if (distance < minDistance) {
                    minDistance = distance;
                    nextIndex = i;
                }
            }
        }
        currentIndex = nextIndex;
        orderedPoints.emplace_back(x[currentIndex], y[currentIndex]);
        stepDistances.push_back(std::sqrt(minDistance));
        visited[currentIndex] = true;

        double dirX = x[currentIndex] - x[leftmostIndex];
        double dirY = y[currentIndex] - y[leftmostIndex];
        double normDirX = 0.0;
        double normDirY = 0.0;

        for (size_t count = 2; count < N; count++) {
            double minScore = std::numeric_limits<double>::max();
            size_t nextIndex = currentIndex;
            for (size_t i = 0; i < N; i++) {
                if (!visited[i]) {
                    double distance = std::pow(x[i] - x[currentIndex], 2) + std::pow(y[i] - y[currentIndex], 2);
                    double targetLen = std::sqrt(distance);

                    double dirLen = std::sqrt(dirX * dirX + dirY * dirY);
                    if (dirLen > 0) {
                        normDirX = dirX / dirLen;
                        normDirY = dirY / dirLen;
                    }

                    double dotProduct = 1.0;
                    double dx = x[i] - x[currentIndex];
                    double dy = y[i] - y[currentIndex];

                    if (targetLen > 0) {
                        dotProduct = (normDirX * dx + normDirY * dy) / targetLen;
                    }

                    double dirScore = 1.0 + 2.0 * (1.0 - dotProduct); 

                    double score = distance * dirScore; // Combine distance and direction score
                    if (score < minScore) {
                        minScore = score;
                        nextIndex = i;
                    }
                }
            }
            currentIndex = nextIndex;
            orderedPoints.emplace_back(x[currentIndex], y[currentIndex]);
            stepDistances.push_back(std::sqrt(std::pow(x[currentIndex] - orderedPoints[orderedPoints.size() - 2].first, 2) + std::pow(y[currentIndex] - orderedPoints[orderedPoints.size() - 2].second, 2)));
            visited[currentIndex] = true;
            dirX = orderedPoints.back().first - orderedPoints[orderedPoints.size() - 2].first;
            dirY = orderedPoints.back().second - orderedPoints[orderedPoints.size() - 2].second;
        }

        // Now remove dublicates

        size_t i = 0;
        while (i < orderedPoints.size() - 1) {
            if (orderedPoints[i] == orderedPoints[i + 1]) {
                orderedPoints.erase(orderedPoints.begin() + i + 1);
            } else {
                i++;
            }
        }

        for (size_t i = 0; i < orderedPoints.size() - 1; i++) {
            stepDistances[i] = std::sqrt(std::pow(orderedPoints[i + 1].first - orderedPoints[i].first, 2) + std::pow(orderedPoints[i + 1].second - orderedPoints[i].second, 2));
            // std::cout << "Step distance " << i << ": " << stepDistances[i] << std::endl;
        }
        // Now search for outliers based on the step distances and remove them
        double meanDistance = 0.0;
        for (size_t i = 0; i < stepDistances.size(); i++) {
            meanDistance += stepDistances[i];
        }
        meanDistance /= stepDistances.size();

        double stdDevDistance = 0.0;
        for (size_t i = 0; i < stepDistances.size(); i++) {
            stdDevDistance += std::pow(stepDistances[i] - meanDistance, 2);
        }
        stdDevDistance = std::sqrt(stdDevDistance / stepDistances.size());

        // Remove points that are more than 2 standard deviations away from the mean distance
        i = 0;
        while (i < orderedPoints.size()) {
            if (stepDistances[i] > meanDistance + 2 * stdDevDistance) {
                std::cout << "Removing outlier point: (" << orderedPoints[i].first << ", " << orderedPoints[i].second << ") with step distance: " << stepDistances[i] << std::endl;
                orderedPoints.erase(orderedPoints.begin() + i + 1);
                stepDistances.erase(stepDistances.begin() + i + 1);
            } else {
                i++;
            }
        }

        return orderedPoints;
    }
}