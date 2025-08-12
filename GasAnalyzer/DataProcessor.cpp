#include "DataProcessor.h"

// 包含MATLAB Coder生成的必要头文件
#include "beads.h"
#include "peakfit1.h"
#include "Opt_fc.h"
#include "coder_array.h"
#include "zolix_cal_fit.h"
// 静态方法的实现
bool SpectrumProcessor::correctBaselineAndFindPeak(
    const std::vector<double>& wavenumbers,
    const std::vector<double>& intensities,
    double target_peak_pos,
    std::vector<double>& corrected_intensity,
    double& optimal_fc,
    PeakInfo& peak_info,
    double fc_min,
    double fc_max,
    double fc_step,
    double window_size)
{
    // --- 1. 输入验证 ---
    if (wavenumbers.empty() || intensities.empty() || wavenumbers.size() != intensities.size()) {
        return false;
    }

    // --- 2. 内部参数设置 (与之前版本相同) ---
    const double AMP = 0.8;
    const double LAM0 = 0.5 * AMP;
    const double LAM1 = 5.0 * AMP;
    const double LAM2 = 4.0 * AMP;
    const double D_PARAM = 1.0;
    const double R_PARAM = 6.0;
    const int MIN_POINTS_FOR_OPT = 5;

    // --- 3. 数据准备 (将std::vector转换为coder::array) ---
    coder::array<double, 1U> y_coder;
    y_coder.set_size(intensities.size());
    for (size_t i = 0; i < intensities.size(); ++i) {
        y_coder[i] = intensities[i];
    }

    // --- 4. 核心算法: 寻找最优fc值 ---
    std::vector<double> H_vec, x_fc_vec;
    double fc_opt_found = 0.0;

    const int num_steps = static_cast<int>((fc_max - fc_min) / fc_step) + 1;
    for (int i = 0; i < num_steps; ++i) {
        double fc = fc_min + i * fc_step;

        // 调用beads算法
        coder::array<double, 1U> y1, f1;
        double cost[30] = { 0 };
        beads(y_coder, D_PARAM, fc, R_PARAM, LAM0, LAM1, LAM2, y1, f1, cost);

        // 构造信号矩阵 [wavenumber, y1]
        coder::array<double, 2U> signal;
        signal.set_size(y1.size(0), 2);
        for (int j = 0; j < y1.size(0); ++j) {
            signal[j] = wavenumbers[j];
            signal[j + signal.size(0)] = y1[j];
        }

        // 调用peakfit1进行峰拟合
        double FitResults_data[50] = { 0 };
        int FitResults_size[2] = { 0, 0 };
        peakfit1(signal, target_peak_pos, window_size, FitResults_data, FitResults_size);

        // 存储结果
        if (FitResults_size[0] > 0 && FitResults_size[1] >= 3) {
            H_vec.push_back(FitResults_data[2]); // 峰高
            x_fc_vec.push_back(fc);
        }
        else {
            H_vec.push_back(0.0);
            x_fc_vec.push_back(fc);
        }

        // 如果数据点足够，则开始寻找最优fc
        if (x_fc_vec.size() > MIN_POINTS_FOR_OPT) {
            coder::array<double, 2U> z;
            z.set_size(H_vec.size(), 2);
            for (size_t k = 0; k < H_vec.size(); ++k) {
                z[k] = x_fc_vec[k];
                z[k + z.size(0)] = H_vec[k];
            }
            fc_opt_found = Opt_fc(z);
        }

        if (fc_opt_found != 0.0) {
            break; // 找到最优值，提前退出循环
        }
    }

    // --- 5. 使用最优fc进行最终计算并填充输出参数 ---
    if (fc_opt_found == 0.0) {
        // 如果循环结束仍未找到最优fc，则认为处理失败
        return false;
    }

    // 将找到的最优值赋给输出参数
    optimal_fc = fc_opt_found;

    // 使用最优fc_opt再次运行beads，得到最终的校正后光谱
    coder::array<double, 1U> y1_final, f1_final;
    double cost_final[30] = { 0 };
    beads(y_coder, D_PARAM, optimal_fc, R_PARAM, LAM0, LAM1, LAM2, y1_final, f1_final, cost_final);

    // 填充校正后的数据
    corrected_intensity.resize(y1_final.size(0));
    for (int i = 0; i < y1_final.size(0); ++i) {
        corrected_intensity[i] = y1_final[i];
    }

    // 构造最终的信号矩阵
    coder::array<double, 2U> signal_final;
    signal_final.set_size(y1_final.size(0), 2);
    for (int i = 0; i < y1_final.size(0); ++i) {
        signal_final[i] = wavenumbers[i];
        signal_final[i + signal_final.size(0)] = y1_final[i];
    }

    // 最后一次运行peakfit1得到最终的峰信息
    double FitResults_data_final[50] = { 0 };
    int FitResults_size_final[2] = { 0, 0 };
    peakfit1(signal_final, target_peak_pos, window_size, FitResults_data_final, FitResults_size_final);

    // 填充峰信息结构体
    if (FitResults_size_final[0] > 0 && FitResults_size_final[1] >= 5) {
        peak_info.peak_number = static_cast<int>(FitResults_data_final[0]);
        peak_info.position = FitResults_data_final[1];
        peak_info.height = FitResults_data_final[2];
        peak_info.width = FitResults_data_final[3];
        peak_info.area = FitResults_data_final[4];
        return true; // 成功获取所有信息
    }
    else {
        // 虽然找到了最优fc，但最终的峰拟合失败了
        return false;
    }
}

// --- 2. 实现 谱线平滑 ---
SpectrumData SpectrumProcessor::smoothSpectrum(const SpectrumData& inputSpectrum, int degree)
{
	// 如果输入为空，直接返回空的vector
	if (inputSpectrum.empty()) {
		return{};
	}

	// 准备输出缓冲区：创建一个和输入大小相同的vector
	SpectrumData smoothedSpectrum(inputSpectrum.size());

	// 获取输入和输出的原始指针和大小，以匹配C库的接口
	const double* inputPtr = inputSpectrum.data();
	double* outputPtr = smoothedSpectrum.data();
	int size = static_cast<int>(inputSpectrum.size());

	// C库的 dll_SG_Smooth 函数第一个参数不是 const，但我们保证不修改输入数据，
	// 因此这里使用 const_cast 是在这种场景下的标准做法。
	dll_SG_Smooth(const_cast<double*>(inputPtr), size, degree, outputPtr);

	return smoothedSpectrum;
}

SpectrumData SpectrumProcessor::correctBaselineGlobal(
    const SpectrumData& inputIntensities,
    int iterations)
{
    // 如果输入为空，直接返回一个空的vector
    if (inputIntensities.empty()) {
        return {};
    }

    const int pointCount = static_cast<int>(inputIntensities.size());
    const double* inputPtr = inputIntensities.data();

    // 1. 创建一个临时缓冲区，用于接收C库计算出的“基线”
    double* baselineCurve = new double[pointCount];

    // 2. 调用外部C库函数，获取基线
    //    C库的 dll_baseline_correct 函数第一个参数不是 const，但我们知道它不会修改输入数据，
    //    因此这里使用 const_cast 是在这种场景下的标准做法。
    dll_baseline_correct(const_cast<double*>(inputPtr), pointCount, iterations, baselineCurve);

    // 3. 创建最终要返回的、用于存储“校正后数据”的vector
    SpectrumData correctedIntensities(pointCount);

    // 4. [关键修正] 遍历所有点，用原始数据减去基线，得到真正的校正后数据
    for (int i = 0; i < pointCount; ++i) {
        correctedIntensities[i] = inputIntensities[i] - baselineCurve[i];
    }

    // 5. 释放临时缓冲区的内存，防止内存泄漏
    delete[] baselineCurve;
    baselineCurve = nullptr;

    // 6. 返回真正被校正过的光谱数据
    return correctedIntensities;
}

// --- [新增] 手动寻峰的实现 ---
bool SpectrumProcessor::findPeakManual(
    const Spectrum& spectrum,
    double targetPosition,
    PeakInfo& outPeak,
    double intensityThreshold,
    double prominenceThreshold)
{
    // 1. 输入验证
    if (spectrum.DataX.empty() || spectrum.DataX.size() != spectrum.DataY.size()) {
        // 如果数据为空或X/Y轴点数不匹配，则无法处理
        return false;
    }

    // 2. 准备传递给C库的数据
    // 根据我们分析的案例，C库需要一个特殊的数组格式：[X1, X2, ..., Xn, Y1, Y2, ..., Yn]
    const int pointCount = static_cast<int>(spectrum.DataX.size());
    const int arraySize = pointCount * 2;
    double* data = new double[arraySize];

    // 填充X轴数据
    for (int i = 0; i < pointCount; ++i) {
        data[i] = spectrum.DataX[i];
    }
    // 填充Y轴数据
    for (int i = 0; i < pointCount; ++i) {
        data[i + pointCount] = spectrum.DataY[i];
    }

    // 3. 准备输出参数
    double peakXY_result[4] = { 0 }; // 用于接收C库返回的峰信息
    double flag = -1.0;            // 用于接收C库返回的状态标志, 初始化为失败状态

    // 4. 调用外部C库函数
    // 注意：numDimensions 参数根据案例传递的是数组总大小 (pointCount * 2)
    dll_markPeak(data, arraySize, targetPosition, intensityThreshold, prominenceThreshold, peakXY_result, &flag);

    // 5. 释放动态分配的内存，防止内存泄漏
    delete[] data;
    data = nullptr;

    // 6. 检查操作是否成功
    // 根据案例，flag不为-1或某些特定值时表示成功
    if (flag != -1.0) {
        // 7. 如果成功，将C库返回的数组结果填充到C++的PeakInfo结构体中
        outPeak.position = peakXY_result[0]; // 峰位
        outPeak.height = peakXY_result[1]; // 峰高
        outPeak.width = peakXY_result[2]; // 峰宽
        outPeak.area = peakXY_result[3]; // 峰面积
        // (可以根据需要添加peak_number的赋值)
        return true;
    }
    else {
        // 如果flag表示失败，则直接返回false
        return false;
    }
}

std::vector<PeakInfo> SpectrumProcessor::findPeaksAuto(
    const Spectrum& spectrum,
    double intensityThreshold,
    double prominenceThreshold)
{
    // 1. 输入验证
    if (spectrum.DataX.empty() || spectrum.DataX.size() != spectrum.DataY.size()) {
        return {}; // 返回一个空的vector
    }

    // 2. 准备传递给C库的数据
    const int pointCount = static_cast<int>(spectrum.DataX.size());
    const int arraySize = pointCount * 2;
    double* data = new double[arraySize];
    for (int i = 0; i < pointCount; ++i) {
        data[i] = spectrum.DataX[i];
    }
    for (int i = 0; i < pointCount; ++i) {
        data[i + pointCount] = spectrum.DataY[i];
    }

    // 3. 准备接收结果的变量
    double peakCount = 0;

    // 4. 调用外部C库函数
    double* peakInfo_C_Array = dll_findPeaksG(data, arraySize, intensityThreshold, prominenceThreshold, &peakCount);

    // 5. 释放输入数据所用的内存
    delete[] data;
    data = nullptr;

    // 6. 将C库返回的原始数组解析并存入C++的vector中
    std::vector<PeakInfo> foundPeaks;
    if (peakCount > 0 && peakInfo_C_Array != nullptr) {
        // 预分配内存以提高效率
        foundPeaks.reserve(static_cast<size_t>(peakCount));

        for (int i = 0; i < static_cast<int>(peakCount); ++i) {
            PeakInfo currentPeak;
            currentPeak.peak_number = i + 1; // 我们可以自己生成序号
            currentPeak.position = peakInfo_C_Array[i * 7 + 1];
            currentPeak.height = peakInfo_C_Array[i * 7 + 2];
            currentPeak.width = peakInfo_C_Array[i * 7 + 3];
            currentPeak.area = peakInfo_C_Array[i * 7 + 4];
            foundPeaks.push_back(currentPeak);
        }
    }

    // 7. [关键] 调用专用函数释放C库为peakInfo_C_Array分配的内存
    dll_deletePeakInfo();

    // 8. 返回包含所有找到的峰的vector
    return foundPeaks;
}


bool SpectrumProcessor::calculateFwhmAndArea(
    const Spectrum& spectrum,
    const std::vector<double>& peakPositions,
    std::vector<FwhmAreaResult>& outResults)
{
    // --- 1. 输入验证 ---
    // 检查光谱数据和峰位列表是否为空
    if (spectrum.DataX.empty() || spectrum.DataX.size() != spectrum.DataY.size() || peakPositions.empty()) {
        return false;
    }

    // --- 2. 准备光谱数据 ---
    // C库需要一个XY数据交错的数组: [X1, X2, ..., Xn, Y1, Y2, ..., Yn]
    const int pointCount = static_cast<int>(spectrum.DataX.size());
    const int spectrumArraySize = pointCount * 2;
    double* spectrumData = new double[spectrumArraySize];
    // 填充X轴数据
    for (int i = 0; i < pointCount; ++i) {
        spectrumData[i] = spectrum.DataX[i];
    }
    // 填充Y轴数据
    for (int i = 0; i < pointCount; ++i) {
        spectrumData[i + pointCount] = spectrum.DataY[i];
    }

    // --- 3. 准备峰位数据 ---
    // C库需要一个包含所有峰位X值的简单数组
    const int peakCount = static_cast<int>(peakPositions.size());
    double* peaksData = new double[peakCount];
    for (int i = 0; i < peakCount; ++i) {
        peaksData[i] = peakPositions[i];
    }

    // --- 4. 准备接收C库返回值的变量 ---
    double flag = -1.0; // 用于接收状态标志，初始化为失败状态

    // --- 5. 调用外部C库函数 ---
    double* results_C_Array = dll_calFwhmArea(spectrumData, spectrumArraySize, peaksData, peakCount, flag);

    // --- 6. 释放为输入准备的内存 ---
    // 输入数据已经被C库函数使用完毕，可以安全释放
    delete[] spectrumData;
    spectrumData = nullptr;
    delete[] peaksData;
    peaksData = nullptr;

    // --- 7. 检查操作是否成功并解析结果 ---
    bool success = (flag != -1.0 && results_C_Array != nullptr);
    if (success) {
        // 清空并预留输出vector的空间，以提高效率
        outResults.clear();
        outResults.reserve(peakCount);

        // 根据头文件注释，返回的数组格式为：前半部分是半高宽，后半部分是峰面积
        for (int i = 0; i < peakCount; ++i) {
            FwhmAreaResult currentResult;
            currentResult.fwhm = results_C_Array[i];             // 从前半部分读取半高宽
            currentResult.area = results_C_Array[i + peakCount]; // 从后半部分读取峰面积
            outResults.push_back(currentResult);
        }
    }

    // --- 8. [关键步骤] 释放C库为输出结果分配的内存 ---
    // 必须调用其配对的删除函数，否则会导致内存泄漏
    if (results_C_Array != nullptr) {
        dll_deleteFwhmArea();
    }

    // --- 9. 返回操作状态 ---
    return success;
}
