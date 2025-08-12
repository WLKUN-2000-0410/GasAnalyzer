//
// File: Opt_fc.cpp
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

// Include Files
#include "Opt_fc.h"
#include "cal_baseline_chongda_data.h"
#include "cal_baseline_chongda_initialize.h"
#include "rt_nonfinite.h"
#include "coder_array.h"
#include <cmath>

// Function Definitions
//
// 窄峰寻优
//
// Arguments    : const coder::array<double, 2U> &z
// Return Type  : double
//
double Opt_fc(const coder::array<double, 2U> &z)
{
  coder::array<double, 1U> dy;
  coder::array<double, 1U> y;
  coder::array<boolean_T, 1U> b_x;
  double Opt;
  double Shou_Wei;
  double count;
  double m;
  int cc;
  int i2;
  int k;
  int n;
  int nz;
  int vlen;
  boolean_T exitg1;
  if (!isInitialized_cal_baseline_chongda) {
    cal_baseline_chongda_initialize();
  }
  y.set_size(z.size(0));
  vlen = z.size(0);
  for (k = 0; k < vlen; k++) {
    y[k] = z[k + z.size(0)];
  }
  k = z.size(0);
  for (nz = 0; nz < k; nz++) {
    if (std::isnan(y[nz]) || (y[nz] > 1.0E+20)) {
      y[nz] = 100.0;
    }
  }
  m = 0.0001;
  Shou_Wei = 0.01;
  n = 1;
  cc = 0;
  i2 = 0;
  count = 0.0;
  exitg1 = false;
  while ((!exitg1) && (cc == 0)) {
    boolean_T x[5];
    boolean_T c;
    boolean_T exitg2;
    for (k = 0; k < 5; k++) {
      x[k] = (m > static_cast<double>(k) + 1.0);
    }
    if (((((x[0] + x[1]) + x[2]) + x[3]) + x[4] != 5) ||
        (std::abs((y[0] - y[5]) / y[0]) > Shou_Wei)) {
      c = true;
    } else {
      c = false;
    }
    count = 0.0;
    exitg2 = false;
    while ((!exitg2) && c) {
      double dy_tmp;
      dy.set_size(0);
      for (nz = 0; nz < 5; nz++) {
        k = dy.size(0);
        dy.set_size(dy.size(0) + 1);
        vlen = nz + n;
        dy_tmp = y[vlen - 1];
        dy[k] = std::abs((y[vlen] - dy_tmp) / dy_tmp);
      }
      n++;
      count++;
      if (n > z.size(0) - 5) {
        n = 0;
        exitg2 = true;
      } else {
        b_x.set_size(dy.size(0));
        vlen = dy.size(0);
        for (k = 0; k < vlen; k++) {
          b_x[k] = (dy[k] < m);
        }
        vlen = b_x.size(0);
        if (b_x.size(0) == 0) {
          nz = 0;
        } else {
          nz = b_x[0];
          for (k = 2; k <= vlen; k++) {
            nz += b_x[k - 1];
          }
        }
        if (nz == 5) {
          dy_tmp = y[n - 1];
          if (!(std::abs((dy_tmp - y[n + 4]) / dy_tmp) > Shou_Wei)) {
            b_x.set_size(dy.size(0));
            vlen = dy.size(0);
            for (k = 0; k < vlen; k++) {
              b_x[k] = (dy[k] == 0.0);
            }
            vlen = b_x.size(0);
            if (b_x.size(0) == 0) {
              nz = 0;
            } else {
              nz = b_x[0];
              for (k = 2; k <= vlen; k++) {
                nz += b_x[k - 1];
              }
            }
            if (nz < 1) {
              c = false;
            }
          }
        }
      }
    }
    if (n != 0) {
      cc = 1;
    }
    n = 1;
    m *= 3.1622776601683795;
    Shou_Wei *= 1.7782794100389228;
    i2++;
    if (i2 > 5) {
      n = 0;
      exitg1 = true;
    }
  }
  if (n == 1) {
    Opt = z[static_cast<int>(count) - 1];
  } else {
    Opt = 0.0;
  }
  return Opt;
}

//
// File trailer for Opt_fc.cpp
//
// [EOF]
//
