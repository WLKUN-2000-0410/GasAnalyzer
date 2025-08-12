//#include <iostream>
//#include <opencv2/opencv.hpp>
//
//int main() {
//    // 打印出当前使用的OpenCV版本号
//    std::cout << "Hello, my self-built OpenCV version: " << CV_VERSION << std::endl;
//
//    // 创建一个640x480大小的黑色图像
//    cv::Mat image = cv::Mat::zeros(480, 640, CV_8UC3);
//
//    // 在图像上写字
//    cv::putText(image,
//        "Success! My Own x86 OpenCV!",
//        cv::Point(20, 240),
//        cv::FONT_HERSHEY_SIMPLEX,
//        1.0,
//        cv::Scalar(0, 255, 0), // 绿色
//        2);
//
//    // 创建一个窗口并显示图像
//    cv::imshow("Test Window", image);
//
//    // 等待用户按任意键后退出
//    cv::waitKey(0);
//
//    return 0;
//}