#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
using namespace std;
using namespace cv;

int main() {
    const string path{ "img2.jpg" };
    Mat img{ imread(path) };
    imshow("image", img);

    vector<Mat> channels{};
    split(img, channels);
    imshow("B", channels[0]);
    imshow("G", channels[1]);
    imshow("R", channels[2]);

    Mat imgRGB;
    merge(channels, imgRGB);
    imshow("image2", imgRGB);
    waitKey(0);
}


#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
using namespace std;
using namespace cv;

int main() {
    string path{};
    Mat img{ Mat::zeros(Size(256, 128), CV_8UC1) };
    for (int i = 0; i < 128; i++)
        for (int j = 0; j < 256; j++)
            img.at<uchar>(i, j) = j;
    imshow("image", img);

    for (int k : {10, 30, 50, 100}) {
        path = "im" + to_string(k) + ".jpg";
        imwrite(path, img, { IMWRITE_JPEG_QUALITY, k });
        imshow(path, imread(path));
    }

    for (int l : {1, 4, 6, 9}) {
        path = "im" + to_string(l) + ".png";
        imwrite(path, img, { IMWRITE_PNG_COMPRESSION, l });
        imshow(path, imread(path));
    }

    waitKey(0);
}
