////基于opencv的建模测试
//#include <iostream>
//#include <vector>
//#include <stdexcept>
//#include <iomanip>
//#include <algorithm>
//#include <string>
//#include <sstream>
//#include <opencv2/opencv.hpp>
//#include "ModelFitter.h" // Assuming this contains DataPoint and ConcentrationModel
//
//// --- Helper structure for visualization ---
//struct PlotData {
//	std::vector<DataPoint> points;
//	double slope_a;
//	double intercept_b;
//};
//
//// --- Modified function: Visualize with OpenCV ---
//// --- Modified function: Visualize with OpenCV ---
//void visualizeModelWithOpenCV(const PlotData& plotData, const std::string& windowTitle)
//{
//	// 1. Define image dimensions and margin
//	int img_width = 800;
//	int img_height = 600;
//	int margin = 70;
//	cv::Mat canvas(img_height, img_width, CV_8UC3, cv::Scalar(255, 255, 255));
//
//	// 2. Find data range for coordinate mapping
//	if (plotData.points.empty()) {
//		std::cerr << "Warning: No data points to visualize." << std::endl;
//		return;
//	}
//
//	auto x_minmax = std::minmax_element(plotData.points.begin(), plotData.points.end(),
//		[](const DataPoint& a, const DataPoint& b) { return a.concentration_x < b.concentration_x; });
//	auto y_minmax = std::minmax_element(plotData.points.begin(), plotData.points.end(),
//		[](const DataPoint& a, const DataPoint& b) { return a.signal_y < b.signal_y; });
//
//	double x_max_data = x_minmax.second->concentration_x;
//	double y_max_data = y_minmax.second->signal_y;
//
//	double x_min = 0.0;
//	double y_min = 0.0;
//	double x_max = x_max_data * 1.1;
//	double y_max = y_max_data * 1.1;
//
//	// Helper lambda to map data coordinates to image pixels
//	auto map_to_pixel = [&](double x, double y) {
//		int px = static_cast<int>(margin + (x - x_min) / (x_max - x_min) * (img_width - 2 * margin));
//		int py = static_cast<int>((img_height - margin) - (y - y_min) / (y_max - y_min) * (img_height - 2 * margin));
//		return cv::Point(px, py);
//	};
//
//	// 3. Draw axes and labels
//	cv::Point origin_pixel = cv::Point(margin, img_height - margin);
//	cv::line(canvas, origin_pixel, cv::Point(img_width - margin, origin_pixel.y), cv::Scalar(0, 0, 0), 2); // X-axis
//	cv::line(canvas, origin_pixel, cv::Point(margin, margin), cv::Scalar(0, 0, 0), 2); // Y-axis
//	cv::putText(canvas, "Concentration (X)", cv::Point(img_width / 2 - 80, img_height - 20), cv::FONT_HERSHEY_SIMPLEX, 0.7, cv::Scalar(0, 0, 0), 2);
//	cv::putText(canvas, "Signal (Y)", cv::Point(15, margin - 10), cv::FONT_HERSHEY_SIMPLEX, 0.7, cv::Scalar(0, 0, 0), 2);
//
//	// --- MODIFIED: START of changes for ticks and origin ---
//
//	// Increase tick density
//	int num_x_ticks = 12; // Increased from 6
//	int num_y_ticks = 10; // Increased from 5
//
//						  // Draw X-axis ticks and labels
//	for (int i = 0; i <= num_x_ticks; ++i) {
//		double x_val = x_min + (x_max - x_min) * i / num_x_ticks;
//		cv::Point tick_pos_on_axis = map_to_pixel(x_val, y_min);
//		cv::line(canvas, tick_pos_on_axis, cv::Point(tick_pos_on_axis.x, tick_pos_on_axis.y + 5), cv::Scalar(0, 0, 0), 1);
//
//		// Only draw label if it's not the origin '0'
//		if (i > 0) {
//			std::stringstream ss;
//			ss << std::fixed << std::setprecision(0) << x_val;
//			cv::putText(canvas, ss.str(), cv::Point(tick_pos_on_axis.x - 15, tick_pos_on_axis.y + 20), cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(0, 0, 0));
//		}
//	}
//
//	// Draw Y-axis ticks and labels
//	for (int i = 0; i <= num_y_ticks; ++i) {
//		double y_val = y_min + (y_max - y_min) * i / num_y_ticks;
//		cv::Point tick_pos_on_axis = map_to_pixel(x_min, y_val);
//		cv::line(canvas, tick_pos_on_axis, cv::Point(tick_pos_on_axis.x - 5, tick_pos_on_axis.y), cv::Scalar(0, 0, 0), 1);
//
//		// Only draw label if it's not the origin '0'
//		if (i > 0) {
//			std::stringstream ss;
//			ss << std::fixed << std::setprecision(0) << y_val;
//			cv::putText(canvas, ss.str(), cv::Point(tick_pos_on_axis.x - (ss.str().length() * 8 + 8), tick_pos_on_axis.y + 5), cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(0, 0, 0));
//		}
//	}
//
//	// Draw the shared '0' at the origin
//	cv::putText(canvas, "0", cv::Point(origin_pixel.x - 15, origin_pixel.y + 20), cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(0, 0, 0));
//	// --- MODIFIED: END of changes for ticks and origin ---
//
//
//	// 4. Draw data points and their coordinates
//	for (const auto& p : plotData.points) {
//		cv::Point pixel_pos = map_to_pixel(p.concentration_x, p.signal_y);
//		cv::circle(canvas, pixel_pos, 5, cv::Scalar(255, 0, 0), -1); // Blue solid circle
//
//		std::stringstream ss;
//		ss << "(" << std::fixed << std::setprecision(1) << p.concentration_x
//			<< ", " << p.signal_y << ")";
//		cv::putText(canvas, ss.str(), cv::Point(pixel_pos.x + 10, pixel_pos.y - 10), cv::FONT_HERSHEY_SIMPLEX, 0.4, cv::Scalar(150, 0, 0));
//	}
//
//	// 5. Draw the fitted line
//	cv::Point p1 = map_to_pixel(x_min, plotData.slope_a * x_min + plotData.intercept_b);
//	cv::Point p2 = map_to_pixel(x_max, plotData.slope_a * x_max + plotData.intercept_b);
//	cv::line(canvas, p1, p2, cv::Scalar(0, 0, 255), 2); // Red line
//
//														// 6. Display the image
//	cv::imshow(windowTitle, canvas);
//	cv::waitKey(0);
//}
//int main()
//{
//	std::cout << "--- Starting ModelFitter Test with Visualization ---" << std::endl << std::endl;
//
//	try {
//		std::vector<DataPoint> realisticData = {
//			{ 0.0,    53.5 },
//			{ 200.0,  448.1 },
//			{ 400.0,  855.2 },
//			{ 800.0,  1647.0 },
//			{ 1200.0, 2451.8 }
//		};
//		std::cout << "Prepared " << realisticData.size() << " realistic data points." << std::endl;
//
//		ConcentrationModel fittedModel = ModelFitter::fitConcentrationModel(
//			"CO2_Realistic_Fit", "CO2", realisticData
//		);
//
//		std::cout << "Model fitting successful. Launching visualization..." << std::endl;
//
//		// Prepare data for plotting
//		PlotData dataForPlotting;
//		dataForPlotting.points = realisticData;
//		dataForPlotting.slope_a = fittedModel.getSlope();
//		dataForPlotting.intercept_b = fittedModel.getIntercept();
//
//		// Call the visualization function
//		visualizeModelWithOpenCV(dataForPlotting, "Calibration Fit Visualization");
//
//	}
//	catch (const std::exception& e) {
//		std::cerr << "An error occurred: " << e.what() << '\n';
//		return 1;
//	}
//
//	std::cout << "\n--- Test Finished. Closed visualization window. ---" << std::endl;
//	// std::cin.get(); // This can sometimes cause issues, can be commented out
//	return 0;
//}