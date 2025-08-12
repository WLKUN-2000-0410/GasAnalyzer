//#include <iostream>
//#include <fstream>
//#include <vector>
//#include <iomanip>
//#include <chrono>
//
//// 只需要包含我们封装好的新头文件
//#include "DataProcessor.h"
//
//// 辅助函数：从文件中导入数据 (与之前版本相同)
//bool importData(const std::string& filename, std::vector<double>& x, std::vector<double>& y) {
//    std::ifstream infile(filename);
//    if (!infile.is_open()) {
//        std::cerr << "错误: 无法打开文件 " << filename << std::endl;
//        return false;
//    }
//
//    double a, b;
//    while (infile >> a >> b) {
//        x.push_back(a);
//        y.push_back(b);
//    }
//    infile.close();
//
//    if (x.empty() || y.empty()) {
//        std::cerr << "错误: 文件中没有加载到数据" << std::endl;
//        return false;
//    }
//
//    return true;
//}
//
//
//int main() {
//    // --- 1. 加载数据 ---
//    std::vector<double> wavenumber, intensity;
//    if (!importData("Test-txt/5ppm变压器.txt", wavenumber, intensity)) {
//        std::cin.get();
//        return -1;
//    }
//
//    // --- 2. 准备调用接口 ---
//    // 定义必要的输入参数
//    double target_peak = 1561.0;
//
//    // 准备接收输出结果的变量
//    std::vector<double> corrected_intensity;
//    double optimal_fc = 0.0;
//    PeakInfo resulting_peak;
//
//    std::cout << "正在调用 SpectrumProcessor::correctBaselineAndFindPeak 接口..." << std::endl;
//
//    // 开始计时
//    auto start = std::chrono::high_resolution_clock::now();
//
//    // --- 3. 调用核心函数 ---
//    // 修改之处：通过类名调用静态方法
//    bool success = SpectrumProcessor::correctBaselineAndFindPeak(
//        wavenumber,
//        intensity,
//        target_peak,
//        corrected_intensity,
//        optimal_fc,
//        resulting_peak
//    );
//
//    // 结束计时
//    auto end = std::chrono::high_resolution_clock::now();
//    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
//
//    std::cout << "接口执行耗时: " << duration.count() << " 毫秒" << std::endl;
//    std::cout << "----------------------------------------" << std::endl;
//
//    // --- 4. 显示结果 (与之前版本相同) ---
//    if (success) {
//        std::cout << "计算成功!" << std::endl;
//        std::cout << std::fixed << std::setprecision(6); // 设置输出精度
//        std::cout << "找到的最优fc值: " << optimal_fc << std::endl;
//        std::cout << "\n--- 峰信息 ---" << std::endl;
//        std::cout << "峰序号: " << resulting_peak.peak_number << std::endl;
//        std::cout << "峰位置: " << std::setprecision(4) << resulting_peak.position << std::endl;
//        std::cout << "峰高度: " << resulting_peak.height << std::endl;
//        std::cout << "峰宽度: " << resulting_peak.width << std::endl;
//        std::cout << "峰面积: " << resulting_peak.area << std::endl;
//        std::cout << "----------------------------------------" << std::endl;
//        std::cout << "校正后的光谱数据点数量: " << corrected_intensity.size() << std::endl;
//
//    }
//    else {
//        std::cout << "计算失败: 未能找到最优fc或最终峰拟合失败。" << std::endl;
//    }
//
//    std::cout << "\n按 Enter 键退出...";
//    std::cin.get();
//    return 0;
//}
