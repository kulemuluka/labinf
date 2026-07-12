#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
using namespace std;
using namespace cv;

Mat img{ imread("shapes2.png") }, blurred, edges, kernel{ getStructuringElement(MORPH_RECT, Size(3, 3)) }, res;
int th1{}, th2{}, temp{};

void onMouse(int EVENT, int x, int y, int flags, void* ustc) {
	if (EVENT == EVENT_LBUTTONDOWN) {
		if (th1 > th2) {
			temp = th1;
			th1 = th2;
			th2 = temp;
		}
		Canny(blurred, edges, th1, th2);
		imshow("edges", edges);
	}
}

int main() {
	imshow("img", img);
	GaussianBlur(img, blurred, Size(5, 5), 1.5, 1.5);
	imshow("blurred", blurred);
	Canny(blurred, edges, th1, th2);
	imshow("edges", edges);
	createTrackbar("th1", "edges", &th1, 255);
	createTrackbar("th2", "edges", &th2, 255);
	setMouseCallback("edges", onMouse);
	erode(img, res, kernel);
	imshow("erode", res);
	dilate(img, res, kernel);
	imshow("dilate", res);
	waitKey(0);
}

#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
using namespace std;
using namespace cv;

Mat img{ imread("shapes2.png") }, hsv, res;
int hmin{}, smin{}, vmin{}, hmax{ 179 }, smax{ 255 }, vmax{ 255 };

void onMouse(int EVENT, int x, int y, int flags, void* ustc) {
	if (EVENT == EVENT_LBUTTONDOWN)
	{
		Scalar lowerb(hmin, smin, vmin);
		Scalar upperb(hmax, smax, vmax);
		inRange(hsv, lowerb, upperb, res);
		imshow("res", res);
	}
}

int main() {
	imshow("img", img);
	cvtColor(img, hsv, COLOR_BGR2HSV);
	imshow("hsv", hsv);
	imshow("res", hsv);
	createTrackbar("hmin", "res", &hmin, 179);
	createTrackbar("smin", "res", &smin, 255);
	createTrackbar("vmin", "res", &vmin, 255);
	createTrackbar("hmax", "res", &hmax, 179);
	createTrackbar("smax", "res", &smax, 255);
	createTrackbar("vmax", "res", &vmax, 255);
	setMouseCallback("res", onMouse);
	waitKey(0);
}

#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
using namespace std;
using namespace cv;

int main() {
	Mat image{ imread("shapes3.png") }, blurred, edges, kernel, dilated;
	vector<vector<Point>> contours, filtered;
	vector<Vec4i> hierarchy;

	imshow("original", image);
	GaussianBlur(image, blurred, Size(5, 5), 1.5, 1.5);
	imshow("blurred", blurred);

	Canny(blurred, edges, 20, 200);
	imshow("edges", edges);

	kernel = getStructuringElement(MORPH_RECT, Size(5, 5));
	dilate(edges, dilated, kernel);
	imshow("dilated", dilated);

	findContours(dilated, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_NONE);

	for (int i = 0; i < contours.size(); i++)
		if (contourArea(contours[i]) > 100)
			filtered.push_back(contours[i]);

	drawContours(image, filtered, -1, Scalar(50, 10, 255), 2);
	imshow("result", image);

	waitKey(0);
}

#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
using namespace std;
using namespace cv;

int main() {
	Mat image{ imread("shapes3.png") }, blurred, edges, kernel, dilated, result1{ image.clone() }, result2{ image.clone() }, result3{ image.clone() };
	vector<vector<Point>> contours, filtered;
	vector<Vec4i> hierarchy;

	imshow("original", image);
	GaussianBlur(image, blurred, Size(5, 5), 1.5, 1.5);
	imshow("blurred", blurred);

	Canny(blurred, edges, 20, 200);
	imshow("edges", edges);

	kernel = getStructuringElement(MORPH_RECT, Size(5, 5));
	dilate(edges, dilated, kernel);
	imshow("dilated", dilated);

	findContours(dilated, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_NONE);

	for (int i = 0; i < contours.size(); i++)
		if (contourArea(contours[i]) > 100)
			filtered.push_back(contours[i]);

	drawContours(result1, filtered, -1, Scalar(20, 30, 90), 2);
	imshow("result1", result1);

	vector<vector<Point>> conPoly(filtered.size());
	for (int i = 0; i < filtered.size(); i++)
		approxPolyDP(filtered[i], conPoly[i], arcLength(filtered[i], true) * 0.02, true);
	drawContours(result2, conPoly, -1, Scalar(20, 30, 90), 2);
	imshow("result2", result2);

	vector<Rect>boundRect(filtered.size());
	for (int i = 0; i < filtered.size(); i++)
		rectangle(result3, boundingRect(filtered[i]), Scalar(20, 30, 90), 2);
	imshow("result3", result3);
	waitKey(0);
}