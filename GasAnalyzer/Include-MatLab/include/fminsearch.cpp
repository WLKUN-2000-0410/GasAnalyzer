//
// File: fminsearch.cpp
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

// Include Files
#include "fminsearch.h"
#include "anonymous_function.h"
#include "cal_baseline_chongda_internal_types.h"
#include "peakfit1.h"
#include "rt_nonfinite.h"
#include "sortIdx.h"
#include "coder_array.h"
#include <cmath>

// Function Definitions
//
// Arguments    : const b_anonymous_function *funfcn
//                double x_data[]
// Return Type  : void
//
namespace coder {
void fminsearch(const b_anonymous_function *funfcn, double x_data[])
{
  double v_data[6];
  double fv_data[3];
  double xe_data[2];
  double xr_data[2];
  double cfv;
  double maxv;
  int idx_data[3];
  int idx_size[2];
  int b_exponent;
  int c_exponent;
  int colIdx;
  int exponent;
  int firstCol;
  int fun_evals;
  int itercount;
  int lastCol;
  boolean_T exitg1;
  cfv = peakfit1_anonFcn1(funfcn->workspace.xx, funfcn->workspace.yy, x_data);
  fv_data[0] = cfv;
  maxv = x_data[0];
  cfv = x_data[1];
  for (lastCol = 0; lastCol < 3; lastCol++) {
    firstCol = lastCol << 1;
    v_data[firstCol] = maxv;
    v_data[firstCol + 1] = cfv;
  }
  maxv = x_data[0];
  if (maxv != 0.0) {
    v_data[2] = 1.05 * maxv;
  } else {
    v_data[2] = 0.00025;
  }
  xr_data[0] = v_data[2];
  xr_data[1] = v_data[3];
  fv_data[1] =
      peakfit1_anonFcn1(funfcn->workspace.xx, funfcn->workspace.yy, xr_data);
  maxv = x_data[1];
  if (maxv != 0.0) {
    v_data[5] = 1.05 * maxv;
  } else {
    v_data[5] = 0.00025;
  }
  xr_data[0] = v_data[4];
  xr_data[1] = v_data[5];
  fv_data[2] =
      peakfit1_anonFcn1(funfcn->workspace.xx, funfcn->workspace.yy, xr_data);
  internal::sortIdx(fv_data, idx_data, idx_size);
  itercount = 1;
  fun_evals = 3;
  lastCol = (idx_data[2] - 1) << 1;
  firstCol = (idx_data[0] - 1) << 1;
  exitg1 = false;
  while ((!exitg1) && ((fun_evals < 1000) && (itercount < 400))) {
    double b_cfv_tmp_tmp;
    double c_cfv_tmp_tmp;
    double cfv_tmp_tmp;
    double maxfv;
    boolean_T p;
    maxfv = 0.0;
    cfv_tmp_tmp = fv_data[idx_data[0] - 1];
    b_cfv_tmp_tmp = fv_data[idx_data[1] - 1];
    cfv = std::abs(cfv_tmp_tmp - b_cfv_tmp_tmp);
    if (cfv > 0.0) {
      maxfv = cfv;
    }
    c_cfv_tmp_tmp = fv_data[idx_data[2] - 1];
    cfv = std::abs(cfv_tmp_tmp - c_cfv_tmp_tmp);
    if (cfv > maxfv) {
      maxfv = cfv;
    }
    cfv = std::abs(cfv_tmp_tmp);
    if (std::isinf(cfv) || std::isnan(cfv)) {
      cfv = rtNaN;
    } else if (cfv < 4.4501477170144028E-308) {
      cfv = 4.94065645841247E-324;
    } else {
      std::frexp(cfv, &exponent);
      cfv = std::ldexp(1.0, exponent - 53);
    }
    cfv *= 10.0;
    if (std::isnan(cfv)) {
      cfv = rtNaN;
    } else if (cfv < 4.4501477170144028E-308) {
      cfv = 4.94065645841247E-324;
    } else {
      std::frexp(cfv, &b_exponent);
      cfv = std::ldexp(1.0, b_exponent - 53);
    }
    if (maxfv > std::fmax(0.0001, 10.0 * cfv)) {
      p = false;
    } else {
      int b_firstCol;
      maxv = 0.0;
      b_firstCol = ((idx_data[0] - 1) << 1) + 1;
      colIdx = (idx_data[1] - 1) << 1;
      maxfv = v_data[b_firstCol - 1];
      cfv = std::abs(maxfv - v_data[colIdx]);
      if (cfv > 0.0) {
        maxv = cfv;
      }
      cfv = std::abs(v_data[b_firstCol] - v_data[colIdx + 1]);
      if (cfv > maxv) {
        maxv = cfv;
      }
      colIdx = (idx_data[2] - 1) << 1;
      cfv = std::abs(maxfv - v_data[colIdx]);
      if (cfv > maxv) {
        maxv = cfv;
      }
      cfv = std::abs(v_data[b_firstCol] - v_data[colIdx + 1]);
      if (cfv > maxv) {
        maxv = cfv;
      }
      if (v_data[b_firstCol] > maxfv) {
        maxfv = v_data[b_firstCol];
      }
      cfv = std::abs(maxfv);
      if (std::isinf(cfv) || std::isnan(cfv)) {
        cfv = rtNaN;
      } else if (cfv < 4.4501477170144028E-308) {
        cfv = 4.94065645841247E-324;
      } else {
        std::frexp(cfv, &c_exponent);
        cfv = std::ldexp(1.0, c_exponent - 53);
      }
      p = (maxv <= std::fmax(1.0E-7, 10.0 * cfv));
    }
    if (!p) {
      double fxr;
      boolean_T guard1{false};
      boolean_T guard2{false};
      colIdx = (idx_data[1] - 1) << 1;
      maxv = (v_data[firstCol] + v_data[colIdx]) / 2.0;
      cfv = maxv;
      xr_data[0] = 2.0 * maxv - v_data[lastCol];
      maxv = (v_data[firstCol + 1] + v_data[colIdx + 1]) / 2.0;
      maxfv = v_data[lastCol + 1];
      xr_data[1] = 2.0 * maxv - maxfv;
      fxr = peakfit1_anonFcn1(funfcn->workspace.xx, funfcn->workspace.yy,
                              xr_data);
      fun_evals++;
      guard1 = false;
      guard2 = false;
      if (fxr < cfv_tmp_tmp) {
        xe_data[0] = 3.0 * cfv - 2.0 * v_data[lastCol];
        xe_data[1] = 3.0 * maxv - 2.0 * maxfv;
        cfv = peakfit1_anonFcn1(funfcn->workspace.xx, funfcn->workspace.yy,
                                xe_data);
        fun_evals++;
        if (cfv < fxr) {
          v_data[lastCol] = xe_data[0];
          v_data[lastCol + 1] = xe_data[1];
          fv_data[idx_data[2] - 1] = cfv;
        } else {
          v_data[lastCol] = xr_data[0];
          v_data[lastCol + 1] = xr_data[1];
          fv_data[idx_data[2] - 1] = fxr;
        }
        guard1 = true;
      } else if (fxr < b_cfv_tmp_tmp) {
        v_data[lastCol] = xr_data[0];
        v_data[lastCol + 1] = xr_data[1];
        fv_data[idx_data[2] - 1] = fxr;
        guard1 = true;
      } else if (fxr < c_cfv_tmp_tmp) {
        x_data[0] = 1.5 * cfv - 0.5 * v_data[lastCol];
        x_data[1] = 1.5 * maxv - 0.5 * v_data[lastCol + 1];
        cfv = peakfit1_anonFcn1(funfcn->workspace.xx, funfcn->workspace.yy,
                                x_data);
        fun_evals++;
        if (cfv <= fxr) {
          v_data[lastCol] = x_data[0];
          v_data[lastCol + 1] = x_data[1];
          fv_data[idx_data[2] - 1] = cfv;
          guard1 = true;
        } else {
          guard2 = true;
        }
      } else {
        x_data[0] = 0.5 * cfv + 0.5 * v_data[lastCol];
        x_data[1] = 0.5 * maxv + 0.5 * maxfv;
        cfv = peakfit1_anonFcn1(funfcn->workspace.xx, funfcn->workspace.yy,
                                x_data);
        fun_evals++;
        if (cfv < c_cfv_tmp_tmp) {
          v_data[lastCol] = x_data[0];
          v_data[lastCol + 1] = x_data[1];
          fv_data[idx_data[2] - 1] = cfv;
          guard1 = true;
        } else {
          guard2 = true;
        }
      }
      if (guard2) {
        double fvt_data[3];
        int idxb_data[3];
        colIdx = ((idx_data[1] - 1) << 1) - 1;
        v_data[colIdx + 1] =
            v_data[firstCol] + 0.5 * (v_data[colIdx + 1] - v_data[firstCol]);
        x_data[0] = v_data[colIdx + 1];
        v_data[colIdx + 2] = v_data[firstCol + 1] +
                             0.5 * (v_data[colIdx + 2] - v_data[firstCol + 1]);
        x_data[1] = v_data[colIdx + 2];
        fv_data[idx_data[1] - 1] = peakfit1_anonFcn1(
            funfcn->workspace.xx, funfcn->workspace.yy, x_data);
        colIdx = ((idx_data[2] - 1) << 1) - 1;
        v_data[colIdx + 1] =
            v_data[firstCol] + 0.5 * (v_data[colIdx + 1] - v_data[firstCol]);
        x_data[0] = v_data[colIdx + 1];
        v_data[colIdx + 2] = v_data[firstCol + 1] +
                             0.5 * (v_data[colIdx + 2] - v_data[firstCol + 1]);
        x_data[1] = v_data[colIdx + 2];
        fv_data[idx_data[2] - 1] = peakfit1_anonFcn1(
            funfcn->workspace.xx, funfcn->workspace.yy, x_data);
        fun_evals += 2;
        fvt_data[0] = fv_data[idx_data[0] - 1];
        idxb_data[0] = idx_data[0];
        fvt_data[1] = fv_data[idx_data[1] - 1];
        idxb_data[1] = idx_data[1];
        fvt_data[2] = fv_data[idx_data[2] - 1];
        idxb_data[2] = idx_data[2];
        internal::sortIdx(fvt_data, idx_data, idx_size);
        idx_data[0] = idxb_data[idx_data[0] - 1];
        idx_data[1] = idxb_data[idx_data[1] - 1];
        idx_data[2] = idxb_data[idx_data[2] - 1];
      }
      if (guard1) {
        firstCol = idx_data[2];
        if (fv_data[idx_data[2] - 1] < fv_data[idx_data[1] - 1]) {
          idx_data[2] = idx_data[1];
          idx_data[1] = firstCol;
        }
        firstCol = idx_data[1];
        if (fv_data[idx_data[1] - 1] < fv_data[idx_data[0] - 1]) {
          idx_data[1] = idx_data[0];
          idx_data[0] = firstCol;
        }
      }
      itercount++;
      lastCol = (idx_data[2] - 1) << 1;
      firstCol = (idx_data[0] - 1) << 1;
    } else {
      exitg1 = true;
    }
  }
  colIdx = (idx_data[0] - 1) << 1;
  x_data[0] = v_data[colIdx];
  x_data[1] = v_data[colIdx + 1];
}

} // namespace coder

//
// File trailer for fminsearch.cpp
//
// [EOF]
//
