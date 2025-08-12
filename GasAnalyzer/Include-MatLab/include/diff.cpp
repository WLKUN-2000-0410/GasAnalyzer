//
// File: diff.cpp
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

// Include Files
#include "diff.h"
#include "rt_nonfinite.h"
#include "coder_array.h"

// Function Definitions
//
// Arguments    : const ::coder::array<double, 1U> &x
//                ::coder::array<double, 1U> &y
// Return Type  : void
//
namespace coder {
void diff(const ::coder::array<double, 1U> &x, ::coder::array<double, 1U> &y)
{
  int dimSize;
  dimSize = x.size(0);
  if (x.size(0) == 0) {
    y.set_size(0);
  } else {
    int orderForDim;
    orderForDim = x.size(0) - 1;
    if (orderForDim > 2) {
      orderForDim = 2;
    }
    if (orderForDim < 1) {
      y.set_size(0);
    } else {
      double work_data[2];
      y.set_size(x.size(0) - orderForDim);
      if (x.size(0) - orderForDim != 0) {
        double tmp2;
        int i;
        int ixLead;
        ixLead = 1;
        work_data[0] = x[0];
        if (orderForDim >= 2) {
          tmp2 = work_data[0];
          work_data[0] = x[1];
          work_data[1] = x[1] - tmp2;
          ixLead = 2;
        }
        i = orderForDim + 1;
        for (int m{i}; m <= dimSize; m++) {
          double tmp1;
          tmp1 = x[((ixLead + m) - orderForDim) - 1];
          for (int k{0}; k < orderForDim; k++) {
            tmp2 = work_data[k];
            work_data[k] = tmp1;
            tmp1 -= tmp2;
          }
          y[(m - orderForDim) - 1] = tmp1;
        }
      }
    }
  }
}

} // namespace coder

//
// File trailer for diff.cpp
//
// [EOF]
//
