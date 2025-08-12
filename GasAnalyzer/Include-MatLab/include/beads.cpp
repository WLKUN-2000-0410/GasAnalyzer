//
// File: beads.cpp
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

// Include Files
#include "beads.h"
#include "blockedSummation.h"
#include "cal_baseline_chongda_data.h"
#include "cal_baseline_chongda_initialize.h"
#include "colon.h"
#include "diff.h"
#include "rt_nonfinite.h"
#include "sparse1.h"
#include "spdiags.h"
#include "coder_array.h"
#include <cmath>

// Function Declarations
static void binary_expand_op(coder::sparse *in1,
                             const coder::array<double, 1U> &in2,
                             const coder::array<double, 1U> &in3, int in4);

static void binary_expand_op(coder::array<double, 1U> &in1,
                             const coder::sparse *in2,
                             const coder::array<double, 1U> &in3,
                             const coder::array<double, 1U> &in4);

static void binary_expand_op(coder::array<double, 1U> &in1, double in2,
                             const coder::array<double, 1U> &in3, double in4,
                             const coder::array<double, 1U> &in5,
                             const coder::array<int, 1U> &in6, double in7);

static void binary_expand_op(coder::array<double, 1U> &in1,
                             const coder::array<double, 1U> &in2);

static void minus(coder::array<double, 1U> &in1,
                  const coder::array<double, 1U> &in2,
                  const coder::array<double, 1U> &in3);

static void minus(coder::array<double, 1U> &in1,
                  const coder::array<double, 1U> &in2);

static double rt_powd_snf(double u0, double u1);

// Function Definitions
//
// Arguments    : coder::sparse *in1
//                const coder::array<double, 1U> &in2
//                const coder::array<double, 1U> &in3
//                int in4
// Return Type  : void
//
static void binary_expand_op(coder::sparse *in1,
                             const coder::array<double, 1U> &in2,
                             const coder::array<double, 1U> &in3, int in4)
{
  coder::array<double, 1U> b_in2;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  if (in3.size(0) == 1) {
    i = in2.size(0);
  } else {
    i = in3.size(0);
  }
  b_in2.set_size(i);
  stride_0_0 = (in2.size(0) != 1);
  stride_1_0 = (in3.size(0) != 1);
  if (in3.size(0) == 1) {
    loop_ub = in2.size(0);
  } else {
    loop_ub = in3.size(0);
  }
  for (i = 0; i < loop_ub; i++) {
    b_in2[i] = in2[i * stride_0_0] * (1.0 / (in3[i * stride_1_0] + 1.0E-6));
  }
  coder::spdiags(b_in2, 2.0 * static_cast<double>(in4) - 3.0,
                 2.0 * static_cast<double>(in4) - 3.0, in1);
}

//
// Arguments    : coder::array<double, 1U> &in1
//                const coder::sparse *in2
//                const coder::array<double, 1U> &in3
//                const coder::array<double, 1U> &in4
// Return Type  : void
//
static void binary_expand_op(coder::array<double, 1U> &in1,
                             const coder::sparse *in2,
                             const coder::array<double, 1U> &in3,
                             const coder::array<double, 1U> &in4)
{
  coder::array<double, 1U> b_in3;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  if (in4.size(0) == 1) {
    i = in3.size(0);
  } else {
    i = in4.size(0);
  }
  b_in3.set_size(i);
  stride_0_0 = (in3.size(0) != 1);
  stride_1_0 = (in4.size(0) != 1);
  if (in4.size(0) == 1) {
    loop_ub = in3.size(0);
  } else {
    loop_ub = in4.size(0);
  }
  for (i = 0; i < loop_ub; i++) {
    b_in3[i] = in3[i * stride_0_0] - in4[i * stride_1_0];
  }
  in2->mldivide(b_in3, in1);
}

//
// Arguments    : coder::array<double, 1U> &in1
//                double in2
//                const coder::array<double, 1U> &in3
//                double in4
//                const coder::array<double, 1U> &in5
//                const coder::array<int, 1U> &in6
//                double in7
// Return Type  : void
//
static void binary_expand_op(coder::array<double, 1U> &in1, double in2,
                             const coder::array<double, 1U> &in3, double in4,
                             const coder::array<double, 1U> &in5,
                             const coder::array<int, 1U> &in6, double in7)
{
  double d;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  d = 1.0E-6 * (in7 + 1.0) / 4.0;
  if (in6.size(0) == 1) {
    i = in3.size(0);
  } else {
    i = in6.size(0);
  }
  in1.set_size(i);
  stride_0_0 = (in3.size(0) != 1);
  stride_1_0 = (in6.size(0) != 1);
  if (in6.size(0) == 1) {
    loop_ub = in3.size(0);
  } else {
    loop_ub = in6.size(0);
  }
  for (i = 0; i < loop_ub; i++) {
    in1[i] =
        (in2 * in3[i * stride_0_0] + in4 * in5[in6[i * stride_1_0] - 1]) + d;
  }
}

//
// Arguments    : coder::array<double, 1U> &in1
//                const coder::array<double, 1U> &in2
// Return Type  : void
//
static void binary_expand_op(coder::array<double, 1U> &in1,
                             const coder::array<double, 1U> &in2)
{
  coder::array<double, 1U> b_in1;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  if (in2.size(0) == 1) {
    i = in1.size(0);
  } else {
    i = in2.size(0);
  }
  b_in1.set_size(i);
  stride_0_0 = (in1.size(0) != 1);
  stride_1_0 = (in2.size(0) != 1);
  if (in2.size(0) == 1) {
    loop_ub = in1.size(0);
  } else {
    loop_ub = in2.size(0);
  }
  for (i = 0; i < loop_ub; i++) {
    b_in1[i] = in1[i * stride_0_0] - 1.0E-6 * in2[i * stride_1_0];
  }
  in1.set_size(b_in1.size(0));
  loop_ub = b_in1.size(0);
  for (i = 0; i < loop_ub; i++) {
    in1[i] = b_in1[i];
  }
}

//
// Arguments    : coder::array<double, 1U> &in1
//                const coder::array<double, 1U> &in2
//                const coder::array<double, 1U> &in3
// Return Type  : void
//
static void minus(coder::array<double, 1U> &in1,
                  const coder::array<double, 1U> &in2,
                  const coder::array<double, 1U> &in3)
{
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  if (in3.size(0) == 1) {
    i = in2.size(0);
  } else {
    i = in3.size(0);
  }
  in1.set_size(i);
  stride_0_0 = (in2.size(0) != 1);
  stride_1_0 = (in3.size(0) != 1);
  if (in3.size(0) == 1) {
    loop_ub = in2.size(0);
  } else {
    loop_ub = in3.size(0);
  }
  for (i = 0; i < loop_ub; i++) {
    in1[i] = in2[i * stride_0_0] - in3[i * stride_1_0];
  }
}

//
// Arguments    : coder::array<double, 1U> &in1
//                const coder::array<double, 1U> &in2
// Return Type  : void
//
static void minus(coder::array<double, 1U> &in1,
                  const coder::array<double, 1U> &in2)
{
  coder::array<double, 1U> b_in1;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  if (in2.size(0) == 1) {
    i = in1.size(0);
  } else {
    i = in2.size(0);
  }
  b_in1.set_size(i);
  stride_0_0 = (in1.size(0) != 1);
  stride_1_0 = (in2.size(0) != 1);
  if (in2.size(0) == 1) {
    loop_ub = in1.size(0);
  } else {
    loop_ub = in2.size(0);
  }
  for (i = 0; i < loop_ub; i++) {
    b_in1[i] = in1[i * stride_0_0] - in2[i * stride_1_0];
  }
  in1.set_size(b_in1.size(0));
  loop_ub = b_in1.size(0);
  for (i = 0; i < loop_ub; i++) {
    in1[i] = b_in1[i];
  }
}

//
// Arguments    : double u0
//                double u1
// Return Type  : double
//
static double rt_powd_snf(double u0, double u1)
{
  double y;
  if (std::isnan(u0) || std::isnan(u1)) {
    y = rtNaN;
  } else {
    double d;
    double d1;
    d = std::abs(u0);
    d1 = std::abs(u1);
    if (std::isinf(u1)) {
      if (d == 1.0) {
        y = 1.0;
      } else if (d > 1.0) {
        if (u1 > 0.0) {
          y = rtInf;
        } else {
          y = 0.0;
        }
      } else if (u1 > 0.0) {
        y = 0.0;
      } else {
        y = rtInf;
      }
    } else if (d1 == 0.0) {
      y = 1.0;
    } else if (d1 == 1.0) {
      if (u1 > 0.0) {
        y = u0;
      } else {
        y = 1.0 / u0;
      }
    } else if (u1 == 2.0) {
      y = u0 * u0;
    } else if ((u1 == 0.5) && (u0 >= 0.0)) {
      y = std::sqrt(u0);
    } else if ((u0 < 0.0) && (u1 > std::floor(u1))) {
      y = rtNaN;
    } else {
      y = std::pow(u0, u1);
    }
  }
  return y;
}

//
// beads
//  去基线算法
//
// Arguments    : const coder::array<double, 1U> &y
//                double d
//                double fc
//                double r
//                double lam0
//                double lam1
//                double lam2
//                coder::array<double, 1U> &x
//                coder::array<double, 1U> &f
//                double cost[30]
// Return Type  : void
//
void beads(const coder::array<double, 1U> &y, double d, double fc, double r,
           double lam0, double lam1, double lam2, coder::array<double, 1U> &x,
           coder::array<double, 1U> &f, double cost[30])
{
  static const signed char iv[3]{-1, 2, -1};
  static const signed char iv1[3]{1, 2, 1};
  coder::sparse B;
  coder::sparse BTB;
  coder::sparse D;
  coder::sparse D1;
  coder::sparse D2;
  coder::sparse Lambda;
  coder::sparse b_A;
  coder::sparse c;
  coder::sparse r4;
  coder::array<double, 2U> A;
  coder::array<double, 2U> b;
  coder::array<double, 2U> b1;
  coder::array<double, 2U> b_a;
  coder::array<double, 2U> b_r;
  coder::array<double, 2U> c_a;
  coder::array<double, 2U> r1;
  coder::array<double, 1U> b_d;
  coder::array<double, 1U> b_gamma;
  coder::array<double, 1U> b_x;
  coder::array<double, 1U> b_y;
  coder::array<double, 1U> c_x;
  coder::array<double, 1U> d_a;
  coder::array<double, 1U> d_x;
  coder::array<double, 1U> varargout_1;
  coder::array<double, 1U> w;
  coder::array<int, 1U> r2;
  coder::array<int, 1U> r3;
  coder::array<int, 1U> r5;
  coder::array<int, 1U> r6;
  coder::array<int, 1U> r7;
  coder::array<int, 1U> r8;
  coder::array<boolean_T, 1U> b_k;
  double a;
  double a_tmp;
  double x_tmp;
  int N;
  int b_loop_ub;
  int dimSize;
  int end;
  int i;
  int k;
  int loop_ub;
  int nx;
  if (!isInitialized_cal_baseline_chongda) {
    cal_baseline_chongda_initialize();
  }
  x.set_size(y.size(0));
  loop_ub = y.size(0);
  for (i = 0; i < loop_ub; i++) {
    x[i] = y[i];
  }
  N = y.size(0);
  //  --- local function ----
  b1.set_size(1, 2);
  b1[0] = 1.0;
  b1[1] = -1.0;
  i = static_cast<int>(d - 1.0);
  for (int b_i{0}; b_i < i; b_i++) {
    A.set_size(1, b1.size(1));
    loop_ub = b1.size(1);
    for (end = 0; end < loop_ub; end++) {
      A[end] = b1[end];
    }
    nx = b1.size(1) + 2;
    b1.set_size(1, nx);
    for (end = 0; end < nx; end++) {
      b1[end] = 0.0;
    }
    if (A.size(1) < 3) {
      for (k = 0; k < 2; k++) {
        b1[k] = b1[k] - A[k];
        b1[k + 1] = b1[k + 1] + A[k] * 2.0;
        b1[k + 2] = b1[k + 2] - A[k];
      }
    } else {
      end = A.size(1) - 1;
      for (k = 0; k < 3; k++) {
        for (dimSize = 0; dimSize <= end; dimSize++) {
          nx = k + dimSize;
          b1[nx] = b1[nx] + static_cast<double>(iv[k]) * A[dimSize];
        }
      }
    }
    //          b1 = new_b1;
  }
  b.set_size(1, b1.size(1) + 1);
  loop_ub = b1.size(1) + 1;
  for (end = 0; end < loop_ub; end++) {
    b[end] = 0.0;
  }
  end = b1.size(1) - 1;
  for (k = 0; k < 2; k++) {
    for (dimSize = 0; dimSize <= end; dimSize++) {
      nx = k + dimSize;
      b[nx] = b[nx] + (2.0 * ((static_cast<double>(k) + 1.0) - 1.0) - 1.0) *
                          b1[dimSize];
    }
  }
  a_tmp = std::cos(6.2831853071795862 * fc);
  a = rt_powd_snf((1.0 - a_tmp) / (a_tmp + 1.0), d);
  b_a.set_size(1, 3);
  b_a[0] = 1.0;
  b_a[1] = 2.0;
  b_a[2] = 1.0;
  for (int b_i{0}; b_i < i; b_i++) {
    A.set_size(1, b_a.size(1));
    loop_ub = b_a.size(1);
    for (end = 0; end < loop_ub; end++) {
      A[end] = b_a[end];
    }
    nx = b_a.size(1) + 2;
    b_a.set_size(1, nx);
    for (end = 0; end < nx; end++) {
      b_a[end] = 0.0;
    }
    end = A.size(1) - 1;
    for (k = 0; k < 3; k++) {
      for (dimSize = 0; dimSize <= end; dimSize++) {
        nx = k + dimSize;
        b_a[nx] = b_a[nx] + static_cast<double>(iv1[k]) * A[dimSize];
      }
    }
    //          a = new_a;
  }
  b_a.set_size(1, b.size(1));
  loop_ub = b.size(1) - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_a[i] = b[i] + a * b_a[i];
  }
  if (std::isnan(-d) || std::isnan(d)) {
    b1.set_size(1, 1);
    b1[0] = rtNaN;
  } else if (d < -d) {
    b1.set_size(1, 0);
  } else if ((std::isinf(-d) || std::isinf(d)) && (-d == d)) {
    b1.set_size(1, 1);
    b1[0] = rtNaN;
  } else if (std::floor(-d) == -d) {
    loop_ub = static_cast<int>(d - (-d));
    b1.set_size(1, loop_ub + 1);
    for (i = 0; i <= loop_ub; i++) {
      b1[i] = -d + static_cast<double>(i);
    }
  } else {
    coder::eml_float_colon(-d, d, b1);
  }
  c_a.set_size(y.size(0), b_a.size(1));
  loop_ub = b_a.size(1);
  for (i = 0; i < loop_ub; i++) {
    b_loop_ub = y.size(0);
    for (end = 0; end < b_loop_ub; end++) {
      c_a[end + c_a.size(0) * i] = b_a[i];
    }
  }
  coder::spdiags(c_a, b1, static_cast<double>(y.size(0)),
                 static_cast<double>(y.size(0)), &b_A);
  //  A: Symmetric banded matrix
  if (std::isnan(-d) || std::isnan(d)) {
    b1.set_size(1, 1);
    b1[0] = rtNaN;
  } else if (d < -d) {
    b1.set_size(1, 0);
  } else if ((std::isinf(-d) || std::isinf(d)) && (-d == d)) {
    b1.set_size(1, 1);
    b1[0] = rtNaN;
  } else if (std::floor(-d) == -d) {
    b1.set_size(1, static_cast<int>(d - (-d)) + 1);
    loop_ub = static_cast<int>(d - (-d));
    for (i = 0; i <= loop_ub; i++) {
      b1[i] = -d + static_cast<double>(i);
    }
  } else {
    coder::eml_float_colon(-d, d, b1);
  }
  c_a.set_size(y.size(0), b.size(1));
  loop_ub = b.size(1);
  for (i = 0; i < loop_ub; i++) {
    b_loop_ub = y.size(0);
    for (end = 0; end < b_loop_ub; end++) {
      c_a[end + c_a.size(0) * i] = b[i];
    }
  }
  coder::spdiags(c_a, b1, static_cast<double>(y.size(0)),
                 static_cast<double>(y.size(0)), &B);
  //  B: banded matrix
  b_r.set_size(y.size(0) - 1, 2);
  loop_ub = y.size(0) - 1;
  for (i = 0; i < loop_ub; i++) {
    b_r[i] = -1.0;
  }
  loop_ub = y.size(0) - 1;
  for (i = 0; i < loop_ub; i++) {
    b_r[i + b_r.size(0)] = 1.0;
  }
  coder::spdiags(b_r, static_cast<double>(y.size(0)) - 1.0,
                 static_cast<double>(y.size(0)), &D1);
  r1.set_size(y.size(0) - 1, 3);
  loop_ub = y.size(0) - 1;
  for (i = 0; i < loop_ub; i++) {
    r1[i] = 1.0;
  }
  loop_ub = y.size(0) - 1;
  for (i = 0; i < loop_ub; i++) {
    r1[i + r1.size(0)] = -2.0;
  }
  loop_ub = y.size(0) - 1;
  for (i = 0; i < loop_ub; i++) {
    r1[i + r1.size(0) * 2] = 1.0;
  }
  coder::b_spdiags(r1, static_cast<double>(y.size(0)) - 2.0,
                   static_cast<double>(y.size(0)), &D2);
  D1.vertcat(&D2, &D);
  B.ctranspose(&D2);
  D2.mtimes(&B, &BTB);
  w.set_size((y.size(0) + y.size(0)) - 3);
  loop_ub = y.size(0);
  for (i = 0; i <= loop_ub - 2; i++) {
    w[i] = lam1;
  }
  loop_ub = y.size(0);
  for (i = 0; i <= loop_ub - 3; i++) {
    w[(i + y.size(0)) - 1] = lam2;
  }
  a_tmp = (1.0 - r) / 2.0;
  b_A.mldivide(y, b_x);
  BTB.mtimes(b_x, b_d);
  b_A.ctranspose(&D1);
  D1.times(lam0, &c);
  d_a.set_size(y.size(0));
  loop_ub = y.size(0);
  for (i = 0; i < loop_ub; i++) {
    d_a[i] = a_tmp;
  }
  c.mtimes(d_a, b_x);
  if (b_d.size(0) == b_x.size(0)) {
    loop_ub = b_d.size(0);
    for (i = 0; i < loop_ub; i++) {
      b_d[i] = b_d[i] - b_x[i];
    }
  } else {
    minus(b_d, b_x);
  }
  b_gamma.set_size(y.size(0));
  loop_ub = y.size(0);
  for (i = 0; i < loop_ub; i++) {
    b_gamma[i] = 1.0;
  }
  x_tmp = (r + 1.0) / 4.0;
  a = (r + 1.0) / 4.0E-6;
  loop_ub = w.size(0);
  b_loop_ub = y.size(0);
  for (int b_i{0}; b_i < 30; b_i++) {
    double work_data;
    D.mtimes(x, d_a);
    nx = d_a.size(0);
    b_y.set_size(d_a.size(0));
    for (k = 0; k < nx; k++) {
      b_y[k] = std::abs(d_a[k]);
    }
    if (w.size(0) == b_y.size(0)) {
      b_y.set_size(w.size(0));
      for (i = 0; i < loop_ub; i++) {
        b_y[i] = w[i] * (1.0 / (b_y[i] + 1.0E-6));
      }
      coder::spdiags(b_y, 2.0 * static_cast<double>(N) - 3.0,
                     2.0 * static_cast<double>(N) - 3.0, &Lambda);
    } else {
      binary_expand_op(&Lambda, w, b_y, N);
    }
    nx = x.size(0);
    b_y.set_size(x.size(0));
    for (k = 0; k < nx; k++) {
      b_y[k] = std::abs(x[k]);
    }
    nx = b_y.size(0);
    b_k.set_size(b_y.size(0));
    for (i = 0; i < nx; i++) {
      b_k[i] = (b_y[i] > 1.0E-6);
    }
    nx = b_k.size(0) - 1;
    dimSize = 0;
    for (i = 0; i <= nx; i++) {
      if (!b_k[i]) {
        dimSize++;
      }
    }
    r2.set_size(dimSize);
    k = 0;
    for (i = 0; i <= nx; i++) {
      if (!b_k[i]) {
        r2[k] = i + 1;
        k++;
      }
    }
    nx = r2.size(0);
    for (i = 0; i < nx; i++) {
      b_gamma[r2[i] - 1] = x_tmp / 1.0E-6;
    }
    nx = b_k.size(0) - 1;
    dimSize = 0;
    for (i = 0; i <= nx; i++) {
      if (b_k[i]) {
        dimSize++;
      }
    }
    r3.set_size(dimSize);
    k = 0;
    for (i = 0; i <= nx; i++) {
      if (b_k[i]) {
        r3[k] = i + 1;
        k++;
      }
    }
    i = r3.size(0);
    b_y.set_size(r3.size(0));
    for (k = 0; k < i; k++) {
      b_y[k] = std::abs(x[r3[k] - 1]);
    }
    nx = b_y.size(0);
    for (i = 0; i < nx; i++) {
      b_y[i] = x_tmp / b_y[i];
    }
    nx = b_k.size(0);
    k = 0;
    for (i = 0; i < nx; i++) {
      if (b_k[i]) {
        b_gamma[i] = b_y[k];
        k++;
      }
    }
    coder::spdiags(b_gamma, static_cast<double>(N), static_cast<double>(N),
                   &D1);
    D1.times(2.0 * lam0, &c);
    D.ctranspose(&D2);
    D2.mtimes(&Lambda, &r4);
    r4.mtimes(&D, &D2);
    c.plus(&D2, &D1);
    b_A.ctranspose(&D2);
    D2.mtimes(&D1, &r4);
    r4.mtimes(&b_A, &D2);
    BTB.plus(&D2, &r4);
    r4.mldivide(b_d, b_x);
    b_A.mtimes(b_x, x);
    if (y.size(0) == x.size(0)) {
      b_y.set_size(y.size(0));
      for (i = 0; i < b_loop_ub; i++) {
        b_y[i] = y[i] - x[i];
      }
      b_A.mldivide(b_y, b_x);
    } else {
      binary_expand_op(b_x, &b_A, y, x);
    }
    B.mtimes(b_x, varargout_1);
    nx = x.size(0);
    b_x.set_size(x.size(0));
    for (k = 0; k < nx; k++) {
      b_x[k] = std::abs(x[k]);
    }
    b_k.set_size(b_x.size(0));
    nx = b_x.size(0);
    for (i = 0; i < nx; i++) {
      b_k[i] = (b_x[i] <= 1.0E-6);
    }
    nx = b_k.size(0) - 1;
    dimSize = 0;
    for (i = 0; i <= nx; i++) {
      if (b_k[i]) {
        dimSize++;
      }
    }
    r5.set_size(dimSize);
    k = 0;
    for (i = 0; i <= nx; i++) {
      if (b_k[i]) {
        r5[k] = i + 1;
        k++;
      }
    }
    b_k.set_size(b_x.size(0));
    nx = b_x.size(0);
    for (i = 0; i < nx; i++) {
      b_k[i] = (b_x[i] <= 1.0E-6);
    }
    nx = b_k.size(0) - 1;
    dimSize = 0;
    for (i = 0; i <= nx; i++) {
      if (b_k[i]) {
        dimSize++;
      }
    }
    r6.set_size(dimSize);
    k = 0;
    for (i = 0; i <= nx; i++) {
      if (b_k[i]) {
        r6[k] = i + 1;
        k++;
      }
    }
    nx = x.size(0) - 1;
    dimSize = 0;
    for (i = 0; i <= nx; i++) {
      if (x[i] > 1.0E-6) {
        dimSize++;
      }
    }
    r7.set_size(dimSize);
    k = 0;
    end = x.size(0) - 1;
    dimSize = 0;
    for (i = 0; i <= nx; i++) {
      if (x[i] > 1.0E-6) {
        r7[k] = i + 1;
        k++;
      }
      if (x[i] < -1.0E-6) {
        dimSize++;
      }
    }
    r8.set_size(dimSize);
    k = 0;
    for (i = 0; i <= end; i++) {
      if (x[i] < -1.0E-6) {
        r8[k] = i + 1;
        k++;
      }
    }
    dimSize = x.size(0);
    if (x.size(0) == 0) {
      b_y.set_size(0);
    } else {
      nx = x.size(0) - 1;
      if (nx > 1) {
        nx = 1;
      }
      if (nx < 1) {
        b_y.set_size(0);
      } else {
        b_y.set_size(x.size(0) - 1);
        if (x.size(0) - 1 != 0) {
          work_data = x[0];
          for (nx = 2; nx <= dimSize; nx++) {
            double tmp2;
            tmp2 = work_data;
            work_data = x[nx - 1];
            b_y[nx - 2] = work_data - tmp2;
          }
        }
      }
    }
    i = b_y.size(0);
    c_x.set_size(b_y.size(0));
    for (k = 0; k < i; k++) {
      c_x[k] = std::abs(b_y[k]);
    }
    coder::diff(x, d_a);
    nx = d_a.size(0);
    d_x.set_size(d_a.size(0));
    for (k = 0; k < nx; k++) {
      d_x[k] = std::abs(d_a[k]);
    }
    nx = varargout_1.size(0);
    b_y.set_size(varargout_1.size(0));
    for (k = 0; k < nx; k++) {
      b_y[k] = std::abs(varargout_1[k]);
    }
    nx = b_y.size(0);
    for (i = 0; i < nx; i++) {
      work_data = b_y[i];
      b_y[i] = work_data * work_data;
    }
    nx = r5.size(0);
    b_x.set_size(r5.size(0));
    for (i = 0; i < nx; i++) {
      work_data = x[r5[i] - 1];
      b_x[i] = work_data * work_data;
    }
    if (b_x.size(0) == r6.size(0)) {
      work_data = 1.0E-6 * (r + 1.0) / 4.0;
      varargout_1.set_size(b_x.size(0));
      nx = b_x.size(0);
      for (i = 0; i < nx; i++) {
        varargout_1[i] = (a * b_x[i] + a_tmp * x[r6[i] - 1]) + work_data;
      }
    } else {
      binary_expand_op(varargout_1, a, b_x, a_tmp, x, r6, r);
    }
    d_a.set_size(c_x.size(0));
    nx = c_x.size(0);
    for (i = 0; i < nx; i++) {
      d_a[i] = c_x[i] + 1.0E-6;
    }
    nx = d_a.size(0);
    for (k = 0; k < nx; k++) {
      d_a[k] = std::log(d_a[k]);
    }
    if (c_x.size(0) == d_a.size(0)) {
      nx = c_x.size(0);
      for (i = 0; i < nx; i++) {
        c_x[i] = c_x[i] - 1.0E-6 * d_a[i];
      }
    } else {
      binary_expand_op(c_x, d_a);
    }
    d_a.set_size(d_x.size(0));
    nx = d_x.size(0);
    for (i = 0; i < nx; i++) {
      d_a[i] = d_x[i] + 1.0E-6;
    }
    nx = d_a.size(0);
    for (k = 0; k < nx; k++) {
      d_a[k] = std::log(d_a[k]);
    }
    if (d_x.size(0) == d_a.size(0)) {
      nx = d_x.size(0);
      for (i = 0; i < nx; i++) {
        d_x[i] = d_x[i] - 1.0E-6 * d_a[i];
      }
    } else {
      binary_expand_op(d_x, d_a);
    }
    nx = r7.size(0);
    d_a.set_size(r7.size(0));
    for (i = 0; i < nx; i++) {
      d_a[i] = x[r7[i] - 1];
    }
    nx = r8.size(0);
    b_x.set_size(r8.size(0));
    for (i = 0; i < nx; i++) {
      b_x[i] = x[r8[i] - 1];
    }
    cost[b_i] =
        ((0.5 * coder::blockedSummation(b_y, b_y.size(0)) +
          lam0 * ((coder::blockedSummation(d_a, r7.size(0)) -
                   r * coder::blockedSummation(b_x, r8.size(0))) +
                  coder::blockedSummation(varargout_1, varargout_1.size(0)))) +
         lam1 * coder::blockedSummation(c_x, c_x.size(0))) +
        lam2 * coder::blockedSummation(d_x, d_x.size(0));
  }
  if (y.size(0) == x.size(0)) {
    f.set_size(y.size(0));
    loop_ub = y.size(0);
    for (i = 0; i < loop_ub; i++) {
      f[i] = y[i] - x[i];
    }
  } else {
    minus(f, y, x);
  }
  b_A.mldivide(f, b_x);
  B.mtimes(b_x, d_a);
  if (f.size(0) == d_a.size(0)) {
    loop_ub = f.size(0);
    for (i = 0; i < loop_ub; i++) {
      f[i] = f[i] - d_a[i];
    }
  } else {
    minus(f, d_a);
  }
}

//
// File trailer for beads.cpp
//
// [EOF]
//
