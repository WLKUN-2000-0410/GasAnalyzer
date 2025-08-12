//#include <iostream>
//#include <vector>
//#include <iomanip>
//#include <numeric> // 用于 std::iota 生成序列
//
//// 包含我们项目中的核心模块头文件
//#include "FileManager.h"
//#include "Dataprocessor.h"
//
//int main() {
//    std::cout << "--- Main07-DataProcess 测试程序 (仅测试平滑功能) ---" << std::endl;
//
//    // --- 1. 使用 FileManager 加载原始光谱数据 (Y轴) ---
//    std::cout << "\n[1. 加载数据]" << std::endl;
//    SpectrumData raw_intensities;
//    const std::string input_filename = "Series1.txt";
//
//    if (!FileManager::loadSpectrum(input_filename, raw_intensities)) {
//        std::cerr << "加载文件 " << input_filename << " 失败!" << std::endl;
//        std::cin.get();
//        return -1;
//    }
//    std::cout << "从 " << input_filename << " 成功加载 " << raw_intensities.size() << " 个数据点。" << std::endl;
//
//    // --- 2. 调用数据平滑算法 ---
//    std::cout << "\n[2. 执行数据平滑]" << std::endl;
//    const int smoothing_degree = 3; // 您可以根据需要调整平滑次数
//    SpectrumData smoothed_intensities = SpectrumProcessor::smoothSpectrum(raw_intensities, smoothing_degree);
//
//    if (smoothed_intensities.empty()) {
//        std::cerr << "数据平滑失败，返回了空数据。" << std::endl;
//    }
//    else {
//        std::cout << "数据平滑成功，平滑次数: " << smoothing_degree << std::endl;
//    }
//
//    // --- 3. 导出原始数据与平滑后数据以便对比 ---
//    std::cout << "\n[3. 导出结果用于对比]" << std::endl;
//
//    // 为了方便在Excel中绘图对比，我们创建一个简单的X轴
//    std::vector<double> x_axis(raw_intensities.size());
//    std::iota(x_axis.begin(), x_axis.end(), 1.0); // 生成从1开始的序列: 1, 2, 3...
//
//    // 准备要导出的两条曲线
//    std::vector<NamedSpectrum> spectra_to_export;
//    spectra_to_export.push_back({ "X_Axis", x_axis });
//    spectra_to_export.push_back({ "Raw_Intensity", raw_intensities });
//    spectra_to_export.push_back({ "Smoothed_Intensity", smoothed_intensities });
//
//    const std::string output_filename = "smoothing_results.csv";
//    if (FileManager::exportSpectraAsCsv(output_filename, spectra_to_export)) {
//        std::cout << "已将原始数据和平滑后数据成功导出至 " << output_filename << std::endl;
//        std::cout << "您可以用Excel等软件打开此文件进行绘图对比。" << std::endl;
//    }
//    else {
//        std::cerr << "导出文件失败!" << std::endl;
//    }
//
//    std::cout << "\n测试完成，按 Enter 键退出...";
//    std::cin.get();
//    return 0;
//}