//#include <iostream>
//#include <vector>
//#include <cassert> // 用于断言测试
//
//// 包含我们需要测试的“管理员”类
//#include "ModelManager.h"
//
//// 简单的测试结果打印函数
//void printTestResult(const std::string& testName, bool success) {
//	std::cout << "Test - " << testName << ": " << (success ? "PASSED" : "FAILED") << std::endl;
//}
//
//int main()
//{
//	std::cout << "--- Starting ModelManager Test ---" << std::endl << std::endl;
//
//	//测试1--创建 ModelManager 实例
//	ModelManager manager;
//	printTestResult("01-Create ModelManager", manager.getAllModelNames().empty());
//	std::cout << std::endl;
//
//	//测试2--从.txt中加载模型--不用清空内存,因为一打开项目,一定是空的
//	bool load_success =  manager.loadModelsFromFile("models.txt");
//	printTestResult("02-LoadModelsFromFile", load_success);
//	auto names = manager.getAllModelNames();
//	for (const std::string& modelName : names) {
//		std::cout << "  - Model: " << modelName << std::endl;
//	}
//	std::cout << std::endl;
//
//	//测试3--创建模型
//	std::vector<DataPoint> realisticData = {
//		{ 0.0, 53.5 },{ 200.0, 448.1 },{ 400.0, 855.2 },
//		{ 800.0, 1647.0 },{ 1200.0, 2451.8 }
//	};
//	bool create_success = manager.createNewModel(
//		ModelType::Concentration, "CO2-Model-5", "CO2", realisticData
//	);
//	printTestResult("03-Create new model 'CO2-Model-1'", create_success);
//	names = manager.getAllModelNames();
//	for (const std::string& modelName : names) {
//		std::cout << "  - Model: " << modelName << std::endl;
//	}
//	std::cout << std::endl;
//
//	//测试3.5--创建完写入模型
//	bool save_success = manager.saveModelsToFile("models.txt");
//	printTestResult("03.5-SaveModelsToFile", save_success);
//	std::cout << std::endl;
//
//
//	//测试4--创建重复模型
//	create_success = manager.createNewModel(
//		ModelType::Concentration, "CO2-Model-2", "CO2", realisticData
//	);
//	printTestResult("04-Create repeat model 'CO2-Model-2'", !create_success);
//	names = manager.getAllModelNames();
//	for (const std::string& modelName : names) {
//		std::cout << "  - Model: " << modelName << std::endl;
//	}
//	std::cout << std::endl;
//
//	//测试5--重命名一个不存在的模型
//	bool rename_success = manager.renameModel("CO2-Model-1", "CO2-Model-Final");
//	printTestResult("05.1-Rename no exits 'CO2-Model-1' to 'CO2-Model-new2'", !rename_success);
//	names = manager.getAllModelNames();
//	for (const std::string& modelName : names) {
//		std::cout << "  - Model: " << modelName << std::endl;
//	}
//	std::cout << std::endl;
//
//	//测试5.2--重命名为当前名
//	rename_success = manager.renameModel("CO2-Model-2", "CO2-Model-2");
//	printTestResult("05.2-Rename 'CO2-Model-2' to 'CO2-Model-2'", !rename_success);
//	names = manager.getAllModelNames();
//	for (const std::string& modelName : names) {
//		std::cout << "  - Model: " << modelName << std::endl;
//	}
//	std::cout << std::endl;
//
//	//测试5.3--正确的重命名
//	rename_success = manager.renameModel("CO2-Model-2", "CO2-Model-New2");
//	printTestResult("05.3-Rename 'CO2-Model-2' to 'CO2-Model-New2'", rename_success);
//	names = manager.getAllModelNames();
//	for (const std::string& modelName : names) {
//		std::cout << "  - Model: " << modelName << std::endl;
//	}
//	std::cout << std::endl;
//
//
//    //测试6--getModel
//	const IGasModel* model_ptr = manager.getModel("CO2-Model-New2");
//	printTestResult("06-getModel 'CO2-Model-New2' returns valid pointer", model_ptr != nullptr);
//	std::cout << std::endl;
//
//	//测试7--deleteModel
//	bool delete_success = manager.deleteModel("CO2-Model-3");
//	printTestResult("07-Delete model 'CO2-Model-3'", delete_success);
//	names = manager.getAllModelNames();
//	for (const std::string& modelName : names) {
//		std::cout << "  - Model: " << modelName << std::endl;
//	}
//	std::cout << std::endl;
//	std::cin.get();
//	return 0;
//}