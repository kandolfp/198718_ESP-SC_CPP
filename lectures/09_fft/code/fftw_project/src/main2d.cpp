#include <cmath>
#include <complex>
#include <fftw3.h>
#include <iostream>
#include <vector>

int main() {
  // Problem parameters
  const int Nx = 8;      // Number of points in x
  const int Ny = 8;      // Number of points in y
  const double Lx = 1.0; // Domain size in x
  const double Ly = 1.0; // Domain size in y
  const int N = Nx * Ny; // Total number of points

  // Allocate input and output arrays
  std::vector<double> un(Nx * Ny); // Real input
  fftw_complex *uf = (fftw_complex *)fftw_malloc(
      sizeof(fftw_complex) * Nx * (Ny / 2 + 1)); // Complex output

  // Initialize input with some data (e.g., a 2D Gaussian)
  for (int i = 0; i < Nx; i++) {
    for (int j = 0; j < Ny; j++) {
      double x = (i - Nx / 2) * Lx / Nx;
      double y = (j - Ny / 2) * Ly / Ny;
      un[i * Ny + j] = exp(-(x * x + y * y) / 0.1);
    }
  }

  // Create plans
  fftw_plan p = fftw_plan_dft_r2c_2d(Nx, Ny, un.data(), uf,
                                     FFTW_ESTIMATE | FFTW_PRESERVE_INPUT);
  fftw_plan p_inv = fftw_plan_dft_c2r_2d(Nx, Ny, uf, un.data(), FFTW_ESTIMATE);

  // Execute forward FFT
  fftw_execute(p);

  // Apply spectral filter (your code with DC component handling)
  for (int i = 0; i < Nx; i++) {
    for (int j = 0; j < Ny / 2 + 1; j++) {
      double j_freq = j; // Frequency in y
      double i_freq =
          (i < Nx / 2 + 1)
              ? i
              : -(Nx - i); // Frequency in x (with negative frequencies)

      // Convert to physical frequencies
      i_freq *= 2 * M_PI / Lx;
      j_freq *= 2 * M_PI / Ly;

      // Get reference to complex value
      fftw_complex &v = uf[j + i * (Ny / 2 + 1)];
      std::complex<double> value(v[0], v[1]);

      // Handle DC component (i_freq = j_freq = 0)
      if (i_freq == 0 && j_freq == 0) {
        // Set DC component to zero or some other value
        value = 0.0;
      } else {
        // Apply filter for non-DC components
        value *= 1.0 / (pow(i_freq, 2) + pow(j_freq, 2)) / double(N);
      }

      // Store back
      v[0] = value.real();
      v[1] = value.imag();
    }
  }

  // Execute inverse FFT
  fftw_execute(p_inv);

  // Normalize (since FFTW doesn't normalize)
  for (int i = 0; i < N; i++) {
    un[i] /= N;
  }

  // Print some results
  std::cout << "Input (first 4x4 points):\n";
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      std::cout << un[i * Ny + j] << " ";
    }
    std::cout << "\n";
  }

  // Print FFT results for verification
  std::cout << "\nFFT Results (first 4x4 points in frequency domain):\n";
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (j < Ny / 2 + 1) {
        fftw_complex &v = uf[j + i * (Ny / 2 + 1)];
        std::cout << "(" << v[0] << "," << v[1] << ") ";
      }
    }
    std::cout << "\n";
  }

  // Clean up
  fftw_destroy_plan(p);
  fftw_destroy_plan(p_inv);
  fftw_free(uf);

  return 0;
}