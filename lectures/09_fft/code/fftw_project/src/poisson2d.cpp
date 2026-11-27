// build:  g++ -O2 -std=c++17 poisson2d.cpp -lfftw3 -lm -o poisson2d
#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdio>
#include <fftw3.h>

int main() {
  // parameters:  solve  Laplace(u) = f  on [0,Lx) x [0,Ly), periodic
  const int Nx = 128, Ny = 96;
  const double Lx = 2.0 * M_PI, Ly = 3.0;
  const int Nc = Ny / 2 + 1; // # of complex entries per row (r2c)

  double *un = fftw_alloc_real(Nx * Ny);          // real space,    row major
  fftw_complex *uf = fftw_alloc_complex(Nx * Nc); // Fourier space, row major

  fftw_plan p = fftw_plan_dft_r2c_2d(Nx, Ny, un, uf, FFTW_ESTIMATE);
  fftw_plan p_inv = fftw_plan_dft_c2r_2d(Nx, Ny, uf, un, FFTW_ESTIMATE);
  // note: the c2r plan DESTROYS uf when executed -- that is fine here.

  // right hand side.  Manufactured solution:
  //        u(x,y) = sin(kx x) * cos(ky y)   =>   f = -(kx^2+ky^2) u
  //    (f has zero mean => the periodic problem is solvable)
  const double dx = Lx / Nx, dy = Ly / Ny;
  const int m = 3, n = 2; // mode numbers
  const double kx = 2.0 * M_PI * m / Lx;
  const double ky = 2.0 * M_PI * n / Ly;

  auto idx = [Ny](int i, int j) { return j + i * Ny; }; // real-space index

  for (int i = 0; i < Nx; ++i) {
    const double x = i * dx;
    for (int j = 0; j < Ny; ++j) {
      const double y = j * dy;
      un[idx(i, j)] =
          -(kx * kx + ky * ky) * std::sin(kx * x) * std::cos(ky * y);
    }
  }

  fftw_execute(p); // un -> uf

  // apply operator
  auto *uc = reinterpret_cast<std::complex<double> *>(uf);
  const double norm = 1.0 / (double(Nx) * double(Ny)); // FFTW is unnormalised

  for (int i = 0; i < Nx; ++i) {
    // first dimension: full spectrum, negative frequencies in the upper half
    const double i_freq = (i <= Nx / 2) ? double(i) : double(i - Nx);
    const double kxi = 2.0 * M_PI * i_freq / Lx;

    for (int j = 0; j < Nc; ++j) {
      // second dimension: r2c -> only non-negative frequencies are stored
      const double kyj = 2.0 * M_PI * double(j) / Ly;
      const double k2 = kxi * kxi + kyj * kyj;

      std::complex<double> &v = uc[j + i * Nc];
      if (k2 == 0.0)
        v = 0.0; // mean value: free constant, pick 0
      else
        v *= -norm / k2; // u_hat = -f_hat / k^2
    }
  }

  fftw_execute(p_inv); // uf -> un  (uf is garbage afterwards)

  double linf = 0.0, l2 = 0.0;
  for (int i = 0; i < Nx; ++i) {
    const double x = i * dx;
    for (int j = 0; j < Ny; ++j) {
      const double y = j * dy;
      const double exact = std::sin(kx * x) * std::cos(ky * y);
      const double err = un[idx(i, j)] - exact;

      linf = std::max(linf, std::fabs(err));
      l2 += err * err;
    }
  }
  l2 = std::sqrt(l2 / (double(Nx) * double(Ny)));

  std::printf("grid %d x %d\n", Nx, Ny);
  std::printf("L_inf error = %.3e\n", linf);
  std::printf("L_2   error = %.3e\n", l2);
  // expect ~1e-15: a spectral method is exact for a trigonometric solution

  // clean up  (plans first, then the buffers they point to)
  fftw_destroy_plan(p);
  fftw_destroy_plan(p_inv);
  fftw_free(un);
  fftw_free(uf);
  fftw_cleanup(); // frees FFTW's internal wisdom/caches

  return 0;
}