//
// File: polyfit.cpp
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

// Include Files
#include "polyfit.h"
#include "blockedSummation.h"
#include "qrsolve.h"
#include "rt_nonfinite.h"
#include "xnrm2.h"
#include "coder_array.h"
#include <cmath>

// Function Definitions
//
// Arguments    : ::coder::array<double, 2U> &x
//                const ::coder::array<double, 2U> &y
//                double p[3]
//                double S_R_data[]
//                int S_R_size[2]
//                double *S_df
//                double *S_normr
//                double mu[2]
// Return Type  : void
//
namespace coder {
void polyfit(::coder::array<double, 2U> &x, const ::coder::array<double, 2U> &y,
             double p[3], double S_R_data[], int S_R_size[2], double *S_df,
             double *S_normr, double mu[2])
{
  array<double, 2U> V;
  array<double, 1U> absdiff;
  array<double, 1U> b_x;
  double b_y;
  double bsum;
  int firstBlockLength;
  int lastBlockLength;
  int nblocks;
  int xblockoffset;
  if (x.size(1) <= 1024) {
    firstBlockLength = x.size(1);
    lastBlockLength = 0;
    nblocks = 1;
  } else {
    firstBlockLength = 1024;
    nblocks = static_cast<int>(static_cast<unsigned int>(x.size(1)) >> 10);
    lastBlockLength = x.size(1) - (nblocks << 10);
    if (lastBlockLength > 0) {
      nblocks++;
    } else {
      lastBlockLength = 1024;
    }
  }
  b_y = x[0];
  for (int k{2}; k <= firstBlockLength; k++) {
    b_y += x[k - 1];
  }
  for (int ib{2}; ib <= nblocks; ib++) {
    xblockoffset = (ib - 1) << 10;
    bsum = x[xblockoffset];
    if (ib == nblocks) {
      firstBlockLength = lastBlockLength;
    } else {
      firstBlockLength = 1024;
    }
    for (int k{2}; k <= firstBlockLength; k++) {
      bsum += x[(xblockoffset + k) - 1];
    }
    b_y += bsum;
  }
  xblockoffset = x.size(1);
  firstBlockLength = x.size(1);
  b_x = x.reshape(firstBlockLength);
  bsum = blockedSummation(b_x, x.size(1)) / static_cast<double>(x.size(1));
  absdiff.set_size(x.size(1));
  for (int k{0}; k < xblockoffset; k++) {
    absdiff[k] = std::abs(x[k] - bsum);
  }
  mu[0] = b_y / static_cast<double>(x.size(1));
  mu[1] = internal::blas::xnrm2(x.size(1), absdiff) /
          std::sqrt(static_cast<double>(x.size(1)) - 1.0);
  x.set_size(1, x.size(1));
  firstBlockLength = x.size(1) - 1;
  for (xblockoffset = 0; xblockoffset <= firstBlockLength; xblockoffset++) {
    x[xblockoffset] = (x[xblockoffset] - mu[0]) / mu[1];
  }
  V.set_size(x.size(1), 3);
  xblockoffset = x.size(1);
  for (int k{0}; k < xblockoffset; k++) {
    V[k + V.size(0) * 2] = 1.0;
  }
  xblockoffset = x.size(1);
  for (int k{0}; k < xblockoffset; k++) {
    V[k + V.size(0)] = x[k];
  }
  xblockoffset = x.size(1);
  for (int k{0}; k < xblockoffset; k++) {
    V[k] = x[k] * V[k + V.size(0)];
  }
  firstBlockLength = y.size(1);
  b_x = y.reshape(firstBlockLength);
  internal::qrsolve(V, b_x, p, &firstBlockLength, S_R_data, S_R_size);
  firstBlockLength = V.size(0);
  absdiff.set_size(V.size(0));
  for (xblockoffset = 0; xblockoffset < firstBlockLength; xblockoffset++) {
    absdiff[xblockoffset] =
        (V[xblockoffset] * p[0] + V[V.size(0) + xblockoffset] * p[1]) +
        V[(V.size(0) << 1) + xblockoffset] * p[2];
  }
  firstBlockLength = y.size(1);
  absdiff.set_size(y.size(1));
  for (xblockoffset = 0; xblockoffset < firstBlockLength; xblockoffset++) {
    absdiff[xblockoffset] = y[xblockoffset] - absdiff[xblockoffset];
  }
  *S_df = static_cast<double>(y.size(1)) - 3.0;
  if (absdiff.size(0) == 0) {
    *S_normr = 0.0;
  } else {
    *S_normr = internal::blas::xnrm2(absdiff.size(0), absdiff);
  }
}

} // namespace coder

//
// File trailer for polyfit.cpp
//
// [EOF]
//
