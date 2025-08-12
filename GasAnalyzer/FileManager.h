#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <string>
#include <vector>

// --- 定义核心数据结构 ---

/**
 * @struct Spectrum
 * @brief 代表一条完整的光谱曲线，包含X轴和Y轴数据。
 * 这是文件操作的基本数据单元。
 */
struct Spectrum {
    std::vector<double> DataX; // X轴数据
    std::vector<double> DataY; // Y轴数据
};


/**
 * @class FileManager
 * @brief 一个静态工具类，负责所有双列数据文件的操作。
 * 能根据文件扩展名自动处理 .txt 和 .csv 格式。
 */
class FileManager
{
public:
    /**
     * @brief 从一个双列文本文件中加载一条光谱曲线。
     * @details 文件每行应包含两个数值(X和Y)，可用空格、制表符或逗号分隔。
     * @param filePath 要加载的文件路径 (e.g., "my_spectrum.csv")。
     * @param outSpectrum [输出] 用于接收加载的光谱数据。
     * @return 如果加载成功，返回 true。
     */
    static bool loadSpectrum(const std::string& filePath,
        Spectrum& outSpectrum);

    /**
     * @brief 将一条光谱的XY数据保存至文件。
     * @details 会根据文件扩展名自动选择分隔符 (逗号 for .csv, 制表符 for .txt)。
     * @param filePath 要保存的文件路径 (e.g., "result.txt")。
     * @param spectrum 要保存的光谱数据。
     * @return 如果保存成功，返回 true。
     */
    static bool saveSpectrum(const std::string& filePath,
        const Spectrum& spectrum);

private:
    // 静态工具类，构造函数设为私有。
    FileManager() = default;
};

#endif // FILEMANAGER_H