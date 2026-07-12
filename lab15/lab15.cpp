#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
using namespace std;
using namespace cv;

int size1{ 3 }, size2{};
Mat img{ imread("lab15_1.jpg") }, img_blur, img_gblur;

void onMouse(int EVENT, int x, int y, int flags, void* ustc) {
	if (EVENT == EVENT_LBUTTONDOWN) {
		blur(img, img_blur, Size(size1, size1));
		imshow("img_blur", img_blur);
		imwrite("imgs//blur" + to_string(size1) + ".jpg", img_blur);
	}

	if (EVENT == EVENT_RBUTTONDOWN) {
		size2 = size1 + size1 % 2 + 1;
		GaussianBlur(img, img_gblur, Size(size2, size2), 0);
		imshow("img_gblur", img_gblur);
		imwrite("imgs//gblur" + to_string(size2) + ".jpg", img_gblur);
	}
}

int main() {
	imshow("img", img);
	createTrackbar("Kernel", "img", &size1, 55);
	setMouseCallback("img", onMouse);
	waitKey(0);
}


#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
using namespace std;
using namespace cv;

int main() {
	int size1{ 3 }, size2{};
	Mat img, img_lmask2, img_mask1, mask2{ 0, -1, 0, -1, 5, -1, 0, -1, 0 }, mask1{ -1, -1, -1, -1, 8, -1, -1, -1, -1 };
	for (int i = 1; i < 7; i++) {
		img = imread("animals//im" + to_string(i) + ".jpg");
		filter2D(img, img_lmask2, -1, mask2);
		imwrite("animals//lmask2" + to_string(i) + ".jpg", img_lmask2);
		filter2D(img, img_mask1, -1, mask1);
		imwrite("animals//mask1" + to_string(i) + ".jpg", img_mask1);
	}
	waitKey(0);
}


#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
using namespace std;
using namespace cv;

int main() {
	Mat img{ imread("cards.jpg") }, img2;
	cvtColor(img, img2, COLOR_BGR2GRAY);
	imwrite("imgs//GRAY.jpg", img2);

	cvtColor(img, img2, COLOR_BGR2YCrCb);
	imwrite("imgs//YCrCb.jpg", img2);
	vector<Mat> ycbrb(3);
	split(img, ycbrb);
	imwrite("imgs//Y.jpg", ycbrb[0]);
	imwrite("imgs//Cb.jpg", ycbrb[1]);
	imwrite("imgs//Cr.jpg", ycbrb[2]);

	cvtColor(img, img2, COLOR_BGR2HSV);
	imwrite("imgs//HSV.jpg", img2);
	vector<Mat> hsv(3);
	split(img, hsv);
	imwrite("imgs//H.jpg", hsv[0]);
	imwrite("imgs//S.jpg", hsv[1]);
	imwrite("imgs//V.jpg", hsv[2]);

	waitKey(0);
}


#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
using namespace std;
using namespace cv;

Mat img2, img3;
int th{};

void onMouse(int EVENT, int x, int y, int flags, void* ustc) {
	if (EVENT == EVENT_LBUTTONDOWN) {
		imwrite("imgs//binar_" + to_string(th) + ".jpg", img3);
	}
}

int main() {
	Mat img{ imread("imgs//cards.jpg") };
	cvtColor(img, img2, COLOR_BGR2GRAY);
	imshow("img2", img2);

	createTrackbar("Threshold", "img2", &th, 255);
	img3 = Mat::zeros(Size(img2.size()), CV_8UC1);
	imshow("img3", img3);
	setMouseCallback("img3", onMouse);

	while (true) {
		//threshold(img2, img3, th, 255, THRESH_BINARY);
		for (int i = 0; i < img2.rows; i++)
			for (int j = 0; j < img2.cols; j++) {
				if (img2.at<uchar>(i, j) <= th)
					img3.at<uchar>(i, j) = 0;
				else
					img3.at<uchar>(i, j) = 255;
			}
		imshow("img3", img3);
		waitKey(1);
	}
	waitKey(0);
}


#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
using namespace std;
using namespace cv;

int q{};
Mat rgb{ imread("imgs//cards.jpg") }, ycbcr, new_y, new_ycbcr;
Mat new_rgb;
int q1{ 0 }, q2{ 255 }, q3{ 0 }, qmax{ 255 };

void onMouse(int EVENT, int x, int y, int flags, void* ustc) {
	if (EVENT == EVENT_LBUTTONDOWN) {
		new_y = Mat::zeros(Size(ycbcr.size()), CV_8UC1);
		vector <Mat> channels(3);
		split(ycbcr, channels);

		if (q2 <= q1)
			q2 = q1 + 1;
		if (qmax <= q3)
			qmax = q3 + 1;
		for (int i = 0; i < channels[0].rows; i++)
			for (int j = 0; j < channels[0].cols; j++) {
				q = channels[0].at<uchar>(i, j);
				if (q <= q1)
					new_y.at<uchar>(i, j) = q3;
				else if (q <= q2)
					new_y.at<uchar>(i, j) = q3 + (qmax - q3) * (q - q1) / (q2 - q1);
				else
					new_y.at<uchar>(i, j) = qmax;
			}
		channels[0] = new_y;
		merge(channels, new_ycbcr);
		imshow("ycbcr", new_ycbcr);
		cvtColor(new_ycbcr, new_rgb, COLOR_YCrCb2RGB);
		imshow("rgb", new_rgb);
		imwrite("linsc//img" + to_string(q1) + to_string(q2) + to_string(q3) + to_string(qmax) + ".jpg", new_rgb);
	}
}

int main() {
	imshow("rgb", rgb);
	cvtColor(rgb, ycbcr, COLOR_RGB2YCrCb);
	imshow("ycbcr", ycbcr);

	createTrackbar("q1", "rgb", &q1, 255);
	createTrackbar("q2", "rgb", &q2, 255);
	createTrackbar("q3", "rgb", &q3, 255);
	createTrackbar("q*max", "rgb", &qmax, 255);

	imshow("rgb", rgb);
	setMouseCallback("rgb", onMouse);
	waitKey(0);
}


#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
using namespace std;
using namespace cv;

int gamma{ 9 };
float power{};
Mat rgb{ imread("imgs//cards.jpg") }, ycbcr, new_y, new_ycbcr;
Mat new_rgb;

void onMouse(int EVENT, int x, int y, int flags, void* ustc) {
	if (EVENT == EVENT_LBUTTONDOWN) {
		power = (gamma + 1.0) / 10;
		new_y = Mat::zeros(Size(ycbcr.size()), CV_8UC1);
		vector <Mat> channels(3);
		split(ycbcr, channels);
		for (int i = 0; i < channels[0].rows; i++)
			for (int j = 0; j < channels[0].cols; j++) {
				new_y.at<uchar>(i, j) = pow(channels[0].at<uchar>(i, j), power) * pow(255, 1 - power);
			}
		channels[0] = new_y;
		merge(channels, new_ycbcr);
		cvtColor(new_ycbcr, new_rgb, COLOR_YCrCb2RGB);
		putText(new_ycbcr, "real gamma: " + to_string(power), Point(0, 20), FONT_HERSHEY_DUPLEX, 0.5, Scalar(0, 0, 0));
		imshow("ycbcr", new_ycbcr);
		imshow("rgb", new_rgb);
		imwrite("gamma//img" + to_string(power) + ".jpg", new_rgb);
	}
}

int main() {
	imshow("rgb", rgb);
	cvtColor(rgb, ycbcr, COLOR_RGB2YCrCb);
	imshow("ycbcr", ycbcr);
	createTrackbar("gamma", "rgb", &gamma, 100);
	imshow("rgb", rgb);
	setMouseCallback("rgb", onMouse);
	waitKey(0);
}



// 1. Загрузите изображение. Вычислите его гистограмму. Отобразите гистограмму исходного изображения.
// В OpenCV нет специальных методов для отображения графиков и гистограмм, поэтому ее можно отобразить,
// используя методы рисования, например с помощью ломаной линии. 
// Сохраните гистограмму, соответствующую исходному изображению. 
// 2. Примените к исходному изображению метод линейной растяжки гистограммы.
// Отобразите изображение, полученное в результате обработки и гистограмму, соответствующую обработанному изображению.
// 3. Примените к исходному изображению метод нормализации гистограммы.
// Отобразите изображение, полученное в результате обработки и гистограмму, соответствующую обработанному изображению.

#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
#include <filesystem>
using namespace std;
using namespace cv;

Mat normalizeHistogram(Mat src) {
	Mat dst;
	normalize(src, dst, 0, 255, NORM_MINMAX);
	return dst;
}

Mat drawHistogram(Mat img, string title, bool save = false, string filename = "") {
	Mat hist;
	int histSize[1] = { 256 };
	int channels[1] = { 0 };
	float hr1[] = { 0, 256 };
	const float* ranges[] = { hr1 };
	calcHist(&img, 1, channels, Mat(), hist, 1, histSize, ranges, true, false);

	Mat hist_display = Mat::zeros(Size(512, 300), CV_8UC3);
	normalize(hist, hist, 0, 200, NORM_MINMAX);

	for (int i = 0; i < 256; i++) {
		int height = (int)hist.at<float>(i, 0);
		line(hist_display,
			Point(i * 2, 300 - height),
			Point(i * 2, 300),
			Scalar(55, 225, 225),
			1);
	}
	putText(hist_display, title, Point(10, 20), FONT_HERSHEY_SIMPLEX, 0.5, Scalar(255, 255, 255), 1);
	imshow(title, hist_display);
	imwrite(filename, hist_display);
	return hist_display;
}

Mat linearStretch(Mat src) {
	Mat dst;
	double minVal, maxVal;
	minMaxLoc(src, &minVal, &maxVal);

	src.convertTo(dst, CV_8UC1, 255.0 / (maxVal - minVal), -minVal * 255.0 / (maxVal - minVal));

	return dst;
}

int main() {
	filesystem::create_directories("imgs");

	Mat orimg = imread("imgs/snow.jpg");
	if (orimg.empty()) {
		cout << "Error: Cannot load image 'imgs/snow.jpg'" << endl;
		return -1;
	}

	Mat img;
	cvtColor(orimg, img, COLOR_BGR2GRAY);
	imshow("Original Image", img);
	imwrite("imgs/01_original_grayscale.jpg", img);

	drawHistogram(img, "Original Histogram", true, "imgs/01_original_histogram.jpg");

	Mat stretched = linearStretch(img);
	imshow("Linear Stretched Image", stretched);
	imwrite("imgs/02_linear_stretched.jpg", stretched);
	drawHistogram(stretched, "Linear Stretched Histogram", true, "imgs/02_linear_stretched_histogram.jpg");

	Mat equalized;
	equalizeHist(img, equalized);
	imshow("Equalized Image", equalized);
	imwrite("imgs/03_equalized.jpg", equalized);
	drawHistogram(equalized, "Equalized Histogram", true, "imgs/03_equalized_histogram.jpg");
	waitKey(0);
}
