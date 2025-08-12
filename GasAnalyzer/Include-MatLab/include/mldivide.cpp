//
// File: mldivide.cpp
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

// Include Files
#include "mldivide.h"
#include "cal_baseline_chongda_rtwutil.h"
#include "rt_nonfinite.h"
#include "xnrm2.h"
#include "coder_array.h"
#include <cmath>

// Function Definitions
//
// Arguments    : const ::coder::array<double, 1U> &A
//                const ::coder::array<double, 1U> &B
// Return Type  : double
//
namespace coder {
double mldivide(const ::coder::array<double, 1U> &A,
                const ::coder::array<double, 1U> &B)
{
  array<double, 1U> b_A;
  array<double, 1U> b_B;
  double Y;
  if ((A.size(0) == 0) || (B.size(0) == 0)) {
    Y = 0.0;
  } else if (A.size(0) == 1) {
    Y = B[0] / A[0];
  } else {
    double atmp;
    double tau_data;
    double wj;
    int i;
    int knt;
    int rankA;
    b_A.set_size(A.size(0));
    knt = A.size(0);
    for (i = 0; i < knt; i++) {
      b_A[i] = A[i];
    }
    atmp = b_A[0];
    tau_data = 0.0;
    i = A.size(0);
    wj = internal::blas::b_xnrm2(A.size(0) - 1, b_A);
    if (wj != 0.0) {
      double beta1;
      beta1 = rt_hypotd_snf(b_A[0], wj);
      if (b_A[0] >= 0.0) {
        beta1 = -beta1;
      }
      if (std::abs(beta1) < 1.0020841800044864E-292) {
        knt = 0;
        do {
          knt++;
          for (int k{2}; k <= i; k++) {
            b_A[k - 1] = 9.9792015476736E+291 * b_A[k - 1];
          }
          beta1 *= 9.9792015476736E+291;
          atmp *= 9.9792015476736E+291;
        } while ((std::abs(beta1) < 1.0020841800044864E-292) && (knt < 20));
        i = A.size(0);
        beta1 =
            rt_hypotd_snf(atmp, internal::blas::b_xnrm2(A.size(0) - 1, b_A));
        if (atmp >= 0.0) {
          beta1 = -beta1;
        }
        tau_data = (beta1 - atmp) / beta1;
        wj = 1.0 / (atmp - beta1);
        for (int k{2}; k <= i; k++) {
          b_A[k - 1] = wj * b_A[k - 1];
        }
        for (int k{0}; k < knt; k++) {
          beta1 *= 1.0020841800044864E-292;
        }
        atmp = beta1;
      } else {
        tau_data = (beta1 - b_A[0]) / beta1;
        wj = 1.0 / (b_A[0] - beta1);
        for (int k{2}; k <= i; k++) {
          b_A[k - 1] = wj * b_A[k - 1];
        }
        atmp = beta1;
      }
    }
    b_A[0] = atmp;
    rankA = 0;
    wj = std::abs(b_A[0]);
    if (!(wj <=
          std::fmin(1.4901161193847656E-8,
                    2.2204460492503131E-15 * static_cast<double>(b_A.size(0))) *
              wj)) {
      rankA = 1;
    }
    b_B.set_size(B.size(0));
    knt = B.size(0);
    for (i = 0; i < knt; i++) {
      b_B[i] = B[i];
    }
    Y = 0.0;
    knt = b_A.size(0);
    if (tau_data != 0.0) {
      wj = b_B[0];
      for (int k{2}; k <= knt; k++) {
        wj += b_A[k - 1] * b_B[k - 1];
      }
      wj *= tau_data;
      if (wj != 0.0) {
        b_B[0] = b_B[0] - wj;
        for (int k{2}; k <= knt; k++) {
          b_B[k - 1] = b_B[k - 1] - b_A[k - 1] * wj;
        }
      }
    }
    for (int k{0}; k < rankA; k++) {
      Y = b_B[0];
    }
    for (knt = rankA; knt >= 1; knt--) {
      Y /= b_A[0];
    }
  }
  return Y;
}

} // namespace coder

//
// File trailer for mldivide.cpp
//
// [EOF]
//
