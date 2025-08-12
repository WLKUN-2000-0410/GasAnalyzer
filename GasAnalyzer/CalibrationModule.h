#ifndef CALIBRATION_MODULE_H
#define CALIBRATION_MODULE_H

#include <vector>
#include <array>
#include <stdexcept>

// 包含 Zolix DLL 的头文件
#include "zolix_cal_fit.h"

/**
 * @struct CalibrationPoint
 * @brief 用于波长校准的数据点结构。
 *
 * 明确定义了用于硬件校准的“像元-波长”映射关系，
 * 与用于化学模型拟合的 DataPoint 在概念上分离。
 */
struct CalibrationPoint
{
    double pixelValue;  // 自变量：探测器上的像元位置 (Independent variable: Pixel position on the detector)
    double wavelength;  // 因变量：对应的物理波长 (Dependent variable: Corresponding physical wavelength)
};

/**
 * @struct PowerCalibrationPoint
 * @brief 用于功率校正的数据点结构。
 */
struct PowerCalibrationPoint
{
    double percentage;    // 自变量：百分比 (0-100%)
    double powerValue;    // 因变量：实际功率值
};

/**
 * @struct LinearFitResult
 * @brief 线性拟合结果结构。
 */
struct LinearFitResult
{
    std::array<double, 2> coefficients;  // 拟合系数 {a0, a1}，其中 power = a0 + a1 * percentage
    double rSquared;                      // R?相关系数 (0-1)，用于评估拟合质量
    bool isValid;                         // 拟合是否有效
};

/**
 * @class CalibrationModule
 * @brief 一个静态工具类，用于封装与外部校准库的交互。
 *
 * 该模块的主要职责是调用外部 DLL 中的拟合函数，并将其C风格的接口
 * (例如：原始指针、手动内存管理) 转换为安全的、现代的C++接口。
 * 此类不可实例化，所有方法均为静态方法。
 */
class CalibrationModule
{
public:
    /**
     * @brief 调用外部库函数(dll_fit3)以计算三次多项式拟合的系数。
     *
     * 此函数是对 Zolix_cal_fit.dll 中 dll_fit3 函数的直接封装。
     * 它接收一组校准数据点，调用DLL来执行拟合，处理内存的申请与释放，
     * 并以安全的方式返回计算出的系数值。
     *
     * @param calibrationPoints 一个包含校准数据点的向量。
     * @return std::array<double, 4> 一个包含4个由dll_fit3计算出的拟合系数的数组。
     * @throws std::invalid_argument 如果输入的校准点少于4个（三次拟合的最低要求）。
     */
    static std::array<double, 4> fitThirdOrderPolynomial(const std::vector<CalibrationPoint>& calibrationPoints);

    /**
    * @brief  根据波数偏移校正激光波长。
    *
    * @param currentLaserWavelength_nm 当前的激光波长，单位为纳米(nm)。
    * @param measuredWavenumber_cm_inv 实际测量到的波数（校正值），单位为cm??。
    * @param targetWavenumber_cm_inv 理论上应在的标准波数（目标值），单位为cm??。
    * @param correctedWavelength_nm_out [输出参数] 用于接收计算出的、经过校正的新激光波长(nm)。
    * @return bool 计算是否成功。如果输入参数导致分母为零或负数等无效情况，
    * 则返回 false，此时 correctedWavelength_nm_out 的值是未定义的。
    * 计算成功则返回 true。
    */
    static bool correctLaserWavelength(double currentLaserWavelength_nm,
        double measuredWavenumber_cm_inv,
        double targetWavenumber_cm_inv,
        double& correctedWavelength_nm_out);

    /**
     * @brief 【新增功能】生成完整的波长轴数据。
     *
     * 此函数仿照您项目中的 XAxisData 函数模式，为一个给定的像素数组
     * 计算出每个像素对应的波长值，并将结果填充到输出数组中。
     *
     * @param wavelengthAxis_out [输出参数] 一个预先分配好内存的数组指针，
     * 用于接收计算出的整个波长轴数据。数组大小必须不小于 pixelCount。
     * @param coefficients 从 fitThirdOrderPolynomial() 获得的包含4个系数的数组 {a0, a1, a2, a3}。
     * @param pixelCount 像素总数（例如 2048），即要计算的数据点数量。
     * @return bool 如果 wavelengthAxis_out 指针有效则返回 true，否则返回 false。
     */
    static bool generateWavelengthAxis(double* wavelengthAxis_out,
        const std::array<double, 4>& coefficients,
        int pixelCount);

    /**
     * @brief 【新增功能】根据指定范围截取X轴数据，并可选择进行单位转换。
     *
     * 此函数功能与您项目中的 GetRangeDataX 函数完全对应。
     * 它可以根据一个范围，从完整的X轴数据中筛选出所需部分。
     *
     * @param mode_nm_or_cm [输入] 单位模式。0: 按纳米(nm)范围截取; 非0: 先转换为拉曼位移(cm??)再截取。
     * @param inputSize [输入] 输入数组 fullAxis_nm 的大小。
     * @param laserWavelength_nm [输入] 激光波长(nm)，仅在 mode_nm_or_cm 非0时用于计算拉曼位移。
     * @param rangeLeft [输入] 截取范围的左边界。
     * @param rangeRight [输入] 截取范围的右边界。
     * @param fullAxis_nm [输入] 完整的原始X轴数据（波长，nm）数组的指针。
     * @param croppedAxis_out [输出] 预先分配好内存的数组指针，用于存储截取后的X轴数据。
     * @param startingIndex_out [输出] 用于接收截取段在原始数组中起始索引的整数引用。
     * @return int 返回截取到的数据点数量，即 croppedAxis_out 中有效数据的长度。
     */
    static int cropAxisByRange(int mode_nm_or_cm,
        int inputSize,
        double laserWavelength_nm,
        double rangeLeft,
        double rangeRight,
        const double* fullAxis_nm,
        double* croppedAxis_out,
        int& startingIndex_out);

    /**
      * @brief 对功率校正数据进行线性拟合。
      *
      * 使用最小二乘法对百分比-功率值数据进行线性拟合，
      * 建立 power = a0 + a1 * percentage 的线性关系。
      *
      * @param powerCalibrationPoints 包含百分比-功率值对应关系的数据点集合。
      * @return LinearFitResult 拟合结果，包含系数、R?值和有效性标志。
      * @note 至少需要3个数据点才能进行有效拟合。
      */
    static LinearFitResult fitLinearPowerCalibration(
        const std::vector<PowerCalibrationPoint>& powerCalibrationPoints);

    /**
    * @brief 根据百分比值计算对应的功率值。
    *
    * 使用线性拟合得到的系数，根据给定的百分比值计算对应的功率值。
    *
    * @param percentage 输入的百分比值。
    * @param coefficients 从 fitLinearPowerCalibration 获得的线性系数 {a0, a1}。
    * @return double 计算得到的功率值 (power = a0 + a1 * percentage)。
    */
    static double calculatePowerFromPercentage(
        double percentage,
        const std::array<double, 2>& coefficients);

private:
    // 私有化构造函数和析构函数，以防止类的实例化
    CalibrationModule() = delete;
    ~CalibrationModule() = delete;
    CalibrationModule(const CalibrationModule&) = delete;
    CalibrationModule& operator=(const CalibrationModule&) = delete;
};

#endif // CALIBRATION_MODULE_H