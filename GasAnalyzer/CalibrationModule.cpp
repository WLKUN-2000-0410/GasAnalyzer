#include "CalibrationModule.h"
#include <memory> // 用于 std::unique_ptr，实现自动内存管理

/**
 * @brief 实现 CalibrationModule::fitThirdOrderPolynomial 静态方法
 */
std::array<double, 4> CalibrationModule::fitThirdOrderPolynomial(const std::vector<CalibrationPoint>& calibrationPoints)
{
    const size_t numPoints = calibrationPoints.size();

    // 1. 输入验证：三次多项式拟合至少需要4个数据点
    if (numPoints < 4)
    {
        throw std::invalid_argument("Third-order polynomial fitting requires at least 4 calibration points.");
    }

    // 2. 数据准备：将 std::vector 转换为C风格的原始数组以供DLL使用
    //    使用 std::unique_ptr<double[]> 来实现RAII，确保内存无论如何都会被自动释放（即使发生异常）
    auto x_data = std::make_unique<double[]>(numPoints);
    auto y_data = std::make_unique<double[]>(numPoints);

    for (size_t i = 0; i < numPoints; ++i)
    {
        x_data[i] = calibrationPoints[i].pixelValue;
        y_data[i] = calibrationPoints[i].wavelength;
    }

    // 3. 调用外部DLL函数
    //    dll_fit3 会在内部动态分配内存来存储系数，并返回其指针
    double* coeffs_ptr = dll_fit3(x_data.get(), y_data.get(), static_cast<int>(numPoints));

    // 4. 对DLL返回结果进行处理
    if (coeffs_ptr == nullptr)
    {
        // 如果DLL返回空指针，说明内部计算失败。
        // x_data和y_data的内存会被unique_ptr自动处理，我们只需抛出异常。
        throw std::runtime_error("dll_fit3 from external library returned a null pointer, indicating a failure.");
    }

    // 5. 结果拷贝与资源释放
    //    立即将DLL返回的系数拷贝到安全的 std::array 中，
    //    然后马上调用对应的释放函数来避免内存泄漏。
    std::array<double, 4> result_coeffs;
    for (int i = 0; i < 4; ++i)
    {
        // 旧代码: result_coeffs[i] = coeffs_ptr[i];
        // 新代码:
        result_coeffs[i] = coeffs_ptr[3 - i]; // 将源数组倒序拷贝到目标数组
    }

    // !! 关键步骤：释放由 dll_fit3 函数在DLL内部申请的内存
    dll_deleteCorrPara();

    // 6. 返回结果
    //    函数结束时，x_data和y_data指向的内存会由unique_ptr自动释放
    return result_coeffs;
}


/**
 * @brief  【新增实现】根据波数偏移校正激光波长。
 */
bool CalibrationModule::correctLaserWavelength(double currentLaserWavelength_nm,
    double measuredWavenumber_cm_inv,
    double targetWavenumber_cm_inv,
    double& correctedWavelength_nm_out)
{
    // 1. 定义物理常量
    // 用于波长(nm)和波数(cm??)之间转换的因子 (10^7 nm/cm)
    constexpr double WAVENUMBER_CONVERSION_FACTOR = 1.0e7;

    // 2. 输入有效性检查
    // 当前激光波长必须是正数才能转换为有效的波数
    if (currentLaserWavelength_nm <= 0)
    {
        return false; // 输入无效，计算失败
    }

    // 3. 核心计算
    // a. 将当前的激光波长转换为波数
    const double currentWavenumber = WAVENUMBER_CONVERSION_FACTOR / currentLaserWavelength_nm;

    // b. 在波数域进行线性偏移校正
    const double correctedWavenumber = currentWavenumber - measuredWavenumber_cm_inv + targetWavenumber_cm_inv;

    // 4. 输出有效性检查
    // 校正后的新波数必须是正数，否则无法转换为一个有物理意义的波长
    if (correctedWavenumber <= 0)
    {
        return false; // 计算结果无效（会导致除以零或波长为负），计算失败
    }

    // 5. 计算最终结果并通过输出参数返回
    // 将校正后的新波数转换回波长
    correctedWavelength_nm_out = WAVENUMBER_CONVERSION_FACTOR / correctedWavenumber;

    // 6. 返回成功状态
    return true;
}

/**
 * @brief 【新增实现】生成完整的波长轴数据。
 */
bool CalibrationModule::generateWavelengthAxis(double* wavelengthAxis_out,
    const std::array<double, 4>& coefficients,
    int pixelCount)
{
    // 安全性检查：确保输出指针不是空指针
    if (wavelengthAxis_out == nullptr)
    {
        return false;
    }

    // 外层循环：遍历每一个像素
    for (int i = 0; i < pixelCount; ++i)
    {
        // 在计算前将当前像素对应的波长值清零，以便累加
        wavelengthAxis_out[i] = 0.0;

        // 内层循环：应用多项式公式
        // 这个嵌套循环的逻辑与您提供的 XAxisData 函数完全一致
        for (size_t j = 0; j < coefficients.size(); ++j)
        {
            // wavelength += a_j * pixel^j
            wavelengthAxis_out[i] += coefficients[j] * pow(static_cast<double>(i), static_cast<double>(j));
        }
    }

    return true;
}

/**
 * @brief 【新增实现】根据指定范围截取X轴数据，并可选择进行单位转换。
 */
int CalibrationModule::cropAxisByRange(int mode_nm_or_cm,
    int inputSize,
    double laserWavelength_nm,
    double rangeLeft,
    double rangeRight,
    const double* fullAxis_nm,
    double* croppedAxis_out,
    int& startingIndex_out)
{
    // 安全性检查
    if (fullAxis_nm == nullptr || croppedAxis_out == nullptr)
    {
        return 0;
    }

    int resultSize = 0;
    constexpr double WAVENUMBER_CONVERSION_FACTOR = 1.0e7;

    // 遍历完整的输入轴数据
    for (int i = 0; i < inputSize; i++)
    {
        double currentX_value;

        // 步骤1：根据模式进行单位转换
        if (mode_nm_or_cm == 0) // 模式0：直接使用纳米(nm)单位
        {
            currentX_value = fullAxis_nm[i];
        }
        else // 模式非0：转换为拉曼位移(cm??)
        {
            // 检查输入有效性，防止除以零
            if (laserWavelength_nm <= 0 || fullAxis_nm[i] <= 0) {
                continue; // 跳过无效的数据点
            }
            currentX_value = WAVENUMBER_CONVERSION_FACTOR * ((1.0 / laserWavelength_nm) - (1.0 / fullAxis_nm[i]));
        }

        // 步骤2：判断是否在指定范围内
        if (currentX_value >= rangeLeft && currentX_value <= rangeRight)
        {
            // 如果是第一个找到的点，记录其在原始数组中的索引
            if (resultSize == 0)
            {
                startingIndex_out = i;
            }

            // 将符合条件的点存入输出数组
            croppedAxis_out[resultSize] = currentX_value;
            resultSize++;
        }
    }

    return resultSize; // 返回截取到的点的总数
}

/**
 * @brief 【新增实现】对功率校正数据进行线性拟合。
 */
LinearFitResult CalibrationModule::fitLinearPowerCalibration(const std::vector<PowerCalibrationPoint>& powerCalibrationPoints)
{
    LinearFitResult result;
    result.isValid = false;
    result.rSquared = 0.0;
    result.coefficients = { 0.0, 0.0 };

    const size_t numPoints = powerCalibrationPoints.size();

    // 1. 输入验证：线性拟合至少需要3个数据点（提供冗余度）
    if (numPoints < 3)
    {
        return result; // 返回无效结果
    }

    try
    {
        // 2. 计算统计量
        double sum_x = 0.0, sum_y = 0.0, sum_xx = 0.0, sum_xy = 0.0;

        for (const auto& point : powerCalibrationPoints)
        {
            const double x = point.percentage;
            const double y = point.powerValue;

            sum_x += x;
            sum_y += y;
            sum_xx += x * x;
            sum_xy += x * y;
        }

        const double n = static_cast<double>(numPoints);

        // 3. 使用最小二乘法计算线性拟合系数
        // 对于 y = a0 + a1 * x 的形式：
        // a1 = (n*Σxy - Σx*Σy) / (n*Σx? - (Σx)?)
        // a0 = (Σy - a1*Σx) / n

        const double denominator = n * sum_xx - sum_x * sum_x;

        // 检查是否存在完全垂直的情况（所有x值相同）
        if (std::abs(denominator) < 1e-12)
        {
            return result; // 返回无效结果
        }

        const double a1 = (n * sum_xy - sum_x * sum_y) / denominator;
        const double a0 = (sum_y - a1 * sum_x) / n;

        result.coefficients[0] = a0;
        result.coefficients[1] = a1;

        // 4. 计算R?相关系数评估拟合质量
        const double mean_y = sum_y / n;
        double ss_tot = 0.0;  // 总平方和
        double ss_res = 0.0;  // 残差平方和

        for (const auto& point : powerCalibrationPoints)
        {
            const double y_actual = point.powerValue;
            const double y_predicted = a0 + a1 * point.percentage;

            ss_tot += (y_actual - mean_y) * (y_actual - mean_y);
            ss_res += (y_actual - y_predicted) * (y_actual - y_predicted);
        }

        // R? = 1 - (SS_res / SS_tot)
        // 特殊处理：如果所有y值都相同，SS_tot为0
        if (std::abs(ss_tot) < 1e-12)
        {
            // 所有y值都相同的情况，如果拟合完美则R?=1，否则R?=0
            result.rSquared = (std::abs(ss_res) < 1e-12) ? 1.0 : 0.0;
        }
        else
        {
            result.rSquared = 1.0 - (ss_res / ss_tot);
            // 确保R?在合理范围内
            result.rSquared = std::max(0.0, std::min(1.0, result.rSquared));
        }

        // 5. 标记结果有效
        result.isValid = true;
    }
    catch (...)
    {
        // 任何计算异常都返回无效结果
        result.isValid = false;
        result.rSquared = 0.0;
        result.coefficients = { 0.0, 0.0 };
    }

    return result;
}
/**
 * @brief 【新增实现】根据百分比值计算对应的功率值。
 */
double CalibrationModule::calculatePowerFromPercentage(
    double percentage,
    const std::array<double, 2>& coefficients)
{
    // 简单的线性计算：power = a0 + a1 * percentage
    return coefficients[0] + coefficients[1] * percentage;
}