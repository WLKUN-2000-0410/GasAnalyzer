//
// File: peakfit2.cpp
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

// Include Files
#include "peakfit2.h"
#include "cal_baseline_chongda_data.h"
#include "cal_baseline_chongda_initialize.h"
#include "find.h"
#include "linspace.h"
#include "minOrMax.h"
#include "mldivide.h"
#include "polyfit.h"
#include "rt_nonfinite.h"
#include "coder_array.h"
#include <cmath>

// Function Definitions
//
// 封装findpeaksG函数，达到和matlab自带的peakfit函数相同的效果
//
// Arguments    : const coder::array<double, 2U> &data
//                double center
//                double window
//                double fitresults[5]
// Return Type  : void
//
void peakfit2(const coder::array<double, 2U> &data, double center,
              double window, double fitresults[5])
{
  coder::array<double, 2U> P;
  coder::array<double, 2U> b_P;
  coder::array<double, 2U> b_xx;
  coder::array<double, 2U> c_P;
  coder::array<double, 2U> logyyy;
  coder::array<double, 2U> yy;
  coder::array<double, 1U> dif;
  coder::array<double, 1U> n1;
  coder::array<double, 1U> n2;
  coder::array<double, 1U> xx;
  coder::array<double, 1U> y;
  coder::array<int, 1U> r;
  coder::array<boolean_T, 1U> b_dif;
  double b_AA[600];
  double b_xxx[600];
  double c[600];
  double expl_temp_data[9];
  double AmpThreshold;
  double MeasuredWidth;
  double d;
  double d1;
  double maxy;
  double peak;
  int b_loop_ub;
  int i;
  int i1;
  int i2;
  int idx;
  int k;
  int loop_ub;
  int n;
  int nx;
  if (!isInitialized_cal_baseline_chongda) {
    cal_baseline_chongda_initialize();
  }
  y.set_size(data.size(0));
  loop_ub = data.size(0);
  for (i = 0; i < loop_ub; i++) {
    y[i] = data[i + data.size(0)];
  }
  MeasuredWidth = center - window / 2.0;
  //  Returns the index and the value of the element of vector x that is closest
  //  to val If more than one element is equally close, returns vectors of
  //  indicies and values Tom O'Haver (toh@umd.edu) October 2006 Examples: If
  //  x=[1 2 4 3 5 9 6 4 5 3 1], then val2ind(x,6)=7 and val2ind(x,5.1)=[5 9]
  //  [indices values]=val2ind(x,3.3) returns indices = [4 10] and values = [3
  //  3]
  n2.set_size(data.size(0));
  loop_ub = data.size(0);
  for (i = 0; i < loop_ub; i++) {
    n2[i] = data[i] - MeasuredWidth;
  }
  nx = n2.size(0);
  dif.set_size(n2.size(0));
  for (k = 0; k < nx; k++) {
    dif[k] = std::abs(n2[k]);
  }
  MeasuredWidth = coder::internal::minimum(dif);
  b_dif.set_size(dif.size(0));
  loop_ub = dif.size(0);
  for (i = 0; i < loop_ub; i++) {
    b_dif[i] = (dif[i] - MeasuredWidth == 0.0);
  }
  coder::b_eml_find(b_dif, r);
  n1.set_size(r.size(0));
  loop_ub = r.size(0);
  for (i = 0; i < loop_ub; i++) {
    n1[i] = r[i];
  }
  MeasuredWidth = center + window / 2.0;
  //  Returns the index and the value of the element of vector x that is closest
  //  to val If more than one element is equally close, returns vectors of
  //  indicies and values Tom O'Haver (toh@umd.edu) October 2006 Examples: If
  //  x=[1 2 4 3 5 9 6 4 5 3 1], then val2ind(x,6)=7 and val2ind(x,5.1)=[5 9]
  //  [indices values]=val2ind(x,3.3) returns indices = [4 10] and values = [3
  //  3]
  n2.set_size(data.size(0));
  loop_ub = data.size(0);
  for (i = 0; i < loop_ub; i++) {
    n2[i] = data[i] - MeasuredWidth;
  }
  nx = n2.size(0);
  dif.set_size(n2.size(0));
  for (k = 0; k < nx; k++) {
    dif[k] = std::abs(n2[k]);
  }
  MeasuredWidth = coder::internal::minimum(dif);
  b_dif.set_size(dif.size(0));
  loop_ub = dif.size(0);
  for (i = 0; i < loop_ub; i++) {
    b_dif[i] = (dif[i] - MeasuredWidth == 0.0);
  }
  coder::b_eml_find(b_dif, r);
  n2.set_size(r.size(0));
  loop_ub = r.size(0);
  for (i = 0; i < loop_ub; i++) {
    n2[i] = r[i];
  }
  if (window == 0.0) {
    n1.set_size(1);
    n1[0] = 1.0;
    n2.set_size(1);
    n2[0] = data.size(0);
  }
  if (n1[0] > n2[0]) {
    i = -1;
    i1 = 0;
  } else {
    i = static_cast<int>(n1[0]) - 2;
    i1 = static_cast<int>(n2[0]);
  }
  i1 -= i;
  loop_ub = i1 - 1;
  xx.set_size(i1 - 1);
  for (i2 = 0; i2 < loop_ub; i2++) {
    xx[i2] = data[(i + i2) + 1];
  }
  if (n1[0] > n2[0]) {
    i2 = -1;
    idx = -1;
  } else {
    i2 = static_cast<int>(n1[0]) - 2;
    idx = static_cast<int>(n2[0]) - 1;
  }
  b_loop_ub = idx - i2;
  n1.set_size(b_loop_ub);
  //  function
  //  P=findpeaksG(x,y,SlopeThreshold,AmpThreshold,peakwidth,smoothwidth,peakgroup,smoothtype)
  //  高斯峰型拟合,寻峰函数用来在x,y的信号中定位峰并计算峰的相关信息,
  //  输入x,y为数据的x轴单位数据，y轴信号数据，
  //  SlopeThreshold控制寻峰的敏感度，数值大会忽略很小的峰，默认设置为0.0001
  //  AmpThreshold控制寻峰的强度阈值，只有在强度阈值以上的峰才会被寻到，默认设置为0.7*max（y），一般改变0.7这个系数来控制
  //  peakwidth
  //  控制寻峰的峰宽阈值，只有在峰宽阈值以上的才会被寻到，默认为0，宽度以x轴单位为准，
  //  smoothwidth,smoothtype这2个参数控制匀滑效果，默认设置为7，3,
  //  smoothwidth建议取奇数3~31，smoothtype只能取1，2，3
  //  peakgroup建议取取奇数3~31，默认设置为7
  //  返回值(P) 为N*7的矩阵，N为寻到的峰的个数，每列的数值从左到右依次为
  //  峰序号，峰位，峰高，半高全宽，峰面积，峰的起始位置，峰的结束位置
  //  Mason Lei updated the function on Dec,20th 2021.
  //  First derivative of vector using 2-point central difference.
  //   T. C. O'Haver, 1988.
  dif.set_size(b_loop_ub);
  for (k = 0; k < b_loop_ub; k++) {
    n1[k] = data[((i2 + k) + data.size(0)) + 1];
    dif[k] = 0.0;
  }
  MeasuredWidth = coder::internal::maximum(n1);
  AmpThreshold = MeasuredWidth * 0.5;
  dif[0] = data[(i2 + data.size(0)) + 2] - data[(i2 + data.size(0)) + 1];
  dif[b_loop_ub - 1] =
      data[idx + data.size(0)] - data[(idx + data.size(0)) - 1];
  for (int j{0}; j <= b_loop_ub - 3; j++) {
    nx = i2 + j;
    dif[j + 1] =
        (data[(nx + data.size(0)) + 3] - data[(nx + data.size(0)) + 1]) / 2.0;
  }
  n = static_cast<int>(
      std::round((static_cast<double>(i1 - 2) + 1.0) / 2.0 + 1.0));
  P.set_size(0, 7);
  peak = 1.0;
  maxy = coder::internal::minimum(n1);
  if (AmpThreshold <= maxy * 1.05) {
    AmpThreshold = maxy + AmpThreshold / MeasuredWidth * (MeasuredWidth - maxy);
  }
  //  figure,
  //  plot(d)
  for (int j{0}; j <= b_loop_ub - 3; j++) {
    if (std::isnan(dif[j])) {
      d = rtNaN;
    } else if (dif[j] < 0.0) {
      d = -1.0;
    } else {
      d = (dif[j] > 0.0);
    }
    if (std::isnan(dif[j + 1])) {
      d1 = rtNaN;
    } else if (dif[j + 1] < 0.0) {
      d1 = -1.0;
    } else {
      d1 = (dif[j + 1] > 0.0);
    }
    if ((d > d1) && (dif[j] - dif[j + 1] > 0.001)) {
      //  Detects zero-crossing
      //  if slope of derivative is larger than SlopeThreshold
      d = data[((i2 + j) + data.size(0)) + 1];
      if (d > AmpThreshold) {
        double PeakX;
        double PeakY;
        double right;
        //  if height of peak is larger than AmpThreshold
        if (i1 - 1 > 2) {
          b_xx.set_size(1, i1 - 1);
          yy.set_size(1, i1 - 1);
          for (k = 0; k < loop_ub; k++) {
            //  Create sub-group of points near peak
            MeasuredWidth =
                (static_cast<double>((static_cast<unsigned int>(j) +
                                      static_cast<unsigned int>(k)) +
                                     2U) -
                 static_cast<double>(n)) +
                2.0;
            if (MeasuredWidth < 1.0) {
              MeasuredWidth = 1.0;
            }
            if (MeasuredWidth > b_loop_ub) {
              MeasuredWidth = b_loop_ub;
            }
            b_xx[k] = data[i + static_cast<int>(MeasuredWidth)];
            yy[k] = data[(i2 + static_cast<int>(MeasuredWidth)) + data.size(0)];
          }
          //  Converts y-axis to a log scale, fits a parabola
          //  (quadratic) to the (x,ln(y)) data, then calculates
          //  the position, width, and height of the
          //  Gaussian from the three coefficients of the
          //  quadratic fit.  This is accurate only if the data have
          //  no baseline offset (that is, trends to zero far off the
          //  peak) and if there are no zeros or negative values in y.
          //
          //  Example 1: Simplest Gaussian data set
          //  [Height, Position, Width]=gaussfit([1 2 3],[1 2 1])
          //     returns Height = 2, Position = 2, Width = 2
          //
          //  Example 2: best fit to synthetic noisy Gaussian
          //  x=50:150;y=100.*gaussian(x,100,100)+10.*randn(size(x));
          //  [Height,Position,Width]=gaussfit(x,y)
          //    returns [Height,Position,Width] clustered around 100,100,100.
          //
          //  Example 3: plots data set as points and best-fit Gaussian as line
          //  x=[1 2 3 4 5];y=[1 2 2.5 2 1];
          //  [Height,Position,Width]=gaussfit(x,y);
          //  plot(x,y,'o',linspace(0,8),Height.*gaussian(linspace(0,8),Position,Width))
          //  Copyright (c) 2012, Thomas C. O'Haver
          //  To prevent problems from taking the log of zero or negative
          //  values, make the lowest value of y equal to 1% of the maximum
          //  value.
          //  ----------------------------------------------------------------------
          maxy = coder::internal::maximum(yy);
          idx = yy.size(1);
          for (int p{0}; p < idx; p++) {
            if (yy[p] < maxy / 100.0) {
              yy[p] = maxy / 100.0;
            }
          }
          //  for p=1:length(y),
          nx = yy.size(1);
          logyyy.set_size(1, yy.size(1));
          for (k = 0; k < nx; k++) {
            logyyy[k] = std::abs(yy[k]);
          }
          nx = logyyy.size(1);
          for (k = 0; k < nx; k++) {
            logyyy[k] = std::log(logyyy[k]);
          }
          double coef[3];
          double MU[2];
          int expl_temp_size[2];
          coder::polyfit(b_xx, logyyy, coef, expl_temp_data, expl_temp_size,
                         &MeasuredWidth, &maxy, MU);
          //  Compute peak position and height or fitted parabola
          PeakX = -(MU[1] * coef[1] / (2.0 * coef[0]) - MU[0]);
          MeasuredWidth = coef[1] / (2.0 * coef[0]);
          PeakY = std::exp(coef[2] - coef[0] * (MeasuredWidth * MeasuredWidth));
          MeasuredWidth = std::abs(MU[1] * 2.35703 /
                                   (1.4142135623730951 * std::sqrt(-coef[0])));
          //  Compute peak position and height of fitted parabola
          //  if the peak is too narrow for least-squares technique to work
          //  well, just use the max value of y in the sub-group of points near
          //  peak.
        } else {
          double c_dif[7];
          double yy_tmp[7];
          signed char ii_data[7];
          boolean_T exitg1;
          for (idx = 0; idx < 7; idx++) {
            yy_tmp[idx] = (static_cast<double>(j) + 1.0) +
                          (static_cast<double>(idx) - 3.0);
          }
          PeakY = y[i2 + static_cast<int>(yy_tmp[0])];
          if (!std::isnan(PeakY)) {
            idx = 1;
          } else {
            idx = 0;
            k = 2;
            exitg1 = false;
            while ((!exitg1) && (k <= 7)) {
              if (!std::isnan(y[i2 + static_cast<int>(yy_tmp[k - 1])])) {
                idx = k;
                exitg1 = true;
              } else {
                k++;
              }
            }
          }
          if (idx != 0) {
            PeakY = y[i2 + static_cast<int>(yy_tmp[idx - 1])];
            idx++;
            for (k = idx; k < 8; k++) {
              d1 = y[i2 + static_cast<int>(yy_tmp[k - 1])];
              if (PeakY < d1) {
                PeakY = d1;
              }
            }
          }
          //  Returns the index and the value of the element of vector x that is
          //  closest to val If more than one element is equally close, returns
          //  vectors of indicies and values Tom O'Haver (toh@umd.edu) October
          //  2006 Examples: If x=[1 2 4 3 5 9 6 4 5 3 1], then val2ind(x,6)=7
          //  and val2ind(x,5.1)=[5 9] [indices values]=val2ind(x,3.3) returns
          //  indices = [4 10] and values = [3 3]
          for (k = 0; k < 7; k++) {
            c_dif[k] = std::abs(y[i2 + static_cast<int>(yy_tmp[k])] - PeakY);
          }
          if (!std::isnan(c_dif[0])) {
            idx = 1;
          } else {
            idx = 0;
            k = 2;
            exitg1 = false;
            while ((!exitg1) && (k <= 7)) {
              if (!std::isnan(c_dif[k - 1])) {
                idx = k;
                exitg1 = true;
              } else {
                k++;
              }
            }
          }
          if (idx == 0) {
            MeasuredWidth = c_dif[0];
          } else {
            MeasuredWidth = c_dif[idx - 1];
            idx++;
            for (k = idx; k < 8; k++) {
              d1 = c_dif[k - 1];
              if (MeasuredWidth > d1) {
                MeasuredWidth = d1;
              }
            }
          }
          idx = 0;
          k = 0;
          exitg1 = false;
          while ((!exitg1) && (k < 7)) {
            if (c_dif[k] - MeasuredWidth == 0.0) {
              idx++;
              ii_data[idx - 1] = static_cast<signed char>(k + 1);
              if (idx >= 7) {
                exitg1 = true;
              } else {
                k++;
              }
            } else {
              k++;
            }
          }
          PeakX = data[i + static_cast<int>(yy_tmp[ii_data[0] - 1])];
          MeasuredWidth = 0.0;
        }
        //  获得峰的范围
        //  根据强度分布y值，和峰位信息posIndex(像素位置)，找到波峰范围的上下限（像素位置）
        //  2023-10-31,修改bug
        maxy = 0.0;
        right = 0.0;
        nx = 0;
        while (
            (nx <= j) &&
            (dif[static_cast<int>((static_cast<double>(j) + 1.0) - maxy) - 1] >
             0.0)) {
          maxy++;
          nx++;
        }
        d1 = (static_cast<double>(dif.size(0)) -
              (static_cast<double>(j) + 1.0)) -
             1.0;
        nx = 0;
        while ((nx <= static_cast<int>(d1) - 1) &&
               (dif[static_cast<int>(((static_cast<double>(j) + 1.0) + 1.0) +
                                     right) -
                    1] < 0.0)) {
          right++;
          nx++;
        }
        //  Construct matrix P. One row for each peak detected,
        //  containing the peak number, peak position (x-value) and
        //  peak height (y-value). If peak measurement fails and
        //  results in NaN, or if the measured peak height is less
        //  than AmpThreshold, skip this peak      || ~ispeak(yy)
        if ((!std::isnan(PeakX)) && (!std::isnan(PeakY)) &&
            (!(d < AmpThreshold))) {
          //  Otherwise count this as a valid peak
          nx = P.size(0);
          c_P.set_size(P.size(0) + 1, 7);
          for (idx = 0; idx < 7; idx++) {
            for (k = 0; k < nx; k++) {
              c_P[k + c_P.size(0) * idx] = P[k + P.size(0) * idx];
            }
          }
          c_P[P.size(0)] = peak;
          c_P[P.size(0) + c_P.size(0)] = PeakX;
          c_P[P.size(0) + c_P.size(0) * 2] = PeakY;
          c_P[P.size(0) + c_P.size(0) * 3] = MeasuredWidth;
          c_P[P.size(0) + c_P.size(0) * 4] = 1.0646 * PeakY * MeasuredWidth;
          c_P[P.size(0) + c_P.size(0) * 5] =
              data[i + static_cast<int>(
                           ((static_cast<double>(j) + 1.0) - maxy) + 1.0)];
          c_P[P.size(0) + c_P.size(0) * 6] =
              data[i + static_cast<int>(
                           ((static_cast<double>(j) + 1.0) + right) + 1.0)];
          P.set_size(c_P.size(0), 7);
          nx = c_P.size(0) * 7;
          for (idx = 0; idx < nx; idx++) {
            P[idx] = c_P[idx];
          }
          peak++;
          //  Move on to next peak
        } else {
          //  Skip this peak
        }
      }
    }
  }
  //  以峰宽筛选峰
  b_P.set_size(7, P.size(0));
  b_loop_ub = P.size(0);
  for (i2 = 0; i2 < b_loop_ub; i2++) {
    for (idx = 0; idx < 7; idx++) {
      b_P[idx + 7 * i2] = P[i2 + P.size(0) * idx];
    }
  }
  coder::linspace(coder::internal::minimum(xx), coder::internal::maximum(xx),
                  b_xxx);
  //   gaussian(X,pos,wid) = gaussian peak centered on pos, half-width=wid
  //   X may be scalar, vector, or matrix, pos and wid both scalar
  //  Examples: gaussian([0 1 2],1,2) gives result [0.5000    1.0000    0.5000]
  //  plot(gaussian([1:100],50,20)) displays gaussian band centered at 50 with
  //  width 20.
  maxy = b_P[1];
  d = 0.60056120439323 * b_P[3];
  for (k = 0; k < 600; k++) {
    d1 = (b_xxx[k] - maxy) / d;
    b_AA[k] = std::exp(-(d1 * d1));
  }
  //   gaussian(X,pos,wid) = gaussian peak centered on pos, half-width=wid
  //   X may be scalar, vector, or matrix, pos and wid both scalar
  //  Examples: gaussian([0 1 2],1,2) gives result [0.5000    1.0000    0.5000]
  //  plot(gaussian([1:100],50,20)) displays gaussian band centered at 50 with
  //  width 20.
  maxy = b_P[1];
  d = 0.60056120439323 * b_P[3];
  n2.set_size(i1 - 1);
  for (i1 = 0; i1 < loop_ub; i1++) {
    MeasuredWidth = (data[(i + i1) + 1] - maxy) / d;
    n2[i1] = MeasuredWidth * MeasuredWidth;
  }
  loop_ub = n2.size(0);
  for (i = 0; i < loop_ub; i++) {
    n2[i] = -n2[i];
  }
  nx = n2.size(0);
  for (k = 0; k < nx; k++) {
    n2[k] = std::exp(n2[k]);
  }
  MeasuredWidth = std::abs(coder::mldivide(n2, n1));
  for (i = 0; i < 600; i++) {
    b_AA[i] *= MeasuredWidth;
  }
  c[0] = 0.5 * (b_xxx[1] - b_xxx[0]);
  for (k = 0; k < 598; k++) {
    c[k + 1] = 0.5 * (b_xxx[k + 2] - b_xxx[k]);
  }
  c[599] = 0.5 * (b_xxx[599] - b_xxx[598]);
  maxy = 0.0;
  nx = 0;
  for (idx = 0; idx < 600; idx++) {
    k = idx + 1;
    for (int p{k}; p <= k; p++) {
      maxy += b_AA[p - 1] * c[nx];
    }
    nx++;
  }
  fitresults[0] = b_P[0];
  fitresults[1] = b_P[1];
  fitresults[2] = MeasuredWidth;
  fitresults[3] = b_P[3];
  fitresults[4] = maxy;
}

//
// File trailer for peakfit2.cpp
//
// [EOF]
//
