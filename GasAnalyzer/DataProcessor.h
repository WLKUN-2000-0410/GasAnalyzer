#ifndef SPECTRUM_PROCESSOR_H
#define SPECTRUM_PROCESSOR_H

#include <vector>
#include <string>

//存储采集数据
using SpectrumData = std::vector<double>;    //Y轴数据

// 用于存储峰值信息的结构体
struct PeakInfo {
    int    peak_number{ 0 };    // 峰的序号
    double position{ 0.0 };     // 峰位 (频移)
    double height{ 0.0 };       // 峰高
    double width{ 0.0 };        // 半高宽 (线宽)
    double area{ 0.0 };         // 峰面积
};
struct Spectrum {
    std::vector<double> DataX; // X轴数据
    std::vector<double> DataY; // Y轴数据
};
// [新增] 用于返回独立的半高宽和面积计算结果的结构体
struct FwhmAreaResult {
    double fwhm{ 0.0 }; // 计算出的半高宽
    double area{ 0.0 }; // 计算出的峰面积
};
/**
 * @class SpectrumProcessor
 * @brief 一个静态工具类，封装了光谱处理算法。
 */
class SpectrumProcessor
{
public:
    /**
     * @brief 对光谱数据执行BEADS基线校正，并直接提取峰值信息。
     * @note 这是一个原子操作，封装了我们之前开发的完整算法。
     * @param wavenumbers 光谱的X轴数据 (波数)。
     * @param intensities 光谱的Y轴数据 (光强)。
     * @param target_peak_pos 我们关心的特征峰的大致位置。
     * @param corrected_intensity [输出] 校正基线后的光谱数据。
     * @param optimal_fc [输出] 算法找到的最优fc参数值。
     * @param peak_info [输出] 最终拟合得到的峰信息。
     * @param fc_min [可选] fc参数的搜索下限。
     * @param fc_max [可选] fc参数的搜索上限。
     * @param fc_step [可选] fc参数的搜索步长。
     * @param window_size [可选] peakfit函数寻找峰值时使用的窗口大小。
     * @return 如果操作成功，返回true；否则返回false。
     */
    static bool correctBaselineAndFindPeak(
        // 必需的输入参数
        const std::vector<double>& wavenumbers,
        const std::vector<double>& intensities,
        double target_peak_pos,

        // 输出参数
        std::vector<double>& corrected_intensity,
        double& optimal_fc,
        PeakInfo& peak_info,

        // 可选的输入参数 (带默认值)
        double fc_min = 0.01,
        double fc_max = 0.2,
        double fc_step = 0.002,
        double window_size = 10.0
    );

    /**
    * @brief (全局) 对整个光谱数据执行多项式基线拟合。
    * @details 这是对外部 zolix_cal_fit 库中 dll_baseline_correct 函数的封装。
    * @param inputIntensities 输入的光谱Y轴数据。
    * @param iterations 拟合迭代次数，次数越多，基线越平滑。
    * @return 扣除全局基线后的光谱Y轴数据。
    */
    static SpectrumData correctBaselineGlobal(
        const SpectrumData& inputIntensities,
        int iterations = 10
    );

    /**
     * @brief [新增] 自动在整个光谱上寻找所有满足条件的峰。
     * @details 这是对外部 zolix_cal_fit 库中 dll_findPeaksG 函数的封装。
     * @param spectrum 包含X和Y轴数据的输入光谱。
     * @param intensityThreshold 强度阈值，只有高于此值的峰才会被考虑。
     * @param prominenceThreshold 突起度阈值，衡量一个峰相对于周围背景的显著程度。
     * @return 返回一个包含所有找到的峰的信息的向量 (std::vector<PeakInfo>)。
     */
    static std::vector<PeakInfo> findPeaksAuto(
        const Spectrum& spectrum,
        double intensityThreshold,
        double prominenceThreshold
    );

    /**
     * @brief [新增] 在指定的大致位置附近，精确寻找一个峰。
     * @details 这是对外部 zolix_cal_fit 库中 dll_markPeak 函数的封装。
     * @param spectrum 包含X和Y轴数据的输入光谱。
     * @param targetPosition 我们关心的特征峰的大致X轴位置。
     * @param outPeak [输出] 用于接收找到的峰的详细信息。
     * @param intensityThreshold [可选] 强度阈值。
     * @param prominenceThreshold [可选] 突起度阈值。
     * @return 如果在指定位置附近成功找到一个峰，返回true。
     */
    static bool findPeakManual(
        const Spectrum& spectrum,
        double targetPosition,
        PeakInfo& outPeak,
        double intensityThreshold = 0.0,
        double prominenceThreshold = 0.0
    );


    /**
	* @brief 对光谱数据执行平滑算法 (例如：移动平均法)。
	* @param inputSpectrum 输入的光谱。
	* @return 平滑处理后的光谱。
	*/
    static SpectrumData smoothSpectrum(const SpectrumData& inputSpectrum, int degree);

    /**
     * @brief [新增] 为一组已知的峰位计算其半高宽和峰面积。
     * @details 这是对外部 zolix_cal_fit 库中 dll_calFwhmArea 函数的封装。
     * @param spectrum 包含X和Y轴数据的输入光谱。
     * @param peakPositions 包含所有待计算峰的X轴位置的向量。
     * @param outResults [输出] 用于接收计算结果的向量。
     * @return 如果操作成功，返回true。
     */
    static bool calculateFwhmAndArea(
        const Spectrum& spectrum,
        const std::vector<double>& peakPositions,
        std::vector<FwhmAreaResult>& outResults
    );


private:
    // 将构造函数设为私有，确保这是一个纯静态工具类。
    SpectrumProcessor() = default;
};

#endif // SPECTRUM_PROCESSOR_H

