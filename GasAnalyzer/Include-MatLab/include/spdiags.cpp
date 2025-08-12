//
// File: spdiags.cpp
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

// Include Files
#include "spdiags.h"
#include "colon.h"
#include "rt_nonfinite.h"
#include "sparse.h"
#include "sparse1.h"
#include "coder_array.h"
#include <cmath>

// Function Definitions
//
// Arguments    : const ::coder::array<double, 2U> &arg1
//                double arg3
//                double arg4
//                sparse *res1
// Return Type  : void
//
namespace coder {
void b_spdiags(const ::coder::array<double, 2U> &arg1, double arg3, double arg4,
               sparse *res1)
{
  array<double, 2U> idx;
  array<double, 1U> aDat;
  array<double, 1U> b_i;
  array<int, 2U> r;
  array<int, 1U> aCols;
  array<int, 1U> aRows;
  double len_data[4];
  double minAdjustedDim_data[3];
  double d;
  int mGEn;
  int partialTrueCount;
  int trueCount;
  signed char d_data[3];
  trueCount = 0;
  if ((-arg3 + 1.0 <= 0.0) && (arg4 - 1.0 >= 0.0)) {
    trueCount = 1;
  }
  if ((-arg3 + 1.0 <= 1.0) && (arg4 - 1.0 >= 1.0)) {
    trueCount++;
  }
  if ((-arg3 + 1.0 <= 2.0) && (arg4 - 1.0 >= 2.0)) {
    trueCount++;
  }
  partialTrueCount = 0;
  if ((-arg3 + 1.0 <= 0.0) && (arg4 - 1.0 >= 0.0)) {
    d_data[0] = 0;
    partialTrueCount = 1;
  }
  if ((-arg3 + 1.0 <= 1.0) && (arg4 - 1.0 >= 1.0)) {
    d_data[partialTrueCount] = 1;
    partialTrueCount++;
  }
  if ((-arg3 + 1.0 <= 2.0) && (arg4 - 1.0 >= 2.0)) {
    d_data[partialTrueCount] = 2;
  }
  mGEn = (arg3 >= arg4);
  len_data[0] = 0.0;
  for (partialTrueCount = 0; partialTrueCount < trueCount; partialTrueCount++) {
    d = std::fmin(arg3, arg4 - static_cast<double>(d_data[partialTrueCount]));
    minAdjustedDim_data[partialTrueCount] = d;
    len_data[partialTrueCount + 1] =
        ((len_data[partialTrueCount] + d) - 1.0) + 1.0;
  }
  partialTrueCount = static_cast<int>(len_data[trueCount]);
  aRows.set_size(partialTrueCount);
  for (int i{0}; i < partialTrueCount; i++) {
    aRows[i] = 0;
  }
  aCols.set_size(partialTrueCount);
  for (int i{0}; i < partialTrueCount; i++) {
    aCols[i] = 0;
  }
  aDat.set_size(partialTrueCount);
  for (int i{0}; i < partialTrueCount; i++) {
    aDat[i] = 0.0;
  }
  for (int k{0}; k < trueCount; k++) {
    int b_mGEn;
    boolean_T guard1{false};
    d = minAdjustedDim_data[k];
    if (std::isnan(d)) {
      idx.set_size(1, 1);
      idx[0] = rtNaN;
    } else if (d < 1.0) {
      idx.set_size(1, 0);
    } else if (std::isinf(d) && (d == 1.0)) {
      idx.set_size(1, 1);
      idx[0] = rtNaN;
    } else {
      partialTrueCount = static_cast<int>(d - 1.0);
      idx.set_size(1, static_cast<int>(d - 1.0) + 1);
      for (int i{0}; i <= partialTrueCount; i++) {
        idx[i] = static_cast<double>(i) + 1.0;
      }
    }
    b_i.set_size(idx.size(1));
    partialTrueCount = idx.size(1);
    for (int i{0}; i < partialTrueCount; i++) {
      b_i[i] = idx[i];
    }
    d = len_data[k];
    guard1 = false;
    if (std::isnan(d + 1.0)) {
      guard1 = true;
    } else {
      double d1;
      d1 = len_data[k + 1];
      if (std::isnan(d1)) {
        guard1 = true;
      } else if (d1 < d + 1.0) {
        idx.set_size(1, 0);
      } else if ((std::isinf(d + 1.0) || std::isinf(d1)) && (d + 1.0 == d1)) {
        idx.set_size(1, 1);
        idx[0] = rtNaN;
      } else if (std::floor(d + 1.0) == d + 1.0) {
        partialTrueCount = static_cast<int>(d1 - (d + 1.0));
        idx.set_size(1, partialTrueCount + 1);
        for (int i{0}; i <= partialTrueCount; i++) {
          idx[i] = (len_data[k] + 1.0) + static_cast<double>(i);
        }
      } else {
        eml_float_colon(d + 1.0, d1, idx);
      }
    }
    if (guard1) {
      idx.set_size(1, 1);
      idx[0] = rtNaN;
    }
    r.set_size(1, idx.size(1));
    partialTrueCount = idx.size(1);
    for (int i{0}; i < partialTrueCount; i++) {
      r[i] = static_cast<int>(idx[i]);
    }
    partialTrueCount = r.size(1);
    for (int i{0}; i < partialTrueCount; i++) {
      aRows[r[i] - 1] = static_cast<int>(b_i[i]);
    }
    partialTrueCount = r.size(1);
    for (int i{0}; i < partialTrueCount; i++) {
      aCols[r[i] - 1] =
          static_cast<int>(b_i[i] + static_cast<double>(d_data[k]));
    }
    b_mGEn = mGEn * d_data[k];
    partialTrueCount = r.size(1);
    for (int i{0}; i < partialTrueCount; i++) {
      aDat[r[i] - 1] =
          arg1[(static_cast<int>(b_i[i] + static_cast<double>(b_mGEn)) +
                arg1.size(0) * k) -
               1];
    }
  }
  b_sparse(aRows, aCols, aDat, arg3, arg4, res1);
}

//
// Arguments    : const ::coder::array<double, 2U> &arg1
//                const ::coder::array<double, 2U> &arg2
//                double arg3
//                double arg4
//                sparse *res1
// Return Type  : void
//
void spdiags(const ::coder::array<double, 2U> &arg1,
             const ::coder::array<double, 2U> &arg2, double arg3, double arg4,
             sparse *res1)
{
  array<double, 2U> idx;
  array<double, 1U> aDat;
  array<double, 1U> c_i;
  array<double, 1U> d;
  array<double, 1U> len;
  array<double, 1U> maxNegD;
  array<double, 1U> minAdjustedDim;
  array<int, 2U> r2;
  array<int, 1U> aCols;
  array<int, 1U> aRows;
  array<boolean_T, 1U> r;
  array<boolean_T, 1U> r1;
  double b_mGEn;
  int i;
  int loop_ub;
  int mGEn;
  r.set_size(arg2.size(1));
  loop_ub = arg2.size(1);
  for (i = 0; i < loop_ub; i++) {
    r[i] = (arg2[i] >= -arg3 + 1.0);
  }
  r1.set_size(arg2.size(1));
  loop_ub = arg2.size(1);
  for (i = 0; i < loop_ub; i++) {
    r1[i] = (arg2[i] <= arg4 - 1.0);
  }
  mGEn = r.size(0) - 1;
  loop_ub = 0;
  for (int b_i{0}; b_i <= mGEn; b_i++) {
    if (r[b_i] && r1[b_i]) {
      loop_ub++;
    }
  }
  d.set_size(loop_ub);
  loop_ub = 0;
  for (int b_i{0}; b_i <= mGEn; b_i++) {
    if (r[b_i] && r1[b_i]) {
      d[loop_ub] = arg2[b_i];
      loop_ub++;
    }
  }
  mGEn = (arg3 >= arg4);
  maxNegD.set_size(d.size(0));
  minAdjustedDim.set_size(d.size(0));
  len.set_size(d.size(0) + 1);
  len[0] = 0.0;
  i = d.size(0);
  for (int b_i{0}; b_i < i; b_i++) {
    double b_d;
    b_mGEn = std::fmax(1.0, 1.0 - d[b_i]);
    maxNegD[b_i] = b_mGEn;
    b_d = std::fmin(arg3, arg4 - d[b_i]);
    minAdjustedDim[b_i] = b_d;
    len[b_i + 1] = ((len[b_i] + b_d) - b_mGEn) + 1.0;
  }
  aRows.set_size(static_cast<int>(len[d.size(0)]));
  loop_ub = static_cast<int>(len[d.size(0)]);
  for (i = 0; i < loop_ub; i++) {
    aRows[i] = 0;
  }
  aCols.set_size(static_cast<int>(len[d.size(0)]));
  loop_ub = static_cast<int>(len[d.size(0)]);
  for (i = 0; i < loop_ub; i++) {
    aCols[i] = 0;
  }
  aDat.set_size(static_cast<int>(len[d.size(0)]));
  loop_ub = static_cast<int>(len[d.size(0)]);
  for (i = 0; i < loop_ub; i++) {
    aDat[i] = 0.0;
  }
  i = d.size(0);
  for (int b_i{0}; b_i < i; b_i++) {
    boolean_T guard1{false};
    if (std::isnan(minAdjustedDim[b_i])) {
      idx.set_size(1, 1);
      idx[0] = rtNaN;
    } else if (minAdjustedDim[b_i] < maxNegD[b_i]) {
      idx.set_size(1, 0);
    } else if ((std::isinf(maxNegD[b_i]) || std::isinf(minAdjustedDim[b_i])) &&
               (maxNegD[b_i] == minAdjustedDim[b_i])) {
      idx.set_size(1, 1);
      idx[0] = rtNaN;
    } else if (std::floor(maxNegD[b_i]) == maxNegD[b_i]) {
      loop_ub = static_cast<int>(minAdjustedDim[b_i] - maxNegD[b_i]);
      idx.set_size(1, loop_ub + 1);
      for (int i1{0}; i1 <= loop_ub; i1++) {
        idx[i1] = maxNegD[b_i] + static_cast<double>(i1);
      }
    } else {
      eml_float_colon(maxNegD[b_i], minAdjustedDim[b_i], idx);
    }
    c_i.set_size(idx.size(1));
    loop_ub = idx.size(1);
    for (int i1{0}; i1 < loop_ub; i1++) {
      c_i[i1] = idx[i1];
    }
    guard1 = false;
    if (std::isnan(len[b_i] + 1.0)) {
      guard1 = true;
    } else {
      b_mGEn = len[b_i + 1];
      if (std::isnan(b_mGEn)) {
        guard1 = true;
      } else if (b_mGEn < len[b_i] + 1.0) {
        idx.set_size(1, 0);
      } else if ((std::isinf(len[b_i] + 1.0) || std::isinf(b_mGEn)) &&
                 (len[b_i] + 1.0 == b_mGEn)) {
        idx.set_size(1, 1);
        idx[0] = rtNaN;
      } else if (std::floor(len[b_i] + 1.0) == len[b_i] + 1.0) {
        loop_ub = static_cast<int>(b_mGEn - (len[b_i] + 1.0));
        idx.set_size(1, loop_ub + 1);
        for (int i1{0}; i1 <= loop_ub; i1++) {
          idx[i1] = (len[b_i] + 1.0) + static_cast<double>(i1);
        }
      } else {
        eml_float_colon(len[b_i] + 1.0, b_mGEn, idx);
      }
    }
    if (guard1) {
      idx.set_size(1, 1);
      idx[0] = rtNaN;
    }
    r2.set_size(1, idx.size(1));
    loop_ub = idx.size(1);
    for (int i1{0}; i1 < loop_ub; i1++) {
      r2[i1] = static_cast<int>(idx[i1]);
    }
    loop_ub = r2.size(1);
    for (int i1{0}; i1 < loop_ub; i1++) {
      aRows[r2[i1] - 1] = static_cast<int>(c_i[i1]);
    }
    loop_ub = r2.size(1);
    for (int i1{0}; i1 < loop_ub; i1++) {
      aCols[r2[i1] - 1] = static_cast<int>(c_i[i1] + d[b_i]);
    }
    b_mGEn = static_cast<double>(mGEn) * d[b_i];
    loop_ub = r2.size(1);
    for (int i1{0}; i1 < loop_ub; i1++) {
      aDat[r2[i1] - 1] =
          arg1[(static_cast<int>(c_i[i1] + b_mGEn) + arg1.size(0) * b_i) - 1];
    }
  }
  b_sparse(aRows, aCols, aDat, arg3, arg4, res1);
}

//
// Arguments    : const ::coder::array<double, 2U> &arg1
//                double arg3
//                double arg4
//                sparse *res1
// Return Type  : void
//
void spdiags(const ::coder::array<double, 2U> &arg1, double arg3, double arg4,
             sparse *res1)
{
  array<double, 2U> idx;
  array<double, 1U> aDat;
  array<double, 1U> b_i;
  array<int, 2U> r;
  array<int, 1U> aCols;
  array<int, 1U> aRows;
  double len_data[3];
  double minAdjustedDim_data[2];
  double d;
  int mGEn;
  int partialTrueCount;
  int trueCount;
  signed char d_data[2];
  trueCount = 0;
  if ((-arg3 + 1.0 <= 0.0) && (arg4 - 1.0 >= 0.0)) {
    trueCount = 1;
  }
  if ((-arg3 + 1.0 <= 1.0) && (arg4 - 1.0 >= 1.0)) {
    trueCount++;
  }
  partialTrueCount = 0;
  if ((-arg3 + 1.0 <= 0.0) && (arg4 - 1.0 >= 0.0)) {
    d_data[0] = 0;
    partialTrueCount = 1;
  }
  if ((-arg3 + 1.0 <= 1.0) && (arg4 - 1.0 >= 1.0)) {
    d_data[partialTrueCount] = 1;
  }
  mGEn = (arg3 >= arg4);
  len_data[0] = 0.0;
  for (partialTrueCount = 0; partialTrueCount < trueCount; partialTrueCount++) {
    d = std::fmin(arg3, arg4 - static_cast<double>(d_data[partialTrueCount]));
    minAdjustedDim_data[partialTrueCount] = d;
    len_data[partialTrueCount + 1] =
        ((len_data[partialTrueCount] + d) - 1.0) + 1.0;
  }
  partialTrueCount = static_cast<int>(len_data[trueCount]);
  aRows.set_size(partialTrueCount);
  for (int i{0}; i < partialTrueCount; i++) {
    aRows[i] = 0;
  }
  aCols.set_size(partialTrueCount);
  for (int i{0}; i < partialTrueCount; i++) {
    aCols[i] = 0;
  }
  aDat.set_size(partialTrueCount);
  for (int i{0}; i < partialTrueCount; i++) {
    aDat[i] = 0.0;
  }
  for (int k{0}; k < trueCount; k++) {
    int b_mGEn;
    boolean_T guard1{false};
    d = minAdjustedDim_data[k];
    if (std::isnan(d)) {
      idx.set_size(1, 1);
      idx[0] = rtNaN;
    } else if (d < 1.0) {
      idx.set_size(1, 0);
    } else if (std::isinf(d) && (d == 1.0)) {
      idx.set_size(1, 1);
      idx[0] = rtNaN;
    } else {
      partialTrueCount = static_cast<int>(d - 1.0);
      idx.set_size(1, static_cast<int>(d - 1.0) + 1);
      for (int i{0}; i <= partialTrueCount; i++) {
        idx[i] = static_cast<double>(i) + 1.0;
      }
    }
    b_i.set_size(idx.size(1));
    partialTrueCount = idx.size(1);
    for (int i{0}; i < partialTrueCount; i++) {
      b_i[i] = idx[i];
    }
    d = len_data[k];
    guard1 = false;
    if (std::isnan(d + 1.0)) {
      guard1 = true;
    } else {
      double d1;
      d1 = len_data[k + 1];
      if (std::isnan(d1)) {
        guard1 = true;
      } else if (d1 < d + 1.0) {
        idx.set_size(1, 0);
      } else if ((std::isinf(d + 1.0) || std::isinf(d1)) && (d + 1.0 == d1)) {
        idx.set_size(1, 1);
        idx[0] = rtNaN;
      } else if (std::floor(d + 1.0) == d + 1.0) {
        partialTrueCount = static_cast<int>(d1 - (d + 1.0));
        idx.set_size(1, partialTrueCount + 1);
        for (int i{0}; i <= partialTrueCount; i++) {
          idx[i] = (len_data[k] + 1.0) + static_cast<double>(i);
        }
      } else {
        eml_float_colon(d + 1.0, d1, idx);
      }
    }
    if (guard1) {
      idx.set_size(1, 1);
      idx[0] = rtNaN;
    }
    r.set_size(1, idx.size(1));
    partialTrueCount = idx.size(1);
    for (int i{0}; i < partialTrueCount; i++) {
      r[i] = static_cast<int>(idx[i]);
    }
    partialTrueCount = r.size(1);
    for (int i{0}; i < partialTrueCount; i++) {
      aRows[r[i] - 1] = static_cast<int>(b_i[i]);
    }
    partialTrueCount = r.size(1);
    for (int i{0}; i < partialTrueCount; i++) {
      aCols[r[i] - 1] =
          static_cast<int>(b_i[i] + static_cast<double>(d_data[k]));
    }
    b_mGEn = mGEn * d_data[k];
    partialTrueCount = r.size(1);
    for (int i{0}; i < partialTrueCount; i++) {
      aDat[r[i] - 1] =
          arg1[(static_cast<int>(b_i[i] + static_cast<double>(b_mGEn)) +
                arg1.size(0) * k) -
               1];
    }
  }
  b_sparse(aRows, aCols, aDat, arg3, arg4, res1);
}

//
// Arguments    : const ::coder::array<double, 1U> &arg1
//                double arg3
//                double arg4
//                sparse *res1
// Return Type  : void
//
void spdiags(const ::coder::array<double, 1U> &arg1, double arg3, double arg4,
             sparse *res1)
{
  array<double, 2U> idx;
  array<double, 2U> y;
  array<double, 1U> aDat;
  array<int, 2U> r;
  array<int, 1U> aCols;
  array<int, 1U> aRows;
  array<int, 1U> aRows_tmp;
  double len[2];
  double minAdjustedDim_data;
  int b_loop_ub;
  int c_loop_ub;
  int loop_ub;
  int trueCount;
  trueCount = 0;
  if ((-arg3 + 1.0 <= 0.0) && (arg4 - 1.0 >= 0.0)) {
    trueCount = 1;
  }
  len[0] = 0.0;
  if (trueCount - 1 >= 0) {
    minAdjustedDim_data = std::fmin(arg3, arg4);
    len[1] = (minAdjustedDim_data - 1.0) + 1.0;
  }
  loop_ub = static_cast<int>(len[trueCount]);
  aRows.set_size(loop_ub);
  aCols.set_size(loop_ub);
  aDat.set_size(loop_ub);
  for (int i{0}; i < loop_ub; i++) {
    aRows[i] = 0;
    aCols[i] = 0;
    aDat[i] = 0.0;
  }
  if (trueCount - 1 >= 0) {
    if (std::isnan(minAdjustedDim_data)) {
      y.set_size(1, 1);
      y[0] = rtNaN;
    } else if (minAdjustedDim_data < 1.0) {
      y.set_size(1, 0);
    } else if (std::isinf(minAdjustedDim_data) &&
               (minAdjustedDim_data == 1.0)) {
      y.set_size(1, 1);
      y[0] = rtNaN;
    } else {
      y.set_size(1, static_cast<int>(minAdjustedDim_data - 1.0) + 1);
      loop_ub = static_cast<int>(minAdjustedDim_data - 1.0);
      for (int i{0}; i <= loop_ub; i++) {
        y[i] = static_cast<double>(i) + 1.0;
      }
    }
    if (std::isnan(len[1])) {
      idx.set_size(1, 1);
      idx[0] = rtNaN;
    } else if (len[1] < 1.0) {
      idx.set_size(1, 0);
    } else if (std::isinf(len[1]) && (len[1] == 1.0)) {
      idx.set_size(1, 1);
      idx[0] = rtNaN;
    } else {
      idx.set_size(1, static_cast<int>(len[1] - 1.0) + 1);
      loop_ub = static_cast<int>(len[1] - 1.0);
      for (int i{0}; i <= loop_ub; i++) {
        idx[i] = static_cast<double>(i) + 1.0;
      }
    }
    b_loop_ub = idx.size(1);
    c_loop_ub = y.size(1);
  }
  for (int k{0}; k < trueCount; k++) {
    r.set_size(1, idx.size(1));
    for (int i{0}; i < b_loop_ub; i++) {
      r[i] = static_cast<int>(idx[i]);
    }
    aRows_tmp.set_size(y.size(1));
    for (int i{0}; i < c_loop_ub; i++) {
      aRows_tmp[i] = static_cast<int>(y[i]);
    }
    loop_ub = r.size(1);
    for (int i{0}; i < loop_ub; i++) {
      aRows[r[i] - 1] = aRows_tmp[i];
    }
    loop_ub = r.size(1);
    for (int i{0}; i < loop_ub; i++) {
      aCols[r[i] - 1] = aRows_tmp[i];
    }
    loop_ub = r.size(1);
    for (int i{0}; i < loop_ub; i++) {
      aDat[r[i] - 1] = arg1[aRows_tmp[i] - 1];
    }
  }
  b_sparse(aRows, aCols, aDat, arg3, arg4, res1);
}

} // namespace coder

//
// File trailer for spdiags.cpp
//
// [EOF]
//
