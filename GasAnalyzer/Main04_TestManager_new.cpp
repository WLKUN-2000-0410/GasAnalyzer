//#include <iostream>
//#include <vector>
//#include <iomanip>
//#include "ModelManager.h" // 包含我们的“管理员”类
//
//// 简单的测试结果打印函数
//void printTestResult(const std::string& testName, bool success) {
//	std::cout << "Test - " << testName << ": " << (success ? "PASSED" : "FAILED") << std::endl;
//}
//
//// 打印当前所有模型名称的辅助函数
//void printAllModelNames(const ModelManager& manager, const std::string& title) {
//	std::cout << "--- " << title << " ---" << std::endl;
//	auto names = manager.getAllModelNames();
//	if (names.empty()) {
//		std::cout << "  (Manager is empty)" << std::endl;
//	}
//	else {
//		for (const std::string& modelName : names) {
//			std::cout << "  - Model: " << modelName << std::endl;
//		}
//	}
//	std::cout << "-------------------------" << std::endl << std::endl;
//}
//
//
//int main()
//{
//	std::cout << "--- Starting Full ModelManager Test Suite ---" << std::endl << std::endl;
//
//	ModelManager manager;
//	printTestResult("01-Create ModelManager", manager.getAllModelNames().empty());
//
//	// --- 测试 02: 创建不同类型的模型 ---
//	std::cout << "\n>>> Phase 02: Model Creation <<<\n" << std::endl;
//
//	// 2.1 创建一个“浓度法”模型
//	std::vector<DataPoint> concData = { { 0.0, 53.5 },{ 200.0, 448.1 },{ 400.0, 855.2 } };
//	bool create_conc_ok = manager.createNewModel(ModelType::Concentration, "CO2-Conc-Model", "CO2", concData);
//	printTestResult("02.1-Create Concentration Model", create_conc_ok);
//
//	// 2.2 创建一个“分压法”模型
//	// 假设真实关系接近: 信号(Y) = 10.0 * 分压(X)
//	std::vector<DataPoint> ppData = { { 10.0, 101.5 },{ 20.0, 198.8 },{ 50.0, 503.1 } };
//	bool create_pp_ok = manager.createNewModel(ModelType::PartialPressure, "O2-PP-Model", "O2", ppData);
//	printTestResult("02.2-Create Partial Pressure Model", create_pp_ok);
//
//	printAllModelNames(manager, "Models after creation");
//
//	// 2.3 测试创建重复名称的模型
//	bool create_duplicate_fail = !manager.createNewModel(ModelType::Concentration, "CO2-Conc-Model", "CO2", concData);
//	printTestResult("02.3-Create duplicate name model", create_duplicate_fail);
//
//	// --- 测试 03: 验证模型获取与类型 ---
//	std::cout << "\n>>> Phase 03: Model Retrieval and Verification <<<\n" << std::endl;
//	const IGasModel* conc_model_ptr = manager.getModel("CO2-Conc-Model");
//	const IGasModel* pp_model_ptr = manager.getModel("O2-PP-Model");
//	printTestResult("03.1-Get Concentration Model", conc_model_ptr != nullptr && conc_model_ptr->getModelType() == "浓度法");
//	printTestResult("03.2-Get Partial Pressure Model", pp_model_ptr != nullptr && pp_model_ptr->getModelType() == "分压法");
//
//	// 我们可以通过 dynamic_cast 来验证具体类型并获取子类信息
//	const ConcentrationModel* casted_conc_model = dynamic_cast<const ConcentrationModel*>(conc_model_ptr);
//	printTestResult("03.3-Verify Concentration Model has intercept", casted_conc_model != nullptr);
//	const PartialPressureModel* casted_pp_model = dynamic_cast<const PartialPressureModel*>(pp_model_ptr);
//	printTestResult("03.4-Verify Partial Pressure Model type", casted_pp_model != nullptr);
//
//	// --- 测试 04: 保存与加载 ---
//	std::cout << "\n>>> Phase 04: Save & Load Cycle <<<\n" << std::endl;
//	const std::string filename = "models.txt";
//	bool save_ok = manager.saveModelsToFile(filename);
//	printTestResult("04.1-Save 2 models to file", save_ok);
//
//	ModelManager new_manager; // 创建一个全新的管理器来模拟程序重启
//	bool load_ok = new_manager.loadModelsFromFile(filename);
//	printTestResult("04.2-Load models from file", load_ok);
//	printAllModelNames(new_manager, "Models after loading into new manager");
//	printTestResult("04.3-Verify loaded model count is 2", new_manager.getAllModelNames().size() == 2);
//	const IGasModel* loaded_model = new_manager.getModel("CO2-Conc-Model");
//	printTestResult("04.4-Verify loaded model is valid", loaded_model != nullptr && loaded_model->getGasName() == "CO2");
//
//
//	// --- 测试 05: 重命名 ---
//	std::cout << "\n>>> Phase 05: Model Renaming <<<\n" << std::endl;
//	printTestResult("05.1-Rename non-existent model", !manager.renameModel("no-such-model", "new-name"));
//	printTestResult("05.2-Rename to a conflicting name", !manager.renameModel("CO2-Conc-Model", "O2-PP-Model"));
//	printTestResult("05.3-Correctly rename model", manager.renameModel("CO2-Conc-Model", "CO2-Conc-Final"));
//	printAllModelNames(manager, "Models after renaming");
//
//	// --- 测试 06: 删除 ---
//	std::cout << "\n>>> Phase 06: Model Deletion <<<\n" << std::endl;
//	printTestResult("06.1-Delete non-existent model", !manager.deleteModel("no-such-model"));
//	printTestResult("06.2-Correctly delete one model", manager.deleteModel("O2-PP-Model"));
//	printTestResult("06.3-Verify model count is 1 after deletion", manager.getAllModelNames().size() == 1);
//	printAllModelNames(manager, "Models after deletion");
//
//	std::cout << "\n--- Full ModelManager Test Suite Finished ---" << std::endl;
//	std::cin.get();
//	return 0;
//}