//控制台建模测试
//#include <iostream>
//#include <vector>
//#include <stdexcept>
//#include <iomanip> // 用于设置输出精度
//#include "ModelFitter.h"
//
//// 打印模型信息的辅助函数 (与之前相同)
//void printModelInfo(const ConcentrationModel& model)
//{
//	std::cout << "--- Fitted Model Information ---" << std::endl;
//	std::cout << "Model Name: " << model.getModelName() << std::endl;
//	std::cout << "Gas Type:   " << model.getGasName() << std::endl;
//	std::cout << "Model Type: " << model.getModelType() << std::endl;
//	std::cout << std::fixed << std::setprecision(4); // 使用4位小数精度以看得更清楚
//	std::cout << "Fitted Slope (a):      " << model.getSlope() << std::endl;
//	std::cout << "Fitted Intercept (b):  " << model.getIntercept() << std::endl;
//	std::cout << "------------------------------" << std::endl << std::endl;
//}
//
//int main()
//{
//	std::cout << "--- Starting ModelFitter Advanced Test ---" << std::endl << std::endl;
//
//	std::cout << ">>> Test Case 1: Fitting with realistic, non-ideal data" << std::endl;
//	try {
//		// **请确保使用这组精确的数值**
//		std::vector<DataPoint> realisticData = {
//			{ 0.0,    53.5 },
//			{ 200.0,  448.1 },
//			{ 400.0,  855.2 },
//			{ 800.0,  1647.0 },
//			{ 1200.0, 2451.8 }
//		};
//		std::cout << "Prepared " << realisticData.size() << " realistic data points." << std::endl;
//
//		// 调用 ModelFitter 创建模型
//		ConcentrationModel fittedModel = ModelFitter::fitConcentrationModel(
//			"CO2_Realistic_Fit", "CO2", realisticData
//		);
//		std::cout << "Model created successfully from noisy data!" << std::endl << std::endl;
//
//		// 验证拟合出的模型参数
//		// 预期的斜率 a ≈ 1.9962
//		// 预期的截距 b ≈ 52.3340
//		printModelInfo(fittedModel);
//
//		double expectedSlope = 1.9962;
//		double expectedIntercept = 52.3340;
//
//		// 使用一个较小的容差来比较浮点数
//		bool slope_ok = std::abs(fittedModel.getSlope() - expectedSlope) < 1e-4;
//		bool intercept_ok = std::abs(fittedModel.getIntercept() - expectedIntercept) < 1e-4;
//
//		if (slope_ok && intercept_ok) {
//			std::cout << "Fitting Result: PASSED! Model parameters are very close to expected values." << std::endl;
//		}
//		else {
//			std::cout << "Fitting Result: FAILED! Parameters deviate from expected values." << std::endl;
//		}
//
//	}
//	catch (const std::exception& e) {
//		std::cerr << "Test Case 1 FAILED with an unexpected exception: " << e.what() << '\n';
//	}
//
//	std::cout << "\n--- ModelFitter Advanced Test Finished ---" << std::endl;
//
//	// std::cin.get() 在某些自动化测试环境中可能不方便，可以先注释掉
//	 std::cin.get(); 
//	return 0;
//}