//#include <iostream>
//#include <vector>
//
//// 包含我们重构后的文件管理器头文件
//#include "FileManager.h"
//
//int main() {
//    std::cout << "--- Main05_FileManager 测试程序 ---" << std::endl;
//
//    // --- 1. 测试加载功能 ---
//    std::cout << "[1. 正在从文件加载光谱...]" << std::endl;
//
//    // 创建一个Spectrum对象，用于接收加载的数据
//    Spectrum loadedSpectrum;
//    const std::string inputFile = "Series1.txt";
//
//    // 调用加载函数
//    if (FileManager::loadSpectrum(inputFile, loadedSpectrum)) {
//        std::cout << inputFile << ": "<<loadedSpectrum.DataX.size() << std::endl;
//
//        // --- 2. 测试保存功能 (如果加载成功) ---
//        std::cout << "\n[2. 正在将加载的数据保存到新文件...]" << std::endl;
//
//        // a) 保存为 .txt 格式
//        const std::string outputFileTxt = "loaded_data_output.txt";
//        if (FileManager::saveSpectrum(outputFileTxt, loadedSpectrum)) {
//            std::cout << "成功: 数据已保存到 \"" << outputFileTxt << "\"" << std::endl;
//        }
//        else {
//            std::cout << "error01" << std::endl;
//        }
//
//        // b) 保存为 .csv 格式
//        const std::string outputFileCsv = "loaded_data_output.csv";
//        if (FileManager::saveSpectrum(outputFileCsv, loadedSpectrum)) {
//            std::cout << "成功: 数据已保存到 \"" << outputFileCsv << "\"" << std::endl;
//        }
//        else {
//			std::cout << "error02" << std::endl;
//        }
//
//    }
//    else {
//		std::cout << "error03" << std::endl;
//    }
//
//    std::cout << "\n测试完成，按 Enter 键退出...";
//    std::cin.get();
//    return 0;
//}