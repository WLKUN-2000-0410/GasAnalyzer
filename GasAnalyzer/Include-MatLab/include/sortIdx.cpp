//
// File: sortIdx.cpp
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

// Include Files
#include "sortIdx.h"
#include "rt_nonfinite.h"
#include <cmath>

// Function Definitions
//
// Arguments    : const double x_data[]
//                int idx_data[]
//                int idx_size[2]
// Return Type  : void
//
namespace coder {
namespace internal {
void sortIdx(const double x_data[], int idx_data[], int idx_size[2])
{
  int j;
  int qEnd;
  signed char iwork_data[3];
  idx_size[0] = 1;
  idx_size[1] = 3;
  if ((x_data[0] <= x_data[1]) || std::isnan(x_data[1])) {
    idx_data[0] = 1;
    idx_data[1] = 2;
  } else {
    idx_data[0] = 2;
    idx_data[1] = 1;
  }
  idx_data[2] = 3;
  j = 0;
  for (int pEnd{3}; pEnd < 4; pEnd = qEnd + 2) {
    int k;
    int kEnd;
    int p;
    int q;
    p = j;
    q = pEnd - 1;
    qEnd = j + 5;
    if (j + 5 > 4) {
      qEnd = 4;
    }
    k = 0;
    kEnd = (qEnd - j) - 1;
    while (k + 1 <= kEnd) {
      double d;
      d = x_data[idx_data[q] - 1];
      if ((x_data[idx_data[p] - 1] <= d) || std::isnan(d)) {
        iwork_data[k] = static_cast<signed char>(idx_data[p]);
        p++;
        if (p + 1 == pEnd) {
          while (q + 1 < qEnd) {
            k++;
            iwork_data[k] = static_cast<signed char>(idx_data[q]);
            q++;
          }
        }
      } else {
        iwork_data[k] = static_cast<signed char>(idx_data[q]);
        q++;
        if (q + 1 == qEnd) {
          while (p + 1 < pEnd) {
            k++;
            iwork_data[k] = static_cast<signed char>(idx_data[p]);
            p++;
          }
        }
      }
      k++;
    }
    for (k = 0; k < kEnd; k++) {
      idx_data[j + k] = iwork_data[k];
    }
    j = qEnd - 1;
  }
}

} // namespace internal
} // namespace coder

//
// File trailer for sortIdx.cpp
//
// [EOF]
//
