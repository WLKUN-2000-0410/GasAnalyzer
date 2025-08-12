//
// File: qrsolve.cpp
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

// Include Files
#include "qrsolve.h"
#include "cal_baseline_chongda_rtwutil.h"
#include "rt_nonfinite.h"
#include "xnrm2.h"
#include "coder_array.h"
#include <cmath>
#include <cstring>

// Function Definitions
//
// Arguments    : const ::coder::array<double, 2U> &A
//                const ::coder::array<double, 1U> &B
//                double Y[3]
//                int *rankA
//                double R_data[]
//                int R_size[2]
// Return Type  : void
//
namespace coder {
namespace internal {
void qrsolve(const ::coder::array<double, 2U> &A,
             const ::coder::array<double, 1U> &B, double Y[3], int *rankA,
             double R_data[], int R_size[2])
{
  array<double, 2U> b_A;
  array<double, 1U> b_B;
  double tau_data[3];
  double vn1[3];
  double vn2[3];
  double work[3];
  double d;
  double smax;
  int assumedRank;
  int i;
  int ix;
  int k;
  int m;
  int ma;
  int pvt;
  signed char jpvt[3];
  b_A.set_size(A.size(0), 3);
  pvt = A.size(0) * 3;
  for (i = 0; i < pvt; i++) {
    b_A[i] = A[i];
  }
  m = A.size(0);
  ma = A.size(0);
  tau_data[0] = 0.0;
  jpvt[0] = 1;
  work[0] = 0.0;
  d = blas::xnrm2(A.size(0), A, 1);
  vn1[0] = d;
  vn2[0] = d;
  tau_data[1] = 0.0;
  jpvt[1] = 2;
  work[1] = 0.0;
  d = blas::xnrm2(A.size(0), A, A.size(0) + 1);
  vn1[1] = d;
  vn2[1] = d;
  tau_data[2] = 0.0;
  jpvt[2] = 3;
  work[2] = 0.0;
  d = blas::xnrm2(A.size(0), A, (A.size(0) << 1) + 1);
  vn1[2] = d;
  vn2[2] = d;
  for (int b_i{0}; b_i < 3; b_i++) {
    double atmp;
    double s;
    int ii;
    int ip1;
    int lastc;
    int mmi;
    ip1 = b_i + 2;
    lastc = b_i * ma;
    ii = lastc + b_i;
    mmi = (m - b_i) - 1;
    ix = 3 - b_i;
    pvt = 0;
    if (3 - b_i > 1) {
      smax = std::abs(vn1[b_i]);
      for (k = 2; k <= ix; k++) {
        s = std::abs(vn1[(b_i + k) - 1]);
        if (s > smax) {
          pvt = k - 1;
          smax = s;
        }
      }
    }
    pvt += b_i;
    if (pvt != b_i) {
      ix = pvt * ma;
      for (k = 0; k < m; k++) {
        assumedRank = ix + k;
        smax = b_A[assumedRank];
        i = lastc + k;
        b_A[assumedRank] = b_A[i];
        b_A[i] = smax;
      }
      ix = jpvt[pvt];
      jpvt[pvt] = jpvt[b_i];
      jpvt[b_i] = static_cast<signed char>(ix);
      vn1[pvt] = vn1[b_i];
      vn2[pvt] = vn2[b_i];
    }
    if (b_i + 1 < m) {
      atmp = b_A[ii];
      ix = ii + 2;
      tau_data[b_i] = 0.0;
      smax = blas::xnrm2(mmi, b_A, ii + 2);
      if (smax != 0.0) {
        s = rt_hypotd_snf(b_A[ii], smax);
        if (b_A[ii] >= 0.0) {
          s = -s;
        }
        if (std::abs(s) < 1.0020841800044864E-292) {
          pvt = 0;
          i = ii + mmi;
          do {
            pvt++;
            for (k = ix; k <= i + 1; k++) {
              b_A[k - 1] = 9.9792015476736E+291 * b_A[k - 1];
            }
            s *= 9.9792015476736E+291;
            atmp *= 9.9792015476736E+291;
          } while ((std::abs(s) < 1.0020841800044864E-292) && (pvt < 20));
          s = rt_hypotd_snf(atmp, blas::xnrm2(mmi, b_A, ii + 2));
          if (atmp >= 0.0) {
            s = -s;
          }
          tau_data[b_i] = (s - atmp) / s;
          smax = 1.0 / (atmp - s);
          i = ii + mmi;
          for (k = ix; k <= i + 1; k++) {
            b_A[k - 1] = smax * b_A[k - 1];
          }
          for (k = 0; k < pvt; k++) {
            s *= 1.0020841800044864E-292;
          }
          atmp = s;
        } else {
          tau_data[b_i] = (s - b_A[ii]) / s;
          smax = 1.0 / (b_A[ii] - s);
          i = ii + mmi;
          for (k = ix; k <= i + 1; k++) {
            b_A[k - 1] = smax * b_A[k - 1];
          }
          atmp = s;
        }
      }
      b_A[ii] = atmp;
    } else {
      tau_data[2] = 0.0;
    }
    if (b_i + 1 < 3) {
      int jA;
      int lastv;
      atmp = b_A[ii];
      b_A[ii] = 1.0;
      jA = (ii + ma) + 1;
      if (tau_data[b_i] != 0.0) {
        boolean_T exitg2;
        lastv = mmi;
        pvt = ii + mmi;
        while ((lastv + 1 > 0) && (b_A[pvt] == 0.0)) {
          lastv--;
          pvt--;
        }
        lastc = 1 - b_i;
        exitg2 = false;
        while ((!exitg2) && (lastc + 1 > 0)) {
          int exitg1;
          ix = jA + lastc * ma;
          k = ix;
          do {
            exitg1 = 0;
            if (k <= ix + lastv) {
              if (b_A[k - 1] != 0.0) {
                exitg1 = 1;
              } else {
                k++;
              }
            } else {
              lastc--;
              exitg1 = 2;
            }
          } while (exitg1 == 0);
          if (exitg1 == 1) {
            exitg2 = true;
          }
        }
      } else {
        lastv = -1;
        lastc = -1;
      }
      if (lastv + 1 > 0) {
        if (lastc + 1 != 0) {
          std::memset(&work[0], 0,
                      static_cast<unsigned int>(lastc + 1) * sizeof(double));
          assumedRank = 0;
          i = jA + ma * lastc;
          for (pvt = jA; ma < 0 ? pvt >= i : pvt <= i; pvt += ma) {
            smax = 0.0;
            ix = pvt + lastv;
            for (k = pvt; k <= ix; k++) {
              smax += b_A[k - 1] * b_A[(ii + k) - pvt];
            }
            work[assumedRank] += smax;
            assumedRank++;
          }
        }
        if (!(-tau_data[b_i] == 0.0)) {
          for (k = 0; k <= lastc; k++) {
            d = work[k];
            if (d != 0.0) {
              smax = d * -tau_data[b_i];
              i = lastv + jA;
              for (assumedRank = jA; assumedRank <= i; assumedRank++) {
                b_A[assumedRank - 1] =
                    b_A[assumedRank - 1] + b_A[(ii + assumedRank) - jA] * smax;
              }
            }
            jA += ma;
          }
        }
      }
      b_A[ii] = atmp;
    }
    for (k = ip1; k < 4; k++) {
      pvt = b_i + (k - 1) * ma;
      d = vn1[k - 1];
      if (d != 0.0) {
        smax = std::abs(b_A[pvt]) / d;
        smax = 1.0 - smax * smax;
        if (smax < 0.0) {
          smax = 0.0;
        }
        s = d / vn2[k - 1];
        s = smax * (s * s);
        if (s <= 1.4901161193847656E-8) {
          if (b_i + 1 < m) {
            d = blas::xnrm2(mmi, b_A, pvt + 2);
            vn1[k - 1] = d;
            vn2[k - 1] = d;
          } else {
            vn1[k - 1] = 0.0;
            vn2[k - 1] = 0.0;
          }
        } else {
          vn1[k - 1] = d * std::sqrt(smax);
        }
      }
    }
  }
  *rankA = 0;
  smax = std::fmin(1.4901161193847656E-8,
                   2.2204460492503131E-15 * static_cast<double>(b_A.size(0))) *
         std::abs(b_A[0]);
  while ((*rankA < 3) &&
         (!(std::abs(b_A[*rankA + b_A.size(0) * *rankA]) <= smax))) {
    (*rankA)++;
  }
  assumedRank = 0;
  if (b_A[0] != 0.0) {
    assumedRank = 1;
  }
  if (b_A[b_A.size(0) + 1] != 0.0) {
    assumedRank++;
  }
  if (b_A[b_A.size(0) * 2 + 2] != 0.0) {
    assumedRank++;
  }
  b_B.set_size(B.size(0));
  pvt = B.size(0);
  for (i = 0; i < pvt; i++) {
    b_B[i] = B[i];
  }
  m = b_A.size(0);
  for (k = 0; k < 3; k++) {
    Y[k] = 0.0;
    if (tau_data[k] != 0.0) {
      smax = b_B[k];
      i = k + 2;
      for (int b_i{i}; b_i <= m; b_i++) {
        smax += b_A[(b_i + b_A.size(0) * k) - 1] * b_B[b_i - 1];
      }
      smax *= tau_data[k];
      if (smax != 0.0) {
        b_B[k] = b_B[k] - smax;
        for (int b_i{i}; b_i <= m; b_i++) {
          b_B[b_i - 1] = b_B[b_i - 1] - b_A[(b_i + b_A.size(0) * k) - 1] * smax;
        }
      }
    }
  }
  for (int b_i{0}; b_i < assumedRank; b_i++) {
    Y[jpvt[b_i] - 1] = b_B[b_i];
  }
  for (k = assumedRank; k >= 1; k--) {
    pvt = jpvt[k - 1] - 1;
    Y[pvt] /= b_A[(k + b_A.size(0) * (k - 1)) - 1];
    for (int b_i{0}; b_i <= k - 2; b_i++) {
      ix = jpvt[b_i] - 1;
      Y[ix] -= Y[pvt] * b_A[b_i + b_A.size(0) * (k - 1)];
    }
  }
  R_size[0] = 3;
  R_size[1] = 3;
  for (k = 0; k < 3; k++) {
    for (int b_i{0}; b_i <= k; b_i++) {
      R_data[b_i + 3 * k] = b_A[b_i + b_A.size(0) * k];
    }
    i = k + 2;
    if (i <= 3) {
      std::memset(&R_data[(k * 3 + i) + -1], 0,
                  static_cast<unsigned int>(-i + 4) * sizeof(double));
    }
  }
}

} // namespace internal
} // namespace coder

//
// File trailer for qrsolve.cpp
//
// [EOF]
//
