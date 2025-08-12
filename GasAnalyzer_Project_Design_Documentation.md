# 气体分析仪项目设计文档 (GasAnalyzer)

## 项目概述

**项目名称**: 气体分析仪 (Gas Analyzer)  
**开发平台**: Visual Studio 2015 (v140 toolset)  
**编程语言**: C++ 14/17  
**架构模式**: 面向对象设计、策略模式、工厂模式  
**主要功能**: 基于光谱数据处理和数学建模的气体浓度分析系统

这是一个用于气体浓度分析的C++应用程序，通过处理光谱数据并应用数学模型来测量和分析气体浓度。系统支持两种主要的气体测量模型：基于浓度的计算和基于分压的计算。

## 系统架构

### 整体架构图
```
原始光谱数据 → 数据处理器 → 处理后的峰值 → 模型管理器 → 气体模型接口 → 浓度结果
                                            ↑
                          校准数据 → 模型拟合器 → 拟合模型
```

### 核心设计原则
1. **单一职责原则**: 每个类有明确的单一责任
2. **开闭原则**: 通过接口实现扩展性，无需修改现有代码
3. **依赖倒置原则**: 依赖抽象接口而非具体实现
4. **静态工具类模式**: 无状态的工具类防止实例化

## 核心类和组件详细设计

### 1. 气体模型接口层 (IGasModel.h)

#### IGasModel 抽象基类
**作用**: 定义所有气体模型的统一接口契约

```cpp
class IGasModel {
public:
    virtual ~IGasModel() = default;
    
    // 核心计算接口
    virtual double calculateConcentration(double rawSignal, const CalculationContext& context) const = 0;
    
    // 元数据接口
    virtual std::string getModelName() const = 0;
    virtual std::string getGasName() const = 0;
    virtual std::string getModelType() const = 0;
};
```

**关键数据结构**:
```cpp
struct CalculationContext {
    double totalPressure_Pa = 101325.0; // 标准大气压
};
```

**设计亮点**:
- 使用纯虚函数确保所有派生类必须实现核心功能
- `CalculationContext` 结构体为未来扩展预留接口
- 虚析构函数确保多态销毁的安全性

### 2. 具体模型实现层

#### ConcentrationModel (浓度模型)
**数学模型**: `信号(Y) = a * 浓度(X) + b` (线性回归模型)

```cpp
class ConcentrationModel : public IGasModel {
private:
    std::string m_modelName;        // 模型唯一标识
    std::string m_gasName;          // 目标气体类型
    double m_slope;                 // 斜率系数 'a'
    double m_intercept;             // 截距系数 'b'
    std::time_t m_creationTimestamp;// 创建时间戳

public:
    ConcentrationModel(const std::string& modelName, const std::string& gasName, 
                      double slope, double intercept);
    
    // IGasModel接口实现
    double calculateConcentration(double rawSignal, const CalculationContext& context) const override;
    
    // 专有方法
    double getSlope() const;
    double getIntercept() const;
    std::time_t getCreationTimestamp() const;
};
```

**计算逻辑**: `浓度 = (信号 - b) / a`  
**适用场景**: 直接浓度测量、标准线性校准

#### PartialPressureModel (分压模型)
**数学模型**: `信号(Y) = k * 分压(X)` (强制过原点的线性模型)

```cpp
class PartialPressureModel : public IGasModel {
private:
    std::string m_modelName;
    std::string m_gasName;
    double m_slope;                 // 斜率系数 'k' (无截距)
    std::time_t m_creationTimestamp;

public:
    PartialPressureModel(const std::string& modelName, const std::string& gasName, double slope);
    
    // 复杂的两步计算过程
    double calculateConcentration(double rawSignal, const CalculationContext& context) const override;
};
```

**计算逻辑**:
1. `分压 = 信号 / k`
2. `浓度(ppm) = (分压 / 总压) × 10^6`

**适用场景**: 气体分压测量、需要压力补偿的场合

### 3. 模型管理层 (ModelManager.h)

#### ModelManager 类
**作用**: 模型生命周期管理的中央注册表

```cpp
class ModelManager {
private:
    std::map<std::string, std::unique_ptr<IGasModel>> m_modelRegistry;

public:
    // 模型生命周期管理
    bool createNewModel(ModelType modelType, const std::string& modelName, 
                       const std::string& gasName, 
                       const std::vector<DataPoint>& calibrationPoints);
    bool renameModel(const std::string& oldName, const std::string& newName);
    bool deleteModel(const std::string& modelName);
    
    // 模型检索
    const IGasModel* getModel(const std::string& modelName) const;
    std::vector<std::string> getAllModelNames() const;
    
    // 持久化
    bool loadModelsFromFile(const std::string& filePath);
    bool saveModelsToFile(const std::string& filePath) const;
};
```

**关键枚举类型**:
```cpp
enum class ModelType {
    Concentration,      // 浓度模型
    PartialPressure    // 分压模型
};
```

**设计特点**:
- 使用 `std::unique_ptr` 进行自动内存管理
- 基于名称的快速查找 (`std::map`)
- 支持模型的序列化和反序列化

### 4. 模型拟合层 (ModelFitter.h)

#### ModelFitter 静态工具类
**作用**: 根据校准数据创建模型的数学拟合算法

```cpp
struct DataPoint {
    double x_value; // 自变量 (浓度或分压)
    double y_value; // 因变量 (信号强度)
};

class ModelFitter {
public:
    // 最小二乘法线性拟合
    static ConcentrationModel fitConcentrationModel(
        const std::string& modelName,
        const std::string& gasName,
        const std::vector<DataPoint>& calibrationPoints);
    
    // 强制过原点的线性拟合
    static PartialPressureModel fitPartialPressureModel(
        const std::string& modelName,
        const std::string& gasName,
        const std::vector<DataPoint>& calibrationPoints);
        
private:
    ModelFitter() = default; // 防止实例化
};
```

**数学算法**:
- **浓度模型**: 标准最小二乘回归 `Y = aX + b`
- **分压模型**: 过原点回归 `Y = kX`

### 5. 光谱数据处理层 (DataProcessor.h)

#### SpectrumProcessor 静态工具类
**作用**: 光谱数据处理管道，包含基线校正、峰检测等算法

**核心数据结构**:
```cpp
using SpectrumData = std::vector<double>;    // Y轴数据

struct Spectrum {
    std::vector<double> DataX; // X轴数据 (波数/波长)
    std::vector<double> DataY; // Y轴数据 (强度)
};

struct PeakInfo {
    int peak_number{0};     // 峰编号
    double position{0.0};   // 峰位置 (波数)
    double height{0.0};     // 峰高
    double width{0.0};      // 半峰宽
    double area{0.0};       // 峰面积
};

struct FwhmAreaResult {
    double fwhm{0.0}; // 半峰全宽
    double area{0.0}; // 峰面积
};
```

**主要处理算法**:
```cpp
class SpectrumProcessor {
public:
    // BEADS基线校正 + 峰检测一体化处理
    static bool correctBaselineAndFindPeak(
        const std::vector<double>& wavenumbers,
        const std::vector<double>& intensities,
        double target_peak_pos,
        std::vector<double>& corrected_intensity,
        double& optimal_fc,
        PeakInfo& peak_info);
    
    // 全局基线校正 (外部DLL)
    static SpectrumData correctBaselineGlobal(
        const SpectrumData& inputIntensities, int iterations = 10);
    
    // 自动峰检测
    static std::vector<PeakInfo> findPeaksAuto(
        const Spectrum& spectrum,
        double intensityThreshold,
        double prominenceThreshold);
    
    // 手动峰标记
    static bool findPeakManual(
        const Spectrum& spectrum,
        double targetPosition,
        PeakInfo& outPeak);
    
    // 光谱平滑
    static SpectrumData smoothSpectrum(const SpectrumData& inputSpectrum, int degree);
    
    // FWHM和面积计算
    static bool calculateFwhmAndArea(
        const Spectrum& spectrum,
        const std::vector<double>& peakPositions,
        std::vector<FwhmAreaResult>& outResults);
};
```

### 6. 文件管理层 (FileManager.h)

#### FileManager 静态工具类
**作用**: 光谱数据文件的I/O操作

```cpp
class FileManager {
public:
    // 自动格式检测加载
    static bool loadSpectrum(const std::string& filePath, Spectrum& outSpectrum);
    
    // 基于扩展名的格式化保存
    static bool saveSpectrum(const std::string& filePath, const Spectrum& spectrum);
    
private:
    FileManager() = default; // 静态类禁止实例化
};
```

**支持格式**:
- `.txt`: 制表符分隔
- `.csv`: 逗号分隔
- 自动检测和转换

### 7. 光谱仪校准层 (CalibrationModule.h)

#### CalibrationModule 静态工具类
**作用**: 封装外部DLL的光谱仪校准接口和功率校正功能

**核心数据结构**:
```cpp
struct CalibrationPoint {
    double pixelValue;  // 探测器像元位置
    double wavelength;  // 对应波长
};

struct PowerCalibrationPoint {
    double percentage;    // 功率百分比设置值 (0-100%)
    double powerValue;    // 实际测量的功率值
};

struct LinearFitResult {
    std::array<double, 2> coefficients;  // 拟合系数 {a0, a1} - power = a0 + a1 * percentage
    double rSquared;                      // R²拟合系数 (0-1)，越接近1拟合越好
    bool isValid;                         // 拟合是否有效
};
```

**主要功能接口**:
```cpp
class CalibrationModule {
public:
    // === 光谱仪硬件校准功能 ===
    
    // 三次多项式拟合校准
    static std::array<double, 4> fitThirdOrderPolynomial(
        const std::vector<CalibrationPoint>& calibrationPoints);
    
    // 激光波长校正
    static bool correctLaserWavelength(double currentLaserWavelength_nm,
                                     double measuredWavenumber_cm_inv,
                                     double targetWavenumber_cm_inv,
                                     double& correctedWavelength_nm_out);
    
    // 波长轴生成
    static bool generateWavelengthAxis(double* wavelengthAxis_out,
                                     const std::array<double, 4>& coefficients,
                                     int pixelCount);
    
    // 范围裁剪
    static int cropAxisByRange(int mode_nm_or_cm, int inputSize,
                             double laserWavelength_nm,
                             double rangeLeft, double rangeRight,
                             const double* fullAxis_nm,
                             double* croppedAxis_out,
                             int& startingIndex_out);
    
    // === 功率校正功能 ===
    
    // 功率校准线性拟合
    static LinearFitResult fitLinearPowerCalibration(
        const std::vector<PowerCalibrationPoint>& powerCalibrationPoints);
    
    // 根据百分比计算实际功率
    static double calculatePowerFromPercentage(
        double percentage,
        const std::array<double, 2>& coefficients);
    
private:
    CalibrationModule() = delete; // 完全禁止实例化
};
```

**功率校正功能详解**:

**1. 数学模型**:
- **线性关系**: `实际功率 = a0 + a1 × 百分比设置`
- **拟合方法**: 最小二乘法线性回归
- **质量评估**: R²决定系数评估拟合优度

**2. 典型使用场景**:
```cpp
// 功率校正使用示例
std::vector<PowerCalibrationPoint> powerData = {
    {10.0, 8.5},   // 设置10%，实测8.5mW
    {30.0, 28.2},  // 设置30%，实测28.2mW  
    {50.0, 47.8},  // 设置50%，实测47.8mW
    {80.0, 76.1},  // 设置80%，实测76.1mW
    {100.0, 94.5}  // 设置100%，实测94.5mW
};

// 执行功率校正拟合
LinearFitResult result = CalibrationModule::fitLinearPowerCalibration(powerData);

if (result.isValid && result.rSquared > 0.95) {
    // 使用校正结果计算实际功率
    double actualPower = CalibrationModule::calculatePowerFromPercentage(60.0, result.coefficients);
    std::cout << "设置60%时的实际功率: " << actualPower << "mW" << std::endl;
}
```

**3. 设计特点**:
- **内存高效**: 直接在内存中传递数据，无需文件I/O
- **简单实用**: 线性拟合满足大部分功率校正需求
- **质量评估**: 提供R²指标评估校正质量
- **集成统一**: 与现有校准功能统一管理
- **类型安全**: 使用结构体封装参数和返回值

## 外部依赖和集成

### 1. MATLAB Coder 集成 (`Include-MatLab/`)
**功能**: 高级信号处理算法
- **BEADS算法**: 基线校正 (`beads.h`)
- **峰拟合算法**: `peakfit1.h`, `peakfit2.h`
- **优化算法**: `Opt_fc.h` (fc参数优化)
- **数学工具**: 线性代数、稀疏矩阵处理

**核心函数**:
- `beads()`: 基线估计和去趋势
- `peakfit1()`, `peakfit2()`: 峰形拟合
- `Opt_fc()`: 最优平滑参数选择

### 2. 外部校准库 (`Include-cal-fit/`)
**功能**: 光谱仪校准专用算法
- **DLL接口**: `zolix_cal_fit.h`
- **核心功能**: 多项式拟合、基线校正、峰检测

**主要接口**:
```cpp
// 全局基线校正
dll_baseline_correct(data, size, iterations);

// 自动峰检测
dll_findPeaksG(spectrum, intensityThreshold, prominenceThreshold);

// 手动峰标记
dll_markPeak(spectrum, targetPosition, outPeak);

// FWHM和面积计算
dll_calFwhmArea(spectrum, peakPositions, outResults);
```

### 3. OpenCV 集成 (`Include-opencv/`)
**版本**: OpenCV 4.9.0
**配置**: 仅x64 Release构建
**主要用途**: 
- 图像处理辅助功能
- 数值计算支持
- 可视化支持 (潜在)

## 数据流和处理管道

### 完整数据流程图
```
1. 原始光谱文件 (.txt/.csv)
   ↓ FileManager::loadSpectrum()
   
2. Spectrum{DataX, DataY}
   ↓ SpectrumProcessor::correctBaselineAndFindPeak()
   
3. 基线校正 + 峰检测
   ↓ 提取关键峰信息 PeakInfo
   
4. 峰强度值 (rawSignal)
   ↓ IGasModel::calculateConcentration()
   
5. 最终浓度结果 (ppm 或其他单位)
```

### 校准数据处理流程
```
1. 校准数据点集合 std::vector<DataPoint>
   ↓ ModelFitter::fitConcentrationModel() 或 fitPartialPressureModel()
   
2. 数学拟合 (最小二乘法)
   ↓ 生成模型参数 (斜率、截距)
   
3. 创建具体模型对象 (ConcentrationModel 或 PartialPressureModel)
   ↓ ModelManager::createNewModel()
   
4. 注册到模型管理器
   ↓ 持久化存储 saveModelsToFile()
   
5. 模型文件 (.txt)
```

## 关键算法详解

### 1. BEADS基线校正算法
**算法原理**: Baseline Estimation And Denoising using Sparsity
- **输入**: 原始光谱强度数据
- **输出**: 校正后的光谱 + 基线
- **核心参数**: fc (平滑因子), λ0, λ1, λ2 (正则化参数)

**实现特点**:
- 自适应fc参数选择
- 结合峰检测的一体化处理
- MATLAB Coder生成的高性能C++代码

### 2. 峰检测算法
**多层次峰检测策略**:
- **自动检测**: 基于强度阈值和突出度
- **手动标记**: 在指定位置附近搜索
- **峰参数计算**: 位置、高度、半峰宽、面积

### 3. 模型拟合算法
**最小二乘法实现**:
```cpp
// 浓度模型: Y = aX + b
// 正规方程: [X'X][a; b] = X'Y
ConcentrationModel fitConcentrationModel(calibrationPoints) {
    // 构建设计矩阵和目标向量
    // 求解线性方程组
    // 返回拟合参数
}

// 分压模型: Y = kX (过原点)
// 简化求解: k = (X'Y) / (X'X)  
PartialPressureModel fitPartialPressureModel(calibrationPoints) {
    // 强制截距为0的拟合
    // 返回斜率参数
}
```

## 测试和使用示例

### 测试程序结构
项目包含多个测试主程序，展示不同组件的用法:

#### 1. Main04_TestManager_new.cpp - 模型管理器测试
```cpp
// 测试场景覆盖：
// - 创建不同类型的模型 (浓度模型、分压模型)
// - 模型检索和验证
// - 文件保存和加载
// - 重复名称处理
// - 动态类型转换验证
```

#### 2. Main05_FileManager.cpp - 文件管理测试
```cpp
// 测试功能：
// - 从.txt文件加载光谱数据
// - 保存为不同格式 (.txt, .csv)  
// - 格式自动识别
// - 错误处理验证
```

#### 3. Main07-DataProcess.cpp - 数据处理测试
```cpp
// 处理管道测试：
// - 光谱数据加载
// - 平滑滤波处理
// - 处理前后对比
// - 结果导出和可视化
```

### 典型使用流程示例

#### 创建和使用气体模型
```cpp
// 1. 创建模型管理器
ModelManager manager;

// 2. 准备校准数据
std::vector<DataPoint> calibrationData = {
    {0.0, 53.5},   // 浓度: 0 ppm, 信号: 53.5
    {200.0, 448.1}, // 浓度: 200 ppm, 信号: 448.1  
    {400.0, 855.2}  // 浓度: 400 ppm, 信号: 855.2
};

// 3. 创建浓度模型
bool success = manager.createNewModel(
    ModelType::Concentration, 
    "CO2-Model",
    "CO2", 
    calibrationData
);

// 4. 获取模型并进行预测
const IGasModel* model = manager.getModel("CO2-Model");
if (model) {
    CalculationContext context; // 使用默认大气压
    double concentration = model->calculateConcentration(600.0, context);
    std::cout << "预测浓度: " << concentration << " ppm" << std::endl;
}

// 5. 保存模型到文件
manager.saveModelsToFile("models.txt");
```

#### 光谱数据处理流程
```cpp
// 1. 加载原始光谱
Spectrum rawSpectrum;
FileManager::loadSpectrum("measurement.txt", rawSpectrum);

// 2. 基线校正和峰检测
std::vector<double> correctedIntensity;
double optimalFc;
PeakInfo peakInfo;

bool success = SpectrumProcessor::correctBaselineAndFindPeak(
    rawSpectrum.DataX,      // 波数轴
    rawSpectrum.DataY,      // 强度轴
    1650.0,                 // 目标峰位置 (cm⁻¹)
    correctedIntensity,     // 校正后强度
    optimalFc,              // 最优fc参数
    peakInfo                // 峰信息
);

// 3. 使用峰高度进行浓度计算
if (success && model) {
    double concentration = model->calculateConcentration(
        peakInfo.height, 
        context
    );
}
```

#### 功率校正使用流程
```cpp
// 功率校正完整流程示例

// 1. 准备功率校正数据（通常来自设备测试或用户输入）
std::vector<PowerCalibrationPoint> powerCalibrationData = {
    {5.0, 4.2},     // 设置5%，实际4.2mW
    {15.0, 13.8},   // 设置15%，实际13.8mW
    {25.0, 23.1},   // 设置25%，实际23.1mW
    {40.0, 37.9},   // 设置40%，实际37.9mW
    {60.0, 56.4},   // 设置60%，实际56.4mW
    {80.0, 75.8},   // 设置80%，实际75.8mW
    {100.0, 94.2}   // 设置100%，实际94.2mW
};

// 2. 执行功率校正拟合
LinearFitResult powerCalResult = CalibrationModule::fitLinearPowerCalibration(powerCalibrationData);

// 3. 验证校正结果质量
if (powerCalResult.isValid) {
    std::cout << "功率校正拟合成功!" << std::endl;
    std::cout << "截距a0: " << powerCalResult.coefficients[0] << std::endl;
    std::cout << "斜率a1: " << powerCalResult.coefficients[1] << std::endl;
    std::cout << "拟合优度R²: " << powerCalResult.rSquared << std::endl;
    
    if (powerCalResult.rSquared > 0.98) {
        std::cout << "校正质量优秀" << std::endl;
    } else if (powerCalResult.rSquared > 0.95) {
        std::cout << "校正质量良好" << std::endl;
    } else {
        std::cout << "校正质量一般，建议检查数据" << std::endl;
    }
    
    // 4. 使用校正结果进行功率预测
    double targetPercentage = 75.0;
    double predictedPower = CalibrationModule::calculatePowerFromPercentage(
        targetPercentage, 
        powerCalResult.coefficients
    );
    
    std::cout << "设置" << targetPercentage << "%时预期功率: " 
              << predictedPower << "mW" << std::endl;
              
    // 5. 在实际气体分析中应用功率校正
    // 假设用户在界面上设置了70%功率进行测量
    double setPercentage = 70.0;
    double actualPower = CalibrationModule::calculatePowerFromPercentage(
        setPercentage, 
        powerCalResult.coefficients
    );
    
    // 使用校正后的功率值进行后续的光谱强度标准化或其他处理
    std::cout << "实际测量功率: " << actualPower << "mW（而非70%的名义值）" << std::endl;
}
```

## 构建和部署

### 构建环境要求
- **IDE**: Visual Studio 2015 或更高版本
- **工具集**: v140 (Visual Studio 2015)
- **平台**: Win32 和 x64 支持
- **配置**: Debug 和 Release

### 依赖管理
- **OpenCV**: 预编译库，仅x64 Release配置
- **MATLAB Runtime**: MATLAB Coder生成代码的运行时支持  
- **外部DLL**: 校准算法动态链接库

### 构建命令
```bash
# 使用MSBuild命令行构建
msbuild GasAnalyzer.sln /p:Configuration=Release /p:Platform=x64

# 或在Visual Studio中直接构建解决方案
```

### 输出文件位置
- **可执行文件**: `Release/` 或 `x64/Release/`
- **依赖DLL**: 与可执行文件同目录
- **配置文件**: 运行目录下的 `.txt` 文件

## 扩展性和未来改进

### 设计扩展点
1. **新模型类型**: 通过继承 `IGasModel` 接口
2. **新处理算法**: 扩展 `SpectrumProcessor` 静态方法
3. **新文件格式**: 增强 `FileManager` 格式支持
4. **新校准方法**: 扩展 `CalibrationModule` 功能
5. **功率校正扩展**: 支持非线性功率校正模型、多点校正、自动化校正流程

### 潜在改进方向
1. **性能优化**: 并行处理、内存池管理
2. **用户界面**: GUI界面开发 
3. **网络功能**: 远程数据采集和处理
4. **机器学习**: 集成深度学习模型
5. **实时处理**: 流式数据处理能力

### 代码质量特点
- **内存安全**: 广泛使用智能指针
- **异常安全**: 完整的异常处理机制
- **类型安全**: 强类型枚举和模板使用
- **现代C++特性**: 移动语义、RAII、constexpr

---

*此文档涵盖了气体分析仪项目的完整设计架构，可作为AI理解项目结构和功能的详细参考。*