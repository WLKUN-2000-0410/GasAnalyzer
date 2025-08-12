//#include <opencv2/opencv.hpp> // 引入OpenCV主头文件
//#include <vector>
//#include <string>
//#include <algorithm> // 用于 std::minmax_element
//#include <iostream>  // 用于 std::cerr
//#include <iomanip>   // 用于 std::setprecision
//#include <sstream>   // 用于 std::stringstream
//#include "FileManager.h"
//// 假设 Spectrum 结构体已在别处定义
//// struct Spectrum {
////     std::vector<double> DataX;
////     std::vector<double> DataY;
//// };
//
///**
// * @brief 使用OpenCV绘制光谱曲线。
// * @param spectrum 包含X轴和Y轴数据的光谱。
// */
//void plotSpectrum(const Spectrum& spectrum)
//{
//    // --- 1. 输入验证 ---
//    if (spectrum.DataX.empty() || spectrum.DataX.size() != spectrum.DataY.size()) {
//        std::cerr << "错误 [plotSpectrum]: 光谱数据为空或X/Y轴不匹配，无法绘制。" << std::endl;
//        return;
//    }
//
//    // --- 2. 图像和绘图区域设置 ---
//    const int img_width = 1400;
//    const int img_height = 600;
//    const int margin = 60; // 图像边缘与坐标轴的间距
//
//    // 创建一个三通道的白色画布 (CV_8UC3)
//    cv::Mat plot_img(img_height, img_width, CV_8UC3, cv::Scalar(255, 255, 255));
//
//    // --- 3. 确定数据范围 ---
//    // [已修正] 使用兼容旧版C++的 std::pair 写法
//    auto x_result = std::minmax_element(spectrum.DataX.begin(), spectrum.DataX.end());
//    auto y_result = std::minmax_element(spectrum.DataY.begin(), spectrum.DataY.end());
//    double min_x = *x_result.first;
//    double max_x = *x_result.second;
//    double min_y = *y_result.first;
//    double max_y = *y_result.second;
//
//
//    // 为了美观，给Y轴范围增加一点缓冲
//    double y_range = max_y - min_y;
//    if (y_range < 1e-9) { // 防止除以零
//        y_range = 1.0;
//    }
//    max_y += y_range * 0.1;
//    min_y -= y_range * 0.1;
//
//
//    // --- 4. 绘制坐标轴 ---
//    cv::Scalar axis_color(0, 0, 0); // 黑色
//    int axis_thickness = 2;
//
//    // X轴 (水平线)
//    cv::line(plot_img, cv::Point(margin, img_height - margin), cv::Point(img_width - margin, img_height - margin), axis_color, axis_thickness);
//    // Y轴 (垂直线)
//    cv::line(plot_img, cv::Point(margin, img_height - margin), cv::Point(margin, margin), axis_color, axis_thickness);
//
//    // --- 5. [已修改] 绘制更精细的坐标轴刻度和标签 ---
//    const int num_ticks = 10; // 定义主刻度数量
//    double plot_width = img_width - 2 * margin;
//    double plot_height = img_height - 2 * margin;
//
//    // 绘制 X 轴刻度
//    for (int i = 0; i <= num_ticks; ++i) {
//        int x_pos = static_cast<int>(margin + i * (plot_width / num_ticks));
//        double tick_val = min_x + i * ((max_x - min_x) / num_ticks);
//        // 绘制刻度短线
//        cv::line(plot_img, cv::Point(x_pos, img_height - margin), cv::Point(x_pos, img_height - margin + 5), axis_color, 1);
//        // 绘制刻度标签
//        std::stringstream ss;
//        ss << std::fixed << std::setprecision(1) << tick_val;
//        cv::putText(plot_img, ss.str(), cv::Point(x_pos - 15, img_height - margin + 25), cv::FONT_HERSHEY_SIMPLEX, 0.4, axis_color, 1);
//    }
//
//    // 绘制 Y 轴刻度
//    for (int i = 0; i <= num_ticks; ++i) {
//        int y_pos = static_cast<int>((img_height - margin) - i * (plot_height / num_ticks));
//        double tick_val = min_y + i * ((max_y - min_y) / num_ticks);
//        // 绘制刻度短线
//        cv::line(plot_img, cv::Point(margin, y_pos), cv::Point(margin - 5, y_pos), axis_color, 1);
//        // 绘制刻度标签
//        std::stringstream ss;
//        ss << std::fixed << std::setprecision(0) << tick_val;
//        cv::putText(plot_img, ss.str(), cv::Point(margin - 55, y_pos + 5), cv::FONT_HERSHEY_SIMPLEX, 0.4, axis_color, 1);
//    }
//
//
//    // --- 6. 绘制光谱曲线 ---
//    cv::Scalar curve_color(0, 0, 255); // 红色 (BGR顺序)
//    int curve_thickness = 1; // [已修改] 曲线更细一些
//
//    for (size_t i = 1; i < spectrum.DataX.size(); ++i) {
//        // 将前一个点的数据坐标转换为像素坐标
//        cv::Point p1;
//        p1.x = static_cast<int>(margin + (spectrum.DataX[i - 1] - min_x) / (max_x - min_x) * plot_width);
//        p1.y = static_cast<int>((img_height - margin) - (spectrum.DataY[i - 1] - min_y) / (max_y - min_y) * plot_height);
//
//        // 将当前点的数据坐标转换为像素坐标
//        cv::Point p2;
//        p2.x = static_cast<int>(margin + (spectrum.DataX[i] - min_x) / (max_x - min_x) * plot_width);
//        p2.y = static_cast<int>((img_height - margin) - (spectrum.DataY[i] - min_y) / (max_y - min_y) * plot_height);
//
//        // 在两个点之间画一条红色的线段
//        cv::line(plot_img, p1, p2, curve_color, curve_thickness);
//    }
//
//    // --- 7. 显示图像 ---
//    cv::imshow("光谱曲线图 (Spectrum Plot)", plot_img);
//    cv::waitKey(0); // 等待用户按任意键后关闭窗口
//}
//
//
//
//int main()
//{
//    std::cout << "=== 气体分析仪 - 文件读写测试 ===" << std::endl;
//
//    // 定义文件路径
//    std::string inputFile = "Test-txt/5ppm变压器.txt";
//    std::string outputFile = "output/Series0_copy.txt";
//
//    // 创建光谱数据结构
//    Spectrum spectrum;
//
//    // 加载光谱数据
//    std::cout << "正在从 " << inputFile << " 加载光谱数据..." << std::endl;
//    if (!FileManager::loadSpectrum(inputFile, spectrum)) {
//        std::cerr << "错误：无法加载文件 " << inputFile << std::endl;
//        return -1;
//    }
//
//    std::cout << "成功加载光谱数据！" << std::endl;
//    std::cout << "数据点数量：" << spectrum.DataX.size() << std::endl;
//
//    // 显示前几个数据点
//    if (spectrum.DataX.size() > 0) {
//        std::cout << "前3个数据点：" << std::endl;
//        for (size_t i = 0; i < std::min(size_t(3), spectrum.DataX.size()); ++i) {
//            std::cout << "  [" << i << "] X=" << spectrum.DataX[i]
//                << ", Y=" << spectrum.DataY[i] << std::endl;
//        }
//    }
//
//    // 调用绘制光谱数据的函数
//    plotSpectrum(spectrum);
//
//    // 保存到新文件
//    std::cout << "正在保存到 " << outputFile << "..." << std::endl;
//    if (!FileManager::saveSpectrum(outputFile, spectrum)) {
//        std::cerr << "错误：无法保存文件 " << outputFile << std::endl;
//        return -1;
//    }
//    std::cout << "成功保存文件！" << std::endl;
//
//    std::cout << "测试完成。" << std::endl;
//    std::cin.get();
//    return 0;
//}
