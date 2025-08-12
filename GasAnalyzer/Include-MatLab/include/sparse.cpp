//
// File: sparse.cpp
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

// Include Files
#include "sparse.h"
#include "anonymous_function.h"
#include "cal_baseline_chongda_internal_types.h"
#include "introsort.h"
#include "rt_nonfinite.h"
#include "sparse1.h"
#include "coder_array.h"

// Function Definitions
//
// Arguments    : const ::coder::array<int, 1U> &varargin_1
//                const ::coder::array<int, 1U> &varargin_2
//                const ::coder::array<double, 1U> &varargin_3
//                double varargin_4
//                double varargin_5
//                sparse *y
// Return Type  : void
//
namespace coder {
void b_sparse(const ::coder::array<int, 1U> &varargin_1,
              const ::coder::array<int, 1U> &varargin_2,
              const ::coder::array<double, 1U> &varargin_3, double varargin_4,
              double varargin_5, sparse *y)
{
  anonymous_function b_this;
  array<int, 1U> sortedIndices;
  array<int, 1U> t;
  int nc;
  int ns;
  int ny;
  nc = varargin_2.size(0);
  ns = varargin_1.size(0);
  b_this.workspace.b.set_size(varargin_1.size(0));
  for (int k{0}; k < ns; k++) {
    b_this.workspace.b[k] = varargin_1[k];
  }
  ns = varargin_2.size(0);
  b_this.workspace.a.set_size(varargin_2.size(0));
  for (int k{0}; k < ns; k++) {
    b_this.workspace.a[k] = varargin_2[k];
  }
  sortedIndices.set_size(varargin_2.size(0));
  for (int k{0}; k < nc; k++) {
    sortedIndices[k] = k + 1;
  }
  internal::introsort(sortedIndices, b_this.workspace.a.size(0), &b_this);
  ny = b_this.workspace.a.size(0);
  t.set_size(b_this.workspace.a.size(0));
  ns = b_this.workspace.a.size(0);
  for (int k{0}; k < ns; k++) {
    t[k] = b_this.workspace.a[k];
  }
  for (int k{0}; k < ny; k++) {
    b_this.workspace.a[k] = t[sortedIndices[k] - 1];
  }
  ny = b_this.workspace.b.size(0);
  t.set_size(b_this.workspace.b.size(0));
  ns = b_this.workspace.b.size(0);
  for (int k{0}; k < ns; k++) {
    t[k] = b_this.workspace.b[k];
  }
  for (int k{0}; k < ny; k++) {
    b_this.workspace.b[k] = t[sortedIndices[k] - 1];
  }
  y->m = static_cast<int>(varargin_4);
  ny = static_cast<int>(varargin_5);
  y->n = static_cast<int>(varargin_5);
  ns = varargin_2.size(0);
  if (ns < 1) {
    ns = 1;
  }
  y->d.set_size(ns);
  y->colidx.set_size(static_cast<int>(varargin_5) + 1);
  y->colidx[0] = 1;
  y->rowidx.set_size(ns);
  for (int k{0}; k < ns; k++) {
    y->d[k] = 0.0;
    y->rowidx[k] = 0;
  }
  ns = 0;
  for (int k{0}; k < ny; k++) {
    while ((ns + 1 <= nc) && (b_this.workspace.a[ns] == k + 1)) {
      y->rowidx[ns] = b_this.workspace.b[ns];
      ns++;
    }
    y->colidx[k + 1] = ns + 1;
  }
  for (int k{0}; k < nc; k++) {
    y->d[k] = varargin_3[sortedIndices[k] - 1];
  }
  y->fillIn();
}

} // namespace coder

//
// File trailer for sparse.cpp
//
// [EOF]
//
