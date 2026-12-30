// groupwork.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <iostream>
#include <string>
#include <cmath>
#pragma comment(lib, "opencv_world450d.lib")

using namespace cv;
using namespace std;

double averageGray(const Mat& img) {
    double sum = 0;

    for (int y = 0; y < img.rows; ++y) {
        for (int x = 0; x < img.size().width; ++x) {
            sum += img.at<uchar>(y, x);
        }
    }

    return sum / img.total();
}

Mat fusion(const Mat& ir, const Mat& vis) {
    double avgIr = averageGray(ir);
    double avgVis = averageGray(vis);

    double sum = 0;

    for (int y = 0; y < ir.rows; ++y) {
        for (int x = 0; x < ir.size().width; ++x) {
            sum += abs(ir.at<uchar>(y, x) - avgIr);
            sum += abs(vis.at<uchar>(y, x) - avgVis);
        }
    }

    double gain = 55.0 / (sum / ir.total() + 1);

    if (gain > 1.4)
        gain = 1.4;

    if (gain < 0.7)
        gain = 0.7;

    Mat result(ir.size(), CV_8U);

    for (int y = 0; y < ir.rows; ++y) {
        for (int x = 0; x < ir.size().width; ++x) {
            double a = ir.at<uchar>(y, x) - avgIr;
            double b = vis.at<uchar>(y, x) - avgVis;

            int value = lround(128 + gain * (a + b));

            if (value < 0)
                value = 0;

            if (value > 255)
                value = 255;

            result.at<uchar>(y, x) = (uchar)value;
        }
    }

    return result;
}

int main() {
    string names[6] = {
        "1.png", "2.png", "3.png",
        "4.jpg", "5.png", "6.jpg"
    };

    for (int i = 0; i < 6; ++i) {
        string name = names[i];

        Mat ir = imread("../Ir/" + name, IMREAD_GRAYSCALE);
        Mat vis = imread("../Vis/" + name, IMREAD_GRAYSCALE);

        if (ir.empty() || vis.empty() || ir.size() != vis.size()) {
            cout << "Check input: " << name << endl;
            return 1;
        }

        Mat result = fusion(ir, vis);

        if (!imwrite("../result/" + name, result)) {
            cout << "Check result folder: " << name << endl;
            return 2;
        }

        cout << "Saved: " << name << endl;
    }

    return 0;
}

// 运行程序: Ctrl + F5 或调试 >“开始执行(不调试)”菜单
// 调试程序: F5 或调试 >“开始调试”菜单

// 入门使用技巧: 
//   1. 使用解决方案资源管理器窗口添加/管理文件
//   2. 使用团队资源管理器窗口连接到源代码管理
//   3. 使用输出窗口查看生成输出和其他消息
//   4. 使用错误列表窗口查看错误
//   5. 转到“项目”>“添加新项”以创建新的代码文件，或转到“项目”>“添加现有项”以将现有代码文件添加到项目
//   6. 将来，若要再次打开此项目，请转到“文件”>“打开”>“项目”并选择 .sln 文件
