#include "FileManager.h"
#include <fstream>      // 用于文件输入输出流 (ifstream, ofstream)
#include <sstream>      // 用于字符串流，方便解析每行数据
#include <iostream>     // 用于在发生错误时打印信息
#include <iomanip>      // 用于设置输出精度
#include <cctype>       // 添加此头文件以使用 std::tolower
/**
 * @brief [辅助函数] 获取文件路径的小写扩展名。
 * @note 这是一个静态辅助函数，仅在此文件内部可见和使用。
 * @param filePath 文件路径字符串。
 * @return 文件扩展名 (例如, ".csv" 或 ".txt")。
 */
static std::string getFileExtension(const std::string& filePath) {
    size_t dotPos = filePath.find_last_of('.');
    if (dotPos != std::string::npos) {
        std::string ext = filePath.substr(dotPos);
        // 转换为小写以便于比较
        for (char& c : ext) {
            c = static_cast<char>(std::tolower(c));
        }
        return ext;
    }
    return ""; // 没有找到扩展名
}

// --- FileManager 类成员函数的实现 ---

bool FileManager::loadSpectrum(const std::string& filePath, Spectrum& outSpectrum)
{
    // 1. 创建一个输入文件流对象
    std::ifstream inFile(filePath);

    // 2. 检查文件是否成功打开
    if (!inFile.is_open()) {
        std::cerr << "错误 [FileManager]: 无法打开文件进行读取: " << filePath << std::endl;
        return false;
    }

    // 3. 清空外部传入的vector，确保它们只包含本次加载的数据
    outSpectrum.DataX.clear();
    outSpectrum.DataY.clear();

    std::string line;
    int lineNumber = 0;
    // 4. 逐行读取文件
    while (std::getline(inFile, line)) {
        lineNumber++;

        // 跳过空行或注释行 (例如以'#'开头的行)
        if (line.empty() || line[0] == '#') {
            continue;
        }

        // 预处理：将逗号替换为空格，以统一处理分隔符
        for (char& c : line) {
            if (c == ',') {
                c = ' ';
            }
        }

        // 使用字符串流来解析处理过的行
        std::stringstream ss(line);
        double x, y;

        // 尝试从行中提取两个double值
        if (ss >> x >> y) {
            // 如果成功，将数据存入输出的Spectrum对象中
            outSpectrum.DataX.push_back(x);
            outSpectrum.DataY.push_back(y);
        }
        else {
            // 如果行不为空但无法解析出两个数值，则发出警告
            std::cerr << "警告 [FileManager]: 文件 " << filePath << " 的第 " << lineNumber
                << " 行数据格式不正确，已跳过此行。" << std::endl;
        }
    }

    // 5. 关闭文件
    inFile.close();

    // 6. 检查是否成功加载了任何数据
    if (outSpectrum.DataX.empty()) {
        std::cerr << "错误 [FileManager]: 未能在文件 " << filePath << " 中找到任何有效的数据行。" << std::endl;
        return false;
    }

    return true;
}

bool FileManager::saveSpectrum(const std::string& filePath, const Spectrum& spectrum)
{
    // 1. 检查输入数据的X轴和Y轴点数是否一致
    if (spectrum.DataX.size() != spectrum.DataY.size()) {
        std::cerr << "错误 [FileManager]: 无法保存，因为X轴和Y轴的数据点数量不匹配。" << std::endl;
        return false;
    }

    // 2. 根据文件扩展名自动选择分隔符
    char delimiter = '\t'; // 默认为制表符 (适用于.txt)
    if (getFileExtension(filePath) == ".csv") {
        delimiter = ','; // 如果是.csv文件，则使用逗号
    }

    // 3. 创建一个输出文件流对象
    std::ofstream outFile(filePath);

    // 4. 检查文件是否成功打开
    if (!outFile.is_open()) {
        std::cerr << "错误 [FileManager]: 无法打开文件进行写入: " << filePath << std::endl;
        return false;
    }

    // 5. 设置浮点数输出的精度，以防数据损失
    outFile << std::fixed << std::setprecision(8);

    // 6. 逐行写入数据
    for (size_t i = 0; i < spectrum.DataX.size(); ++i) {
        outFile << spectrum.DataX[i] << delimiter << spectrum.DataY[i] << '\n';
    }

    // 7. 关闭文件
    outFile.close();

    return true;
}

