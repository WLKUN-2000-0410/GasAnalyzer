#include "CalibrationModule.h" // 引入我们设计的校正模块
#include <iostream>
#include <vector>
#include <iomanip>
#include <exception>

int main()
{
    try
    {
        // ====================================================================
        // 测试 1: fitThirdOrderPolynomial
        // ====================================================================
        std::cout << "--- Testing fitThirdOrderPolynomial ---" << std::endl;

        std::vector<CalibrationPoint> testData = {
            {117.500000, 811.531000}, {231.400000, 826.452000},
            {258.600000, 830.033000}, {318.000000, 837.761000},
            {349.700000, 842.465000}, {409.500000, 849.536000},
            {518.700000, 863.465000}, {634.900000, 878.062000},
            {693.100000, 885.387000}, {911.700000, 912.297000},
            {995.000000, 922.450000}, {1256.100000, 953.100000},
            {1362.100000, 965.779000}, {1842.000000, 1016.400000}
        };
        std::cout << "Input data contains " << testData.size() << " points." << std::endl;

        std::array<double, 4> coefficients = CalibrationModule::fitThirdOrderPolynomial(testData);

        std::cout << "\nCalculation successful!" << std::endl;
        std::cout << "Coefficients displayed in high-precision fixed-point notation:" << std::endl;
        std::cout << std::fixed << std::setprecision(20);
        std::cout << "b0=" << coefficients[0] << std::endl;
        std::cout << "b1=" << coefficients[1] << std::endl;
        std::cout << "b2=" << coefficients[2] << std::endl;
        std::cout << "b3=" << coefficients[3] << std::endl;


        // ====================================================================
        // 测试 2: generateWavelengthAxis
        // ====================================================================
        std::cout << "\n--- Testing generateWavelengthAxis ---" << std::endl;
        const int PIXEL_COUNT_T2 = 2048;
        double* wavelength_axis_buffer = new double[PIXEL_COUNT_T2];
        std::cout << "Generating wavelength axis for " << PIXEL_COUNT_T2 << " pixels..." << std::endl;
        bool axis_success = CalibrationModule::generateWavelengthAxis(wavelength_axis_buffer, coefficients, PIXEL_COUNT_T2);
        if (axis_success)
        {
            std::cout << "Axis generation successful! Displaying sample values:" << std::endl;
            std::cout << "Wavelength at Pixel[0]:    " << wavelength_axis_buffer[0] << std::endl;
            std::cout << "Wavelength at Pixel[1023]: " << wavelength_axis_buffer[1023] << std::endl;
            std::cout << "Wavelength at Pixel[2047]: " << wavelength_axis_buffer[2047] << std::endl;
        }
        else
        {
            std::cerr << "Error: Wavelength axis generation failed!" << std::endl;
        }
        // 注意：此处的 buffer 在测试完后立即释放了。后续测试需要重新生成。
        delete[] wavelength_axis_buffer;
        wavelength_axis_buffer = nullptr;


        // ====================================================================
        // 测试 3: correctLaserWavelength
        // ====================================================================
        std::cout << "\n--- Testing correctLaserWavelength ---" << std::endl;
        double current_laser = 740.5;
        double measured_peak = 1005.2;
        double target_peak = 1000.0;
        double new_corrected_laser;
        bool corr_success = CalibrationModule::correctLaserWavelength(current_laser, measured_peak, target_peak, new_corrected_laser);
        if (corr_success)
        {
            std::cout << "Laser correction successful! New laser wavelength is: " << new_corrected_laser << " nm" << std::endl;
        }
        else
        {
            std::cerr << "Error: Laser correction failed! Invalid input parameters." << std::endl;
        }


        // ====================================================================
        // 【新增】测试 4: cropAxisByRange
        // ====================================================================
        std::cout << "\n--- Testing cropAxisByRange ---" << std::endl;

        // 步骤1：准备输入数据
        const int PIXEL_COUNT_T4 = 2048;
        double* full_axis_t4 = new double[PIXEL_COUNT_T4];
        // 重新生成完整的波长轴，作为 crop 函数的输入
        CalibrationModule::generateWavelengthAxis(full_axis_t4, coefficients, PIXEL_COUNT_T4);

        // 步骤2：准备输出和参数
        // 为安全起见，输出buffer的大小应至少和输入buffer一样大
        double* cropped_axis_t4 = new double[PIXEL_COUNT_T4];
        int starting_index = 0;

        // 步骤3：使用您指定的参数调用截取函数
        std::cout << "Cropping axis to Raman shift range [0, 4000] cm-1..." << std::endl;
        int cropped_size = CalibrationModule::cropAxisByRange(
            1,                                    // mode_nm_or_cm: 1 = 拉曼位移模式
            PIXEL_COUNT_T4,                       // inputSize
            782.68368599999997,                   // laserWavelength_nm
            0.0,                                  // rangeLeft
            4000.0,                               // rangeRight
            full_axis_t4,                         // 输入的完整X轴
            cropped_axis_t4,                      // 用于接收结果的输出数组
            starting_index                        // 用于接收起始索引
        );

        // 步骤4：验证和打印结果
        if (cropped_size > 0)
        {
            std::cout << "Axis cropping successful! " << std::endl;
            std::cout << "  - Cropped data contains " << cropped_size << " points." << std::endl;
            std::cout << "  - Cropped data starts from original index: " << starting_index << std::endl;
            std::cout << "  - Displaying sample values from the CROPPED axis:" << std::endl;
            std::cout << "    - Cropped[0]: " << cropped_axis_t4[0] << " cm-1" << std::endl;
            std::cout << "    - Cropped[middle]: " << cropped_axis_t4[cropped_size / 2] << " cm-1" << std::endl;
            std::cout << "    - Cropped[last]: " << cropped_axis_t4[cropped_size - 1] << " cm-1" << std::endl;
        }
        else
        {
            std::cout << "No data points found within the specified range." << std::endl;
        }

        // 步骤5：释放为本次测试分配的所有内存
        delete[] full_axis_t4;
        delete[] cropped_axis_t4;

        // ====================================================================
        // 【新增】测试 5: fitLinearPowerCalibration & calculatePowerFromPercentage
        // ====================================================================
        std::cout << "\n--- Testing Power Calibration Functions ---" << std::endl;

        // 步骤1：准备功率校正测试数据
        std::vector<PowerCalibrationPoint> powerTestData = {
            {10.0, 5.2},    // 10% 对应 5.2 功率值
            {25.0, 12.8},   // 25% 对应 12.8 功率值
            {40.0, 20.1},   // 40% 对应 20.1 功率值
            {55.0, 27.9},   // 55% 对应 27.9 功率值
            {70.0, 35.0},   // 70% 对应 35.0 功率值
            {85.0, 42.5},   // 85% 对应 42.5 功率值
            {100.0, 50.0}   // 100% 对应 50.0 功率值
        };

        std::cout << "Input power calibration data contains " << powerTestData.size() << " points:" << std::endl;
        for (size_t i = 0; i < powerTestData.size(); ++i)
        {
            std::cout << "  Point " << (i + 1) << ": " << powerTestData[i].percentage
                << "% -> " << powerTestData[i].powerValue << " power units" << std::endl;
        }

        // 步骤2：执行线性拟合
        std::cout << "\nPerforming linear fitting..." << std::endl;
        LinearFitResult fitResult = CalibrationModule::fitLinearPowerCalibration(powerTestData);

        // 步骤3：验证拟合结果
        if (fitResult.isValid)
        {
            std::cout << "\nLinear fitting successful!" << std::endl;
            std::cout << std::fixed << std::setprecision(10);
            std::cout << "Fitting equation: Power = a0 + a1 * Percentage" << std::endl;
            std::cout << "  a0 (intercept) = " << fitResult.coefficients[0] << std::endl;
            std::cout << "  a1 (slope)     = " << fitResult.coefficients[1] << std::endl;
            std::cout << "  R? (correlation coefficient) = " << fitResult.rSquared << std::endl;

            // 步骤4：评估拟合质量
            if (fitResult.rSquared > 0.95)
            {
                std::cout << "  -> Excellent fit quality (R? > 0.95)!" << std::endl;
            }
            else if (fitResult.rSquared > 0.90)
            {
                std::cout << "  -> Good fit quality (R? > 0.90)" << std::endl;
            }
            else
            {
                std::cout << "  -> Warning: Moderate fit quality (R? <= 0.90)" << std::endl;
            }

            // 步骤5：测试功率计算功能
            std::cout << "\n--- Testing calculatePowerFromPercentage ---" << std::endl;

            // 测试一些典型的百分比值
            std::vector<double> testPercentages = { 0.0, 15.0, 30.0, 60.0, 75.0, 90.0, 100.0 };

            std::cout << "Testing power calculation for various percentages:" << std::endl;
            std::cout << std::fixed << std::setprecision(3);
            for (double percentage : testPercentages)
            {
                double calculatedPower = CalibrationModule::calculatePowerFromPercentage(
                    percentage, fitResult.coefficients);
                std::cout << "  " << std::setw(6) << percentage << "% -> "
                    << std::setw(8) << calculatedPower << " power units" << std::endl;
            }

            // 步骤6：验证拟合精度（用原始数据点进行回代验证）
            std::cout << "\n--- Validation: Comparing original vs calculated values ---" << std::endl;
            std::cout << "Percentage | Original Power | Calculated Power | Difference" << std::endl;
            std::cout << "-----------|----------------|------------------|------------" << std::endl;

            double maxError = 0.0;
            for (const auto& point : powerTestData)
            {
                double calculatedPower = CalibrationModule::calculatePowerFromPercentage(
                    point.percentage, fitResult.coefficients);
                double error = std::abs(calculatedPower - point.powerValue);
                maxError = std::max(maxError, error);

                std::cout << std::fixed << std::setprecision(1) << std::setw(10) << point.percentage << "% | ";
                std::cout << std::fixed << std::setprecision(3) << std::setw(14) << point.powerValue << " | ";
                std::cout << std::setw(16) << calculatedPower << " | ";
                std::cout << std::setw(10) << error << std::endl;
            }

            std::cout << "\nMaximum fitting error: " << std::fixed << std::setprecision(6) << maxError << " power units" << std::endl;
        }
        else
        {
            std::cerr << "Error: Linear power calibration fitting failed!" << std::endl;
            std::cerr << "  Possible reasons:" << std::endl;
            std::cerr << "  - Insufficient data points (< 3)" << std::endl;
            std::cerr << "  - All percentage values are identical" << std::endl;
            std::cerr << "  - Numerical calculation errors" << std::endl;
        }

        // 步骤7：边界条件测试
        std::cout << "\n--- Testing Edge Cases ---" << std::endl;

        // 测试数据不足的情况
        std::vector<PowerCalibrationPoint> insufficientData = {
            {10.0, 5.0}, {20.0, 10.0}  // 只有2个点
        };
        LinearFitResult edgeResult = CalibrationModule::fitLinearPowerCalibration(insufficientData);
        if (!edgeResult.isValid)
        {
            std::cout << "? Correctly handled insufficient data case (< 3 points)" << std::endl;
        }
        else
        {
            std::cout << "? Warning: Should reject insufficient data!" << std::endl;
        }

        // 测试所有百分比相同的情况
        std::vector<PowerCalibrationPoint> identicalPercentage = {
            {50.0, 10.0}, {50.0, 15.0}, {50.0, 20.0}  // 相同的百分比
        };
        LinearFitResult identical_result = CalibrationModule::fitLinearPowerCalibration(identicalPercentage);
        if (!identical_result.isValid)
        {
            std::cout << "? Correctly handled identical percentage values case" << std::endl;
        }
        else
        {
            std::cout << "? Warning: Should reject identical percentage values!" << std::endl;
        }

        std::cout << "\nPower calibration testing completed!" << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << "\n--- AN ERROR OCCURRED ---" << std::endl;
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    std::cout << "\nPress Enter to exit..." << std::endl;
    std::cin.get();
    return 0;
}