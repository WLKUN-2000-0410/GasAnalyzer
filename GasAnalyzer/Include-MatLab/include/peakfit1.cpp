//
// File: peakfit1.cpp
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

// Include Files
#include "peakfit1.h"
#include "anonymous_function.h"
#include "cal_baseline_chongda_data.h"
#include "cal_baseline_chongda_initialize.h"
#include "cal_baseline_chongda_internal_types.h"
#include "cal_baseline_chongda_rtwutil.h"
#include "find.h"
#include "fminsearch.h"
#include "linspace.h"
#include "minOrMax.h"
#include "rand.h"
#include "randn.h"
#include "rt_nonfinite.h"
#include "xnrm2.h"
#include "coder_array.h"
#include <algorithm>
#include <cmath>

// Function Declarations
static void binary_expand_op(coder::array<double, 2U> &in1, double in2,
                             const coder::array<double, 1U> &in3,
                             const coder::array<double, 2U> &in4);

static void binary_expand_op(coder::array<double, 2U> &in1,
                             const coder::array<double, 2U> &in2, int in3,
                             int in4, double in5,
                             const coder::array<double, 2U> &in6);

static void calcstart(const coder::array<double, 2U> &xx, double start_data[],
                      int start_size[2]);

// Function Definitions
//
// Arguments    : coder::array<double, 2U> &in1
//                double in2
//                const coder::array<double, 1U> &in3
//                const coder::array<double, 2U> &in4
// Return Type  : void
//
static void binary_expand_op(coder::array<double, 2U> &in1, double in2,
                             const coder::array<double, 1U> &in3,
                             const coder::array<double, 2U> &in4)
{
  coder::array<double, 2U> b_in1;
  int i;
  int in4_idx_0;
  int stride_0_0;
  int stride_1_0;
  in4_idx_0 = in4.size(1);
  if (in4_idx_0 == 1) {
    i = in1.size(0);
  } else {
    i = in4_idx_0;
  }
  b_in1.set_size(i, 1);
  stride_0_0 = (in1.size(0) != 1);
  stride_1_0 = (in4_idx_0 != 1);
  if (in4_idx_0 == 1) {
    in4_idx_0 = in1.size(0);
  }
  for (i = 0; i < in4_idx_0; i++) {
    b_in1[i] = in1[i * stride_0_0] * in2 - in3[i * stride_1_0];
  }
  in1.set_size(b_in1.size(0), 1);
  in4_idx_0 = b_in1.size(0);
  for (i = 0; i < in4_idx_0; i++) {
    in1[i] = b_in1[i];
  }
}

//
// Arguments    : coder::array<double, 2U> &in1
//                const coder::array<double, 2U> &in2
//                int in3
//                int in4
//                double in5
//                const coder::array<double, 2U> &in6
// Return Type  : void
//
static void binary_expand_op(coder::array<double, 2U> &in1,
                             const coder::array<double, 2U> &in2, int in3,
                             int in4, double in5,
                             const coder::array<double, 2U> &in6)
{
  int i;
  int loop_ub;
  int stride_0_1;
  int stride_1_1;
  if (in6.size(1) == 1) {
    i = (in4 - in3) + 1;
  } else {
    i = in6.size(1);
  }
  in1.set_size(1, i);
  stride_0_1 = ((in4 - in3) + 1 != 1);
  stride_1_1 = (in6.size(1) != 1);
  if (in6.size(1) == 1) {
    loop_ub = (in4 - in3) + 1;
  } else {
    loop_ub = in6.size(1);
  }
  for (i = 0; i < loop_ub; i++) {
    in1[i] =
        in2[(in3 + i * stride_0_1) + in2.size(0)] - in5 * in6[i * stride_1_1];
  }
}

//
// Arguments    : const coder::array<double, 2U> &xx
//                double start_data[]
//                int start_size[2]
// Return Type  : void
//
static void calcstart(const coder::array<double, 2U> &xx, double start_data[],
                      int start_size[2])
{
  coder::array<double, 2U> startpos;
  double a_tmp;
  double kd;
  double minval_tmp;
  double n;
  int b_n;
  int nm1d2;
  //  FIXEDPARAMETERS=FIXEDPARAMETERS
  //  fixedperameters=fixedperameters
  //  ----------------------------------------------------------------------
  minval_tmp = coder::internal::minimum(xx);
  n = coder::internal::maximum(xx) - minval_tmp;
  a_tmp = n / 2.0;
  kd = n - n / 2.0;
  if (std::isnan(a_tmp) || std::isnan(kd)) {
    startpos.set_size(1, 1);
    startpos[0] = rtNaN;
  } else if ((a_tmp == 0.0) || ((a_tmp < kd) && (a_tmp < 0.0)) ||
             ((kd < a_tmp) && (a_tmp > 0.0))) {
    startpos.set_size(startpos.size(0), 0);
  } else if ((std::isinf(a_tmp) || std::isinf(kd)) &&
             (std::isinf(a_tmp) || (a_tmp == kd))) {
    startpos.set_size(1, 1);
    startpos[0] = rtNaN;
  } else if (std::isinf(a_tmp)) {
    startpos.set_size(1, 1);
    startpos[0] = a_tmp;
  } else if ((std::floor(a_tmp) == a_tmp) && (a_tmp == a_tmp)) {
    b_n = static_cast<int>((kd - a_tmp) / a_tmp);
    startpos.set_size(1, b_n + 1);
    for (nm1d2 = 0; nm1d2 <= b_n; nm1d2++) {
      startpos[nm1d2] = a_tmp + a_tmp * static_cast<double>(nm1d2);
    }
  } else {
    double apnd;
    double cdiff;
    double ndbl;
    ndbl = std::floor((kd - a_tmp) / a_tmp + 0.5);
    apnd = a_tmp + ndbl * a_tmp;
    if (a_tmp > 0.0) {
      cdiff = apnd - kd;
    } else {
      cdiff = kd - apnd;
    }
    if (std::abs(cdiff) <
        4.4408920985006262E-16 * std::fmax(std::abs(a_tmp), std::abs(kd))) {
      ndbl++;
      apnd = kd;
    } else if (cdiff > 0.0) {
      apnd = a_tmp + (ndbl - 1.0) * a_tmp;
    } else {
      ndbl++;
    }
    if (ndbl >= 0.0) {
      b_n = static_cast<int>(ndbl);
    } else {
      b_n = 0;
    }
    startpos.set_size(1, b_n);
    if (b_n > 0) {
      startpos[0] = a_tmp;
      if (b_n > 1) {
        startpos[b_n - 1] = apnd;
        nm1d2 = (b_n - 1) / 2;
        for (int k{0}; k <= nm1d2 - 2; k++) {
          kd = (static_cast<double>(k) + 1.0) * a_tmp;
          startpos[k + 1] = a_tmp + kd;
          startpos[(b_n - k) - 2] = apnd - kd;
        }
        if (nm1d2 << 1 == b_n - 1) {
          startpos[nm1d2] = (a_tmp + apnd) / 2.0;
        } else {
          kd = static_cast<double>(nm1d2) * a_tmp;
          startpos[nm1d2] = a_tmp + kd;
          startpos[nm1d2 + 1] = apnd - kd;
        }
      }
    }
  }
  startpos.set_size(1, startpos.size(1));
  b_n = startpos.size(1) - 1;
  for (nm1d2 = 0; nm1d2 <= b_n; nm1d2++) {
    startpos[nm1d2] = startpos[nm1d2] + minval_tmp;
  }
  start_size[0] = 1;
  start_size[1] = 2;
  start_data[0] = startpos[0];
  start_data[1] = n / 3.0;
  //  for marker
}

//
// 谱峰拟合函数
//
//
// Arguments    : const coder::array<double, 2U> &b_signal
//                double center
//                double window
//                double FitResults_data[]
//                int FitResults_size[2]
// Return Type  : void
//
void peakfit1(const coder::array<double, 2U> &b_signal, double center,
              double window, double FitResults_data[], int FitResults_size[2])
{
  coder::b_anonymous_function b_this;
  coder::array<double, 2U> dif;
  coder::array<double, 2U> n1;
  coder::array<double, 2U> x;
  coder::array<double, 2U> xx;
  coder::array<int, 2U> r;
  coder::array<boolean_T, 2U> b_dif;
  double a[600];
  double c[600];
  double FitParameters_data[3];
  double TrialParameters_data[3];
  double MINWIDTH;
  double absxk;
  double height;
  double scale;
  int TrialParameters_size[2];
  int b_loop_ub;
  int i;
  int i1;
  int i2;
  int k;
  int kend;
  int loop_ub;
  int nx;
  boolean_T exitg1;
  boolean_T y;
  if (!isInitialized_cal_baseline_chongda) {
    cal_baseline_chongda_initialize();
  }
  //      if datasize(1)<datasize(2),signal=signal';end
  //  'signal' is a matrix. Must be peakfit(DataMatrix)
  //  Split matrix argument
  //  Adjust X and Y vector shape to 1 x n (rather than n x 1)
  //  If necessary, flip the data vectors so that X increases
  //  Isolate desired segment from data set for curve fitting
  //  Y=Y-min(Y);
  MINWIDTH = center - window / 2.0;
  //  Returns the index and the value of the element of vector x that is closest
  //  to val If more than one element is equally close, returns vectors of
  //  indicies and values Tom O'Haver (toh@umd.edu) October 2006 Examples: If
  //  x=[1 2 4 3 5 9 6 4 5 3 1], then val2ind(x,6)=7 and val2ind(x,5.1)=[5 9]
  //  [indices values]=val2ind(x,3.3) returns indices = [4 10] and values = [3
  //  3]
  //  ----------------------------------------------------------------------
  x.set_size(1, b_signal.size(0));
  loop_ub = b_signal.size(0);
  for (i = 0; i < loop_ub; i++) {
    x[i] = b_signal[i] - MINWIDTH;
  }
  nx = x.size(1);
  dif.set_size(1, x.size(1));
  for (k = 0; k < nx; k++) {
    dif[k] = std::abs(x[k]);
  }
  MINWIDTH = coder::internal::minimum(dif);
  b_dif.set_size(1, dif.size(1));
  loop_ub = dif.size(1);
  for (i = 0; i < loop_ub; i++) {
    b_dif[i] = (dif[i] - MINWIDTH == 0.0);
  }
  coder::eml_find(b_dif, r);
  n1.set_size(1, r.size(1));
  loop_ub = r.size(1);
  for (i = 0; i < loop_ub; i++) {
    n1[i] = r[i];
  }
  MINWIDTH = center + window / 2.0;
  //  Returns the index and the value of the element of vector x that is closest
  //  to val If more than one element is equally close, returns vectors of
  //  indicies and values Tom O'Haver (toh@umd.edu) October 2006 Examples: If
  //  x=[1 2 4 3 5 9 6 4 5 3 1], then val2ind(x,6)=7 and val2ind(x,5.1)=[5 9]
  //  [indices values]=val2ind(x,3.3) returns indices = [4 10] and values = [3
  //  3]
  //  ----------------------------------------------------------------------
  x.set_size(1, b_signal.size(0));
  loop_ub = b_signal.size(0);
  for (i = 0; i < loop_ub; i++) {
    x[i] = b_signal[i] - MINWIDTH;
  }
  nx = x.size(1);
  dif.set_size(1, x.size(1));
  for (k = 0; k < nx; k++) {
    dif[k] = std::abs(x[k]);
  }
  MINWIDTH = coder::internal::minimum(dif);
  b_dif.set_size(1, dif.size(1));
  loop_ub = dif.size(1);
  for (i = 0; i < loop_ub; i++) {
    b_dif[i] = (dif[i] - MINWIDTH == 0.0);
  }
  coder::eml_find(b_dif, r);
  dif.set_size(1, r.size(1));
  loop_ub = r.size(1);
  for (i = 0; i < loop_ub; i++) {
    dif[i] = r[i];
  }
  if (window == 0.0) {
    n1.set_size(1, 1);
    n1[0] = 1.0;
    dif.set_size(1, 1);
    dif[0] = b_signal.size(0);
  }
  i = static_cast<int>(static_cast<unsigned int>(n1[0]));
  kend = static_cast<int>(static_cast<unsigned int>(dif[0]));
  if (i > kend) {
    i1 = 0;
    i2 = 0;
  } else {
    i1 = i - 1;
    i2 = kend;
  }
  loop_ub = i2 - i1;
  xx.set_size(1, loop_ub);
  for (k = 0; k < loop_ub; k++) {
    xx[k] = b_signal[i1 + k];
  }
  if (i > kend) {
    i = 0;
    kend = 0;
  } else {
    i = static_cast<int>(static_cast<unsigned int>(n1[0])) - 1;
  }
  //      coeff=0;
  //  Define values of any missing arguments
  //  (signal,center,window,NumPeaks,peakshape,extra,NumTrials,start,autozero,plots,bipolar,minwidth,DELTA)
  calcstart(xx, TrialParameters_data, TrialParameters_size);
  AUTOZERO = 0.0;
  BIPOLAR = 0.0;
  MINWIDTH = b_signal[i1 + 1] - b_signal[i1];
  delta = 1.0;
  dif.set_size(1, b_signal.size(0));
  b_loop_ub = b_signal.size(0);
  for (k = 0; k < b_loop_ub; k++) {
    dif[k] = b_signal[k + b_signal.size(0)];
  }
  CLIPHEIGHT = coder::internal::maximum(dif);
  //  Saturation Code, skips points greater than set maximum
  //      if CLIPHEIGHT<max(Y)
  //          apnt=1;
  //          for pnt=1:length(xx)
  //              if yy(pnt)<CLIPHEIGHT
  //  %                 axx(apnt)=xx(pnt);
  //  %                 ayy(apnt)=yy(pnt);
  //                  apnt=apnt+1;
  //              end
  //          end
  //          xx=axx;yy=ayy;
  //      end
  //  Default values for placeholder zeros1
  //      shapesvector=peakshape;
  y = true;
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k < 2)) {
    if (!(TrialParameters_data[k] == 0.0)) {
      y = false;
      exitg1 = true;
    } else {
      k++;
    }
  }
  if (y) {
    calcstart(xx, TrialParameters_data, TrialParameters_size);
  }
  FIXEDPARAMETERS = static_cast<double>(loop_ub) / 10.0;
  //  % Remove linear baseline from data segment if AUTOZERO==1
  //      baseline=0;
  //      bkgcoef=0;
  //  Assign ShapStrings
  //      ShapeString='Gaussian';
  //  Perform peak fitting for selected peak shape using fminsearch function
  //  or any big number greater than largest error expected
  FitParameters_data[0] = 0.0;
  FitParameters_data[1] = 0.0;
  height = 0.0;
  b_this.workspace.xx.set_size(1, loop_ub);
  for (k = 0; k < loop_ub; k++) {
    b_this.workspace.xx[k] = b_signal[i1 + k];
  }
  b_loop_ub = kend - i;
  b_this.workspace.yy.set_size(1, b_loop_ub);
  for (k = 0; k < b_loop_ub; k++) {
    b_this.workspace.yy[k] = b_signal[(i + k) + b_signal.size(0)];
  }
  coder::fminsearch(&b_this, TrialParameters_data);
  if (TrialParameters_data[1] < MINWIDTH) {
    TrialParameters_data[1] = MINWIDTH;
  }
  //  Check variables
  //  sizeNewstart=size(newstart) % uncomment for testing
  //  Construct model from Trial parameters
  n1.set_size(1, loop_ub);
  //   gaussian(X,pos,wid) = gaussian peak centered on pos, half-width=wid
  //   X may be scalar, vector, or matrix, pos and wid both scalar
  //  Examples: gaussian([0 1 2],1,2) gives result [0.5000    1.0000    0.5000]
  //  plot(gaussian([1:100],50,20)) displays gaussian band centered at 50 with
  //  width 20.
  //  ----------------------------------------------------------------------
  MINWIDTH = TrialParameters_data[0];
  absxk = 0.60056120439323 * TrialParameters_data[1];
  dif.set_size(1, loop_ub);
  for (k = 0; k < loop_ub; k++) {
    n1[k] = 0.0;
    scale = (b_signal[i1 + k] - MINWIDTH) / absxk;
    dif[k] = scale * scale;
  }
  dif.set_size(1, dif.size(1));
  loop_ub = dif.size(1) - 1;
  for (k = 0; k <= loop_ub; k++) {
    dif[k] = -dif[k];
  }
  nx = dif.size(1);
  for (k = 0; k < nx; k++) {
    dif[k] = std::exp(dif[k]);
  }
  loop_ub = dif.size(1);
  for (k = 0; k < loop_ub; k++) {
    n1[k] = dif[k];
  }
  coder::randn();
  coder::b_rand();
  //  for NumPeaks
  //  newstart=newstart; % <<<<<<<<<< % error check
  //  Multiplies each row by the corresponding amplitude and adds them up
  //  Compare trial model to data segment and compute the fit error
  if (b_loop_ub == n1.size(1)) {
    x.set_size(1, b_loop_ub);
    for (kend = 0; kend < b_loop_ub; kend++) {
      x[kend] =
          b_signal[(i + kend) + b_signal.size(0)] - PEAKHEIGHTS * n1[kend];
    }
  } else {
    binary_expand_op(x, b_signal, i, kend - 1, PEAKHEIGHTS, n1);
  }
  if (x.size(1) == 0) {
    MINWIDTH = 0.0;
  } else {
    MINWIDTH = 0.0;
    if (x.size(1) == 1) {
      MINWIDTH = std::abs(x[0]);
    } else {
      scale = 3.3121686421112381E-170;
      kend = x.size(1);
      for (k = 0; k < kend; k++) {
        absxk = std::abs(x[k]);
        if (absxk > scale) {
          double t;
          t = scale / absxk;
          MINWIDTH = MINWIDTH * t * t + 1.0;
          scale = absxk;
        } else {
          double t;
          t = absxk / scale;
          MINWIDTH += t * t;
        }
      }
      MINWIDTH = scale * std::sqrt(MINWIDTH);
    }
  }
  //  Take only the single fit that has the lowest MeanFitError
  dif.set_size(1, b_loop_ub);
  for (kend = 0; kend < b_loop_ub; kend++) {
    dif[kend] = b_signal[(i + kend) + b_signal.size(0)];
  }
  if (100.0 * MINWIDTH /
          (std::sqrt(static_cast<double>(i2 - i1)) *
           coder::internal::maximum(dif)) <
      1000.0) {
    if (PEAKHEIGHTS >= -0.0) {
      //  Consider only fits with positive peak heights
      //  Assign LowestError to the lowest MeanFitError
      loop_ub = TrialParameters_size[1];
      if (loop_ub - 1 >= 0) {
        std::copy(&TrialParameters_data[0], &TrialParameters_data[loop_ub],
                  &FitParameters_data[0]);
      }
      //  Assign FitParameters to the fit with the lowest MeanFitError
      //  Assign BestStart to the start with the lowest MeanFitError
      height = PEAKHEIGHTS;
      //  Assign height to the PEAKHEIGHTS with the lowest MeanFitError
      //  Assign bestmodel to the model with the lowest MeanFitError
    }
    //  if min(PEAKHEIGHTS)>0
  }
  //  if MeanFitError<LowestError
  //   ErrorVector(k)=MeanFitError; %  % uncomment for testing
  coder::linspace(coder::internal::minimum(xx), coder::internal::maximum(xx),
                  xxx);
  //  xxx=linspace(min(xx)-length(xx),max(xx)+length(xx),200);
  //   gaussian(X,pos,wid) = gaussian peak centered on pos, half-width=wid
  //   X may be scalar, vector, or matrix, pos and wid both scalar
  //  Examples: gaussian([0 1 2],1,2) gives result [0.5000    1.0000    0.5000]
  //  plot(gaussian([1:100],50,20)) displays gaussian band centered at 50 with
  //  width 20.
  //  ----------------------------------------------------------------------
  MINWIDTH = FitParameters_data[0];
  absxk = 0.60056120439323 * FitParameters_data[1];
  //  for NumPeaks
  //  Multiplies each row by the corresponding amplitude and adds them up
  //      if peakshape(1)==29 % Segmented linear
  //          mmodel=segmented(xx,yy,PEAKHEIGHTS);
  //          baseline=0;
  //      else
  //          heightsize=size(height');
  //          AAsize=size(AA);
  //          if heightsize(2)==AAsize(1),
  //              mmodel=height'*AA+baseline;
  //          else
  //              mmodel=height*AA+baseline;
  //          end
  //      end
  //  Top half of the figure shows original signal and the fitted model.
  for (k = 0; k < 600; k++) {
    scale = (xxx[k] - MINWIDTH) / absxk;
    AA[k] = -(scale * scale);
    AA[k] = std::exp(AA[k]);
    a[k] = height * AA[k];
  }
  c[0] = 0.5 * (xxx[1] - xxx[0]);
  for (k = 0; k < 598; k++) {
    c[k + 1] = 0.5 * (xxx[k + 2] - xxx[k]);
  }
  c[599] = 0.5 * (xxx[599] - xxx[598]);
  MINWIDTH = 0.0;
  kend = 0;
  for (loop_ub = 0; loop_ub < 600; loop_ub++) {
    nx = loop_ub + 1;
    for (k = nx; k <= nx; k++) {
      MINWIDTH += a[k - 1] * c[kend];
    }
    kend++;
  }
  //  Compute the area of each component peak using trapezoidal method
  //          yi(m,:)=height(m)*AA(m,:); % Place y values of individual model
  //          peaks into matrix yi
  //  Put results into a matrix FitResults, one row for each peak, showing peak
  //  index number, position, amplitude, and width.
  //   FitParameters=FitParameters
  //  if m==1
  //  for m=1:NumPeaks,
  FitResults_size[0] = 1;
  FitResults_size[1] = 5;
  FitResults_data[0] = 1.0;
  FitResults_data[1] = FitParameters_data[0];
  FitResults_data[2] = height;
  FitResults_data[3] = std::abs(FitParameters_data[1]);
  FitResults_data[4] = MINWIDTH;
}

//
// Arguments    : const coder::array<double, 2U> &xx
//                const coder::array<double, 2U> &yy
//                const double lambda_data[]
// Return Type  : double
//
double peakfit1_anonFcn1(const coder::array<double, 2U> &xx,
                         const coder::array<double, 2U> &yy,
                         const double lambda_data[])
{
  coder::array<double, 2U> A;
  coder::array<double, 2U> b_A;
  coder::array<double, 2U> x;
  coder::array<double, 1U> PEAKHEIGHTS11;
  coder::array<double, 1U> X;
  coder::array<double, 1U> X_tmp;
  double beta1;
  double d;
  double scale;
  double varargout_1;
  double wj;
  int m;
  int nx;
  //  Fitting function for multiple Gaussian peaks.
  //  ----------------------------------------------------------------------
  A.set_size(xx.size(1), 1);
  nx = xx.size(1);
  for (m = 0; m < nx; m++) {
    A[m] = 0.0;
  }
  d = 0.60056120439323 * lambda_data[1];
  nx = xx.size(1);
  //   gaussian(X,pos,wid) = gaussian peak centered on pos, half-width=wid
  //   X may be scalar, vector, or matrix, pos and wid both scalar
  //  Examples: gaussian([0 1 2],1,2) gives result [0.5000    1.0000    0.5000]
  //  plot(gaussian([1:100],50,20)) displays gaussian band centered at 50 with
  //  width 20.
  //  ----------------------------------------------------------------------
  x.set_size(1, xx.size(1));
  for (m = 0; m < nx; m++) {
    scale = (xx[m] - lambda_data[0]) / d;
    x[m] = scale * scale;
  }
  x.set_size(1, x.size(1));
  nx = x.size(1) - 1;
  for (m = 0; m <= nx; m++) {
    x[m] = -x[m];
  }
  nx = x.size(1);
  for (int k{0}; k < nx; k++) {
    x[k] = std::exp(x[k]);
  }
  nx = x.size(1);
  for (m = 0; m < nx; m++) {
    A[m] = x[m];
  }
  X_tmp.set_size(yy.size(1));
  nx = yy.size(1);
  for (m = 0; m < nx; m++) {
    X_tmp[m] = yy[m];
  }
  X.set_size(X_tmp.size(0));
  nx = X_tmp.size(0);
  for (m = 0; m < nx; m++) {
    X[m] = X_tmp[m];
  }
  if ((A.size(0) == 0) || (X_tmp.size(0) == 0)) {
    X.set_size(1);
    X[0] = 0.0;
  } else if (A.size(0) == 1) {
    d = X[0];
    if (X[0] != 0.0) {
      d = X[0] / A[0];
    }
    X[0] = d;
  } else {
    double tau_data;
    b_A.set_size(A.size(0), 1);
    nx = A.size(0);
    for (m = 0; m < nx; m++) {
      b_A[m] = A[m];
    }
    m = A.size(0);
    wj = b_A[0];
    tau_data = 0.0;
    scale = coder::internal::blas::xnrm2(A.size(0) - 1, b_A);
    if (scale != 0.0) {
      d = b_A[0];
      beta1 = rt_hypotd_snf(d, scale);
      if (d >= 0.0) {
        beta1 = -beta1;
      }
      if (std::abs(beta1) < 1.0020841800044864E-292) {
        nx = 0;
        do {
          nx++;
          for (int k{2}; k <= m; k++) {
            b_A[k - 1] = 9.9792015476736E+291 * b_A[k - 1];
          }
          beta1 *= 9.9792015476736E+291;
          wj *= 9.9792015476736E+291;
        } while ((std::abs(beta1) < 1.0020841800044864E-292) && (nx < 20));
        beta1 =
            rt_hypotd_snf(wj, coder::internal::blas::xnrm2(A.size(0) - 1, b_A));
        if (wj >= 0.0) {
          beta1 = -beta1;
        }
        tau_data = (beta1 - wj) / beta1;
        scale = 1.0 / (wj - beta1);
        for (int k{2}; k <= m; k++) {
          b_A[k - 1] = scale * b_A[k - 1];
        }
        for (int k{0}; k < nx; k++) {
          beta1 *= 1.0020841800044864E-292;
        }
        wj = beta1;
      } else {
        tau_data = (beta1 - d) / beta1;
        scale = 1.0 / (d - beta1);
        for (int k{2}; k <= m; k++) {
          b_A[k - 1] = scale * b_A[k - 1];
        }
        wj = beta1;
      }
    }
    b_A[0] = wj;
    nx = 0;
    scale = std::abs(b_A[0]);
    if (!(scale <=
          std::fmin(1.4901161193847656E-8,
                    2.2204460492503131E-15 * static_cast<double>(b_A.size(0))) *
              scale)) {
      nx = 1;
    }
    scale = 0.0;
    m = b_A.size(0);
    if (tau_data != 0.0) {
      wj = X[0];
      for (int k{2}; k <= m; k++) {
        wj += b_A[k - 1] * X[k - 1];
      }
      wj *= tau_data;
      if (wj != 0.0) {
        X[0] = X[0] - wj;
        for (int k{2}; k <= m; k++) {
          X[k - 1] = X[k - 1] - b_A[k - 1] * wj;
        }
      }
    }
    if (nx - 1 >= 0) {
      scale = X[0];
    }
    for (m = nx; m >= 1; m--) {
      scale /= b_A[0];
    }
    X.set_size(1);
    X[0] = scale;
  }
  nx = X.size(0);
  PEAKHEIGHTS11.set_size(X.size(0));
  for (int k{0}; k < nx; k++) {
    PEAKHEIGHTS11[k] = std::abs(X[k]);
  }
  PEAKHEIGHTS = PEAKHEIGHTS11[0];
  if (A.size(0) == yy.size(1)) {
    nx = A.size(0) - 1;
    A.set_size(A.size(0), 1);
    for (m = 0; m <= nx; m++) {
      A[m] = A[m] * PEAKHEIGHTS - X_tmp[m];
    }
  } else {
    binary_expand_op(A, PEAKHEIGHTS, X_tmp, yy);
  }
  if (A.size(0) == 0) {
    varargout_1 = 0.0;
  } else {
    varargout_1 = 0.0;
    if (A.size(0) == 1) {
      varargout_1 = std::abs(A[0]);
    } else {
      scale = 3.3121686421112381E-170;
      nx = A.size(0);
      for (int k{0}; k < nx; k++) {
        wj = std::abs(A[k]);
        if (wj > scale) {
          beta1 = scale / wj;
          varargout_1 = varargout_1 * beta1 * beta1 + 1.0;
          scale = wj;
        } else {
          beta1 = wj / scale;
          varargout_1 += beta1 * beta1;
        }
      }
      varargout_1 = scale * std::sqrt(varargout_1);
    }
  }
  return varargout_1;
}

//
// File trailer for peakfit1.cpp
//
// [EOF]
//
