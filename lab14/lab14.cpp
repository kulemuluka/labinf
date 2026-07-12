#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <iostream>
#include <vector>
using namespace std;
using namespace cv;

int main() {
    Mat img{ Size(500, 500), CV_8UC3, Scalar(255, 255, 255) };

    circle(img, Point(110, 90), 50, Scalar(255, 190, 210), FILLED);
    putText(img, "circle", Point(60, 35), FONT_HERSHEY_DUPLEX, 0.75, Scalar(50, 90, 120), 2);

    ellipse(img, Point(350, 90), Size(80, 40), 20, 0, 360, Scalar(0, 255, 150), FILLED);
    putText(img, "ellipse", Point(275, 35), FONT_HERSHEY_DUPLEX, 0.75, Scalar(50, 90, 120), 2);

    rectangle(img, Point(30, 195), Point(120, 275), Scalar(255, 100, 100), 4);
    putText(img, "rectangle", Point(30, 185), FONT_HERSHEY_DUPLEX, 0.75, Scalar(50, 90, 120), 2);

    line(img, Point(180, 275), Point(280, 195), Scalar(225, 225, 55), 7);
    putText(img, "line", Point(180, 185), FONT_HERSHEY_DUPLEX, 0.75, Scalar(50, 90, 120), 2);

    vector<Point> p1{ Point(340, 215), Point(370, 295), Point(400, 205), Point(430, 275), Point(460, 195) };
    polylines(img, p1, false, Scalar(0, 150, 255), 3);
    putText(img, "zigzag", Point(340, 185), FONT_HERSHEY_DUPLEX, 0.75, Scalar(50, 90, 120), 2);

    Point p2[]{ {168,350}, {228,385}, {210,455}, {126,455}, {108,385} };
    fillConvexPoly(img, p2, 5, Scalar(115, 215, 215));
    putText(img, "pentagon", Point(108, 335), FONT_HERSHEY_DUPLEX, 0.75, Scalar(50, 90, 120), 2);

    vector<Point> p3{ {330, 340}, { 344,385 }, { 392,385 }, { 352,410 }, { 366,455 }, { 330,430 }, { 294,455 }, { 308,410 }, { 268,385 }, { 316,385 } };
    fillPoly(img, p3, Scalar(150, 100, 255));
    putText(img, "star", Point(268, 335), FONT_HERSHEY_DUPLEX, 0.75, Scalar(50, 90, 120), 2);

    Mat grayImg;
    cvtColor(img, grayImg, COLOR_BGR2GRAY);
    imshow("Цветное", img);
    imshow("Полутоновое", grayImg);
    imwrite("figures.png", img);
    imwrite("figures2.png", grayImg);
    waitKey(0);
}


#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <string>
#include <vector>
using namespace std;
using namespace cv;

struct Picture
{
    string name{};
    int height{}, width{};
};

int main() {
    Mat img{ imread("figures.png") };
    Mat img2;
    string name{};
    vector<Picture> pictures1{ {"VGA", 640, 480}, {"HD", 1280, 720}, {"FullHD", 1920, 1080}, {"4K", 3840, 2160}, {"8К", 7680, 4320} };
    vector<Picture> pictures2{ {"img", 3, 4}, {"img", 4, 3}, {"img", 16, 9}, {"img", 9, 16}, {"img", 3, 2}, {"img", 2, 3}, {"img", 7, 5}, {"img", 5, 7}, {"img", 1, 10}, {"img", 10, 1} };

    for (int i = 0; i < 5; i++) {
        resize(img, img2, Size(pictures1[i].height, pictures1[i].width));
        imwrite("lab14//" + pictures1[i].name + ".png", img2);
    }

    for (int i = 0; i < 10; i++) {
        resize(img, img2, Size(), pictures2[i].height, pictures2[i].width);
        name = "img" + to_string(pictures2[i].height) + "_" + to_string(pictures2[i].width);
        imwrite("lab14//" + name + ".png", img2);
    }

    rotate(img, img2, ROTATE_90_CLOCKWISE);
    imwrite("lab14//rotate90.png", img2);

    rotate(img, img2, ROTATE_180);
    imwrite("lab14//rotate180.png", img2);

    rotate(img, img2, ROTATE_90_COUNTERCLOCKWISE);
    imwrite("lab14//rotate270.png", img2);

    waitKey(0);
}


#include <iostream>
#include <locale.h>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <string>
#include <vector>
using namespace std;
using namespace cv;

int check(string s) {
    int result{};
    stringstream sstream(s);
    if (!(sstream >> result))
        throw invalid_argument("Ошибка! Введенная строка не является целым числом");
    if (result < 0 || result > 999)
        throw out_of_range("Ошибка! Введенное число находится вне диапазона от 0 до 999");
    return result;
}

int main() {
    setlocale(LC_ALL, "rus");
    int n{}, x{}, y{ 17 };
    string s;
    Mat img{ Size(200, 200), CV_8UC1, Scalar(0, 0, 0) };

    while (true) {
        try {
            cout << "Введите целое число от 0 до 999: ";
            getline(cin, s);
            n = check(s);
            if (x + to_string(n).size() * 20 > 200) {
                x = 0;
                y += 20;
                if (y > 200)
                    break;
            }
            putText(img, to_string(n), Point(x, y), FONT_HERSHEY_DUPLEX, 0.65, Scalar(255, 255, 255), 2);
            imshow("img", img);
            if (n < 10)
                x += 20;
            else if (n < 100)
                x += 40;
            else if (n < 1000)
                x += 60;
            waitKey(1);
        }
        catch (invalid_argument e) {
            cout << e.what() << endl;
        }
        catch (out_of_range e) {
            cout << e.what() << endl;
        }
    }
    waitKey(0);
}


#include <iostream>
#include <locale.h>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <string>
#include <vector>
using namespace std;
using namespace cv;

int main() {
    Mat img{ Size(1020, 400), CV_8UC1 };
    for (int i = 0; i < 255; i++)
        rectangle(img, Point(i * 4, 0), Point(i * 4 + 4, 400), Scalar(i), FILLED);
    imwrite("lab14//im5_original.png", img);
    for (int i : {10, 30, 50, 100})
        imwrite("lab14//im5_" + to_string(i) + ".jpg", img, { IMWRITE_JPEG_QUALITY, i });
    for (int i : {1, 4, 6, 9})
        imwrite("lab14//im5_" + to_string(i) + ".png", img, { IMWRITE_PNG_COMPRESSION, i });
    waitKey(0);
}


#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <iostream>
#include <vector>
using namespace std;
using namespace cv;

Mat tmpimg;
int i{}, myx{}, myy{};
bool marker{};

void click(int EVENT, int x, int y, int flags, void* ustc) {
    //1
    if (EVENT == EVENT_LBUTTONDOWN) {
        i++;
        string s = to_string(i) + ": (" + to_string(x) + ", " + to_string(y) + ")";
        cout << s + ", [" + to_string(tmpimg.at<Vec3b>(y, x)[0]) + ", " + to_string(tmpimg.at<Vec3b>(y, x)[1])
            + ", " + to_string(tmpimg.at<Vec3b>(y, x)[2]) + "]" << endl;
        putText(tmpimg, s, Point(x, y), FONT_HERSHEY_COMPLEX, 0.5, Scalar(0, 0, 0), 1);
        circle(tmpimg, Point(x, y), 1, Scalar(0, 0, 255), 2);
    }

    //2
    //if (EVENT == EVENT_LBUTTONDOWN) {
    //    myx = x;
    //    myy = y;
    //}
    //if (EVENT == EVENT_LBUTTONUP) {
    //    rectangle(tmpimg, Point(myx, myy), Point(x, y), Scalar(0, 0, 0), 3);
    //}

    //3
    //if (EVENT == EVENT_LBUTTONDOWN) {
    //    marker = true;
    //}
    //if (EVENT == EVENT_MOUSEMOVE) {
    //    if (marker)
    //        rectangle(tmpimg, Point(x, y), Point(x + 5, y + 5), Scalar(0, 0, 0), FILLED);
    //}
    //if (EVENT == EVENT_LBUTTONUP) {
    //    marker = false;
    //}

    imshow("img", tmpimg);
}

int main() {
    Mat img = imread("shapes.png");
    tmpimg = img.clone();
    imshow("img", tmpimg);
    setMouseCallback("img", click, (void*)(&tmpimg));
    waitKey(0);
}


#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <iostream>
#include <vector>
using namespace std;
using namespace cv;

Mat origImg, transfImg, tmpImg;
vector<Point2f> srcPoints;
vector<Point2f> dstPoints = { {0, 0}, {300, 0}, {300, 400}, {0, 400} };

void clickPoints(int EVENT, int x, int y, int flags, void* ustc) {
    if (EVENT == EVENT_LBUTTONDOWN && srcPoints.size() < 4) {
        srcPoints.push_back(Point2f(x, y));
        circle(tmpImg, Point(x, y), 7, Scalar(0, 0, 255), FILLED);
        imshow("original", tmpImg);

        if (srcPoints.size() == 4) {
            Mat M = getPerspectiveTransform(srcPoints, dstPoints);
            warpPerspective(origImg, transfImg, M, Size(300, 400));
            imshow("transformed", transfImg);
            imwrite("perspective_result.jpg", transfImg);
        }
    }
}

int main() {
    origImg = imread("cards.jpg");
    tmpImg = origImg.clone();
    transfImg = Mat::zeros(400, 300, origImg.type());
    imshow("original", tmpImg);
    setMouseCallback("original", clickPoints);
    waitKey(0);
}
