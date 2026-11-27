#include <fftw3.h>
#include <iostream>

int main() {
  const int N = 8;
  fftw_complex *in = fftw_alloc_complex(N);
  fftw_complex *out = fftw_alloc_complex(N);

  for (int i = 0; i < N; ++i) {
    in[i][0] = (double)i; // real part
    in[i][1] = 0.0;       // imaginary part
  }

  fftw_plan plan = fftw_plan_dft_1d(N, in, out, FFTW_FORWARD, FFTW_ESTIMATE);
  fftw_execute(plan);

  for (int i = 0; i < N; ++i) {
    printf("out[%d] = %f + %fi\n", i, out[i][0], out[i][1]);
  }

  fftw_destroy_plan(plan);
  fftw_free(in);
  fftw_free(out);
  fftw_cleanup();
  return 0;
}