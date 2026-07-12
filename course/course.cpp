#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
#include <locale.h>
#include <string>
#include <cmath>
using namespace std;
using namespace cv;

// глобальные переменные для хранения изображений
Mat imageOriginal, imageCurrent, imageBackup;
Rect selectedRoi;                  // выделенная область для перемещения
bool isRoiSelected{};              // флаг выделения области
string userChoice{ "7" }, coordText{};  // выбор пользователя и текст координат
// параметры яркости (255 = без изменений)
int redBrightness{ 255 }, greenBrightness{ 255 }, blueBrightness{ 255 }, grayBrightness{ 255 };
int scaleFactor{}, thresholdValue{};    // коэффициент масштабирования и порог бинаризации
// переменные для пороговой сегментации
Mat segOriginal, segResult, segMask;
int redMin = 0, redMax = 255;
int greenMin = 0, greenMax = 255;
int blueMin = 0, blueMax = 255;
Mat coordWindow = Mat(30, 300, CV_8UC3, Scalar(255, 255, 255));  // окно для вывода координат

// прототипы функций
void showCoordinates(int event, int x, int y, int flags, void* userdata);
void moveRoiArea(int event, int x, int y, int flags, void* userdata);
void adjustColorBrightness(int pos, void* userdata);
void adjustGrayBrightness(int pos, void* userdata);
void scaleVertical(int pos, void* userdata);
void applyBinaryThreshold(int pos, void* userdata);
Mat drawSingleHistogram(Mat channel, string windowTitle);
vector<Mat> applyLinearStretching(Mat channel, string channelName);
void updateColorMask();
void pickColorRange(int event, int x, int y, int flags, void* userdata);
void onTrackbarUpdate(int, void*);

int main() {
    setlocale(LC_ALL, "rus");           // русский язык в консоли
    string menu{ "Меню:\n0. Выход\n1. Перемещение области\n2. Изменение средней яркости\n3. Уменьшение по вертикали\n4. Бинаризация\n5. Гистограмма\n6. Пороговая сегментация\n7. Загрузка изображения\n8. Сохранение изображения\n9. Отменить все изменения\nВыберите вариант: " };
    string path{}, ext{};               // путь к файлу и расширение

    while (userChoice != "0") {
        if (userChoice == "1") {
            // выделение и перемещение прямоугольной области
            cout << "\nДля перемещения выделите область, нажмите Enter и кликните левой клавишей мыши на нужную точку\nДля выхода из режима перемещения нажмите Enter два раза\n\n";
            selectedRoi = selectROI("img", imageCurrent, false);
            isRoiSelected = true;
            setMouseCallback("img", moveRoiArea);
            waitKey(0);
            isRoiSelected = false;
        }
        else if (userChoice == "2") {
            // изменение средней яркости
            imageBackup = imageCurrent.clone();
            namedWindow("brightness");
            if (imageCurrent.type() == CV_8UC1) {       // полутоновое изображение
                grayBrightness = 255;
                resizeWindow("brightness", Size(500, 40));
                createTrackbar("brightness", "brightness", &grayBrightness, 510, adjustGrayBrightness);
            }
            else {                                       // цветное изображение
                redBrightness = greenBrightness = blueBrightness = 255;
                resizeWindow("brightness", Size(500, 120));
                createTrackbar("R", "brightness", &redBrightness, 510, adjustColorBrightness);
                createTrackbar("G", "brightness", &greenBrightness, 510, adjustColorBrightness);
                createTrackbar("B", "brightness", &blueBrightness, 510, adjustColorBrightness);
            }
            waitKey(0);
            destroyWindow("brightness");
        }
        else if (userChoice == "3") {
            // уменьшение масштаба по вертикали методом ближайшего соседа
            imageBackup = imageCurrent.clone();
            namedWindow("scale");
            resizeWindow("scale", Size(500, 40));
            createTrackbar("scale", "scale", &scaleFactor, floor(log2(imageBackup.rows / 20)), scaleVertical);
            waitKey(0);
            destroyWindow("scale");
        }
        else if (userChoice == "4") {
            // бинаризация с предварительным преобразованием в полутон
            Mat gray(imageCurrent.rows, imageCurrent.cols, CV_8UC1);
            if (imageCurrent.channels() > 1) {
                for (int i = 0; i < imageCurrent.rows; i++) {
                    for (int j = 0; j < imageCurrent.cols; j++) {
                        // формула Y = 0.3R + 0.59G + 0.11B
                        gray.at<uchar>(i, j) = round(imageCurrent.at<Vec3b>(i, j)[2] * 0.3 +
                            imageCurrent.at<Vec3b>(i, j)[1] * 0.59 +
                            imageCurrent.at<Vec3b>(i, j)[0] * 0.11);
                    }
                }
                imageCurrent = gray.clone();
            }
            imageBackup = imageCurrent.clone();
            namedWindow("binary");
            resizeWindow("binary", Size(500, 40));
            createTrackbar("threshold", "binary", &thresholdValue, 255, applyBinaryThreshold);
            applyBinaryThreshold(0, 0);
            waitKey(0);
            destroyAllWindows();
            imshow("img", imageCurrent);
        }
        else if (userChoice == "5") {
            // линейная растяжка гистограммы
            imshow("oldimg", imageCurrent);
            Mat channels[3];
            if (imageCurrent.channels() > 1) {
                Mat combined;
                split(imageCurrent, channels);
                vector<Mat> histBlue = applyLinearStretching(channels[0], "blue");
                vector<Mat> histGreen = applyLinearStretching(channels[1], "green");
                vector<Mat> histRed = applyLinearStretching(channels[2], "red");

                channels[0] = histBlue[0];
                channels[1] = histGreen[0];
                channels[2] = histRed[0];
                merge(channels, 3, imageCurrent);

                // объединение гистограмм трёх каналов в одно окно
                for (int i : { 1, 2 }) {
                    int height = histBlue[i].rows + histGreen[i].rows + histRed[i].rows;
                    int width = histBlue[i].cols;
                    combined = Mat::zeros(height, width, CV_8UC3);

                    histBlue[i].copyTo(combined(Rect(0, 0, histBlue[i].cols, histBlue[i].rows)));
                    histGreen[i].copyTo(combined(Rect(0, histBlue[i].rows, histGreen[i].cols, histGreen[i].rows)));
                    histRed[i].copyTo(combined(Rect(0, histBlue[i].rows + histGreen[i].rows, histRed[i].cols, histRed[i].rows)));

                    imshow("all_histograms" + to_string(i), combined);
                }
            }
            else {
                vector<Mat> hists = applyLinearStretching(imageCurrent, "gray");
                imageCurrent = hists[0];
                imshow("hist_before", hists[1]);
                imshow("hist_after", hists[2]);
            }

            imshow("img", imageCurrent);
            waitKey(0);
            destroyAllWindows();
            imshow("img", imageCurrent);
            imshow("coordinates", coordWindow);
        }
        else if (userChoice == "6") {
            // пороговая сегментация RGB
            if (imageCurrent.channels() == 1) {
                cout << "Ошибка! Пороговая сегментация по цвету RGB не работает с чёрно-белыми изображениями\n";
            }
            else {
                segOriginal = imageCurrent;
                namedWindow("original", WINDOW_NORMAL);
                namedWindow("mask", WINDOW_NORMAL);

                createTrackbar("R_min", "original", &redMin, 255, onTrackbarUpdate);
                createTrackbar("R_max", "original", &redMax, 255, onTrackbarUpdate);
                createTrackbar("G_min", "original", &greenMin, 255, onTrackbarUpdate);
                createTrackbar("G_max", "original", &greenMax, 255, onTrackbarUpdate);
                createTrackbar("B_min", "original", &blueMin, 255, onTrackbarUpdate);
                createTrackbar("B_max", "original", &blueMax, 255, onTrackbarUpdate);

                setMouseCallback("original", pickColorRange);  // выбор диапазона по щелчку

                imshow("original", segOriginal);
                waitKey(0);
                destroyAllWindows();
                imshow("img", imageCurrent);
                imshow("coordinates", coordWindow);
            }
        }
        else if (userChoice == "7") {
            // загрузка изображения из файла
            Mat loaded;
            cout << "Введите путь к изображению: ";
            cin >> path;
            if (path == "0")
                path = "img2.jpg";
            loaded = imread(path);
            if (imageOriginal.empty() && loaded.empty()) {
                while (loaded.empty()) {
                    cout << "Ошибка! Введите верный путь к изображению: ";
                    cin >> path;
                    loaded = imread(path);
                }
                imageOriginal = loaded.clone();
                imageCurrent = imageOriginal.clone();
            }
            else if (loaded.empty())
                cout << "Ошибка! Вы ввели неверный путь к изображению. Изображение остается прежним" << endl;
            else {
                Mat loaded = imread(path);

                // проверка: является ли цветное изображение фактически полутоновым (R=G=B)
                if (loaded.channels() == 3) {
                    bool isGrayscale = true;
                    for (int i = 0; i < loaded.rows; i++) {
                        for (int j = 0; j < loaded.cols; j++) {
                            Vec3b pixel = loaded.at<Vec3b>(i, j);
                            if (pixel[0] != pixel[1] || pixel[1] != pixel[2]) {
                                isGrayscale = false;
                                break;
                            }
                        }
                        if (!isGrayscale) break;
                    }

                    if (isGrayscale) {
                        // преобразование в одноканальное изображение
                        Mat gray(loaded.rows, loaded.cols, CV_8UC1);
                        for (int i = 0; i < loaded.rows; i++) {
                            for (int j = 0; j < loaded.cols; j++) {
                                gray.at<uchar>(i, j) = loaded.at<Vec3b>(i, j)[0];
                            }
                        }
                        loaded = gray;
                        cout << "Изображение оттенков серого, преобразовано в одноканальное" << endl;
                    }
                }

                imageOriginal = loaded.clone();
                imageCurrent = imageOriginal.clone();
                size_t pos = path.find_last_of('.');
                ext = path.substr(pos + 1);
            }
            imshow("img", imageCurrent);
            imshow("coordinates", coordWindow);
            waitKey(25);
            setMouseCallback("img", showCoordinates);
            waitKey(0);
        }
        else if (userChoice == "8") {
            // сохранение изображения в файл
            cout << "Введите путь к изображению (название без расширения): ";
            cin >> path;
            if (imwrite(path + "." + ext, imageCurrent))
                cout << "Изображение сохранено :)" << endl;
            else
                cout << "Ошибка! Изображение не сохранено" << endl;
            waitKey(0);
        }
        else if (userChoice == "9") {
            // отмена всех изменений (возврат к исходному)
            imageCurrent = imageOriginal.clone();
            imshow("img", imageCurrent);
            imshow("coordinates", coordWindow);
        }
        else {
            cout << "Ошибка! Нет такого варианта\n";
        }
        waitKey(25);
        setMouseCallback("img", showCoordinates);
        cout << "\n" + menu;
        cin >> userChoice;
    }
    cout << "Вы вышли из программы";
    destroyAllWindows();
}

// вывод координат и значений пикселя при движении мыши
void showCoordinates(int event, int x, int y, int flags, void* userdata) {
    coordWindow = Mat(30, 300, CV_8UC3, Scalar(255, 255, 255));  // белый фон окна координат

    if (x < 0 || y < 0 || x >= imageCurrent.cols || y >= imageCurrent.rows) return;

    if (imageCurrent.channels() == 1) {
        int intensity = imageCurrent.at<uchar>(y, x);
        coordText = "(" + to_string(x) + "," + to_string(y) + "), I=" + to_string(intensity);
    }
    else {
        Vec3b pixel = imageCurrent.at<Vec3b>(y, x);  // формат BGR
        coordText = "(" + to_string(x) + "," + to_string(y) + "), (R=" + to_string((int)pixel[2]) +
            ", G=" + to_string((int)pixel[1]) + ", B=" + to_string((int)pixel[0]) + ") ";
    }
    putText(coordWindow, coordText, Point(0, 15), FONT_HERSHEY_DUPLEX, 0.5, Scalar(0, 0, 0), 1);
    imshow("coordinates", coordWindow);
}

// перемещение выделенной области в новое положение
void moveRoiArea(int event, int x, int y, int flags, void* userdata) {
    if (event == EVENT_LBUTTONDOWN && isRoiSelected && userChoice == "1") {
        Mat roiCopy = imageCurrent(selectedRoi).clone();
        Rect newRoi(x, y, selectedRoi.width, selectedRoi.height);
        try {
            if (newRoi.x >= 0 && newRoi.y >= 0 &&
                newRoi.x + newRoi.width <= imageCurrent.cols &&
                newRoi.y + newRoi.height <= imageCurrent.rows) {
                rectangle(imageCurrent, selectedRoi, Scalar(255, 255, 255), FILLED);  // заливка старой области белым
                roiCopy(Rect(0, 0, newRoi.width, newRoi.height)).copyTo(imageCurrent(newRoi));
            }
            else
                cout << "Ошибка! Переместить область можно только внутри изображения" << endl;
        }
        catch (int e) {
            cout << "Ошибка! Попробуйте снова" << endl;
        }
        imshow("img", imageCurrent);
        selectedRoi = selectROI("img", imageCurrent, false);
        setMouseCallback("img", moveRoiArea);
    }
    showCoordinates(event, x, y, flags, userdata);
}

// изменение яркости для цветного изображения (по каналам R, G, B)
void adjustColorBrightness(int pos, void* userdata) {
    for (int i = 0; i < imageCurrent.rows; i++) {
        for (int j = 0; j < imageCurrent.cols; j++) {
            Vec3b pixel = imageBackup.at<Vec3b>(i, j);
            pixel[2] = saturate_cast<uchar>(pixel[2] + redBrightness - 255);
            pixel[1] = saturate_cast<uchar>(pixel[1] + greenBrightness - 255);
            pixel[0] = saturate_cast<uchar>(pixel[0] + blueBrightness - 255);
            imageCurrent.at<Vec3b>(i, j) = pixel;
        }
    }
    imshow("img", imageCurrent);
}

// изменение яркости для полутонового изображения
void adjustGrayBrightness(int pos, void* userdata) {
    for (int i = 0; i < imageCurrent.rows; i++) {
        for (int j = 0; j < imageCurrent.cols; j++) {
            uchar pixel = imageBackup.at<uchar>(i, j);
            imageCurrent.at<uchar>(i, j) = saturate_cast<uchar>(pixel + grayBrightness - 255);
        }
    }
    imshow("img", imageCurrent);
}

// уменьшение масштаба по вертикали методом ближайшего соседа
void scaleVertical(int pos, void* userdata) {
    int factor = pow(2, scaleFactor);                 // коэффициент уменьшения
    Mat scaled(imageBackup.rows / factor, imageBackup.cols, imageBackup.type());
    if (imageCurrent.channels() == 1) {
        for (int i = 0; i < scaled.rows; i++) {
            for (int j = 0; j < scaled.cols; j++) {
                scaled.at<uchar>(i, j) = imageBackup.at<uchar>(i * factor, j);  // прореживание строк
            }
        }
    }
    else {
        for (int i = 0; i < scaled.rows; i++) {
            for (int j = 0; j < scaled.cols; j++) {
                scaled.at<Vec3b>(i, j) = imageBackup.at<Vec3b>(i * factor, j);
            }
        }
    }
    imageCurrent = scaled.clone();
    imshow("img", imageCurrent);
}

// бинаризация: значение < порога -> 0, иначе -> 255
void applyBinaryThreshold(int pos, void* userdata) {
    for (int i = 0; i < imageBackup.rows; i++) {
        for (int j = 0; j < imageBackup.cols; j++) {
            imageCurrent.at<uchar>(i, j) = imageBackup.at<uchar>(i, j) < thresholdValue ? 0 : 255;
        }
    }
    imshow("img", imageCurrent);
    waitKey(10);
}

// построение гистограммы для одного канала
Mat drawSingleHistogram(Mat channel, string windowTitle) {
    Mat hist;
    int histSize = 256;
    float range[] = { 0, 256 };
    const float* histRange = { range };
    calcHist(&channel, 1, { 0 }, Mat(), hist, 1, &histSize, &histRange, true, false);

    Mat histDisplay = Mat::zeros(100, 512, CV_8UC3);
    normalize(hist, hist, 0, histDisplay.rows, NORM_MINMAX, -1, Mat());  // нормировка для отображения

    int binWidth = cvRound((double)histDisplay.cols / histSize);

    for (int i = 0; i < histSize; i++) {
        int height = cvRound(hist.at<float>(i));
        rectangle(histDisplay,
            Point(i * binWidth, histDisplay.rows - height),
            Point((i + 1) * binWidth - 1, histDisplay.rows),
            Scalar(55, 225, 225), FILLED);
    }
    putText(histDisplay, windowTitle, Point(100, 15), FONT_HERSHEY_DUPLEX, 0.5, Scalar(255, 255, 255), 1);
    return histDisplay;
}

// линейное контрастирование гистограммы (растяжка на весь диапазон 0-255)
vector<Mat> applyLinearStretching(Mat channel, string channelName) {
    double minVal{ 256 }, maxVal{};
    Mat histBefore = drawSingleHistogram(channel, channelName + "_before");

    // поиск минимального и максимального значения яркости
    for (int i = 0; i < channel.rows; i++) {
        for (int j = 0; j < channel.cols; j++) {
            if (channel.at<uchar>(i, j) < minVal)
                minVal = channel.at<uchar>(i, j);
            if (channel.at<uchar>(i, j) > maxVal)
                maxVal = channel.at<uchar>(i, j);
        }
    }

    // коэффициенты линейного преобразования g = a + b*f
    double scale = 255 / (maxVal - minVal);
    double offset = -scale * minVal;

    for (int i = 0; i < channel.rows; i++) {
        for (int j = 0; j < channel.cols; j++) {
            channel.at<uchar>(i, j) = saturate_cast<uchar>(offset + scale * channel.at<uchar>(i, j));
        }
    }

    Mat histAfter = drawSingleHistogram(channel, channelName + "_after");
    return { channel, histBefore, histAfter };
}

// создание маски и закраска выделенной области
void updateColorMask() {
    segMask = Mat::zeros(segOriginal.size(), CV_8UC1);

    // формирование бинарной маски по диапазонам R, G, B
    for (int i = 0; i < segOriginal.rows; i++) {
        for (int j = 0; j < segOriginal.cols; j++) {
            Vec3b pixel = segOriginal.at<Vec3b>(i, j);
            int R = pixel[2];
            int G = pixel[1];
            int B = pixel[0];

            if (R >= redMin && R <= redMax &&
                G >= greenMin && G <= greenMax &&
                B >= blueMin && B <= blueMax) {
                segMask.at<uchar>(i, j) = 255;
            }
        }
    }

    segResult = segOriginal.clone();

    // закраска области, попавшей в маску
    for (int i = 0; i < segResult.rows; i++) {
        for (int j = 0; j < segResult.cols; j++) {
            if (segMask.at<uchar>(i, j) == 255) {
                segResult.at<Vec3b>(i, j)[0] = 140;  // B (синий)
                segResult.at<Vec3b>(i, j)[1] = 20;   // G (зелёный)
                segResult.at<Vec3b>(i, j)[2] = 65;   // R (красный) -> итоговый цвет magenta
            }
        }
    }
    imshow("mask", segMask);
    imageCurrent = segResult.clone();
    imshow("img", imageCurrent);
}

// выбор цветового диапазона по щелчку мыши (пиксель ±30)
void pickColorRange(int event, int x, int y, int flags, void* userdata) {
    if (event == EVENT_LBUTTONDOWN) {
        Vec3b pixel = segOriginal.at<Vec3b>(y, x);
        int R = pixel[2];
        int G = pixel[1];
        int B = pixel[0];

        redMin = max(0, R - 30);
        redMax = min(255, R + 30);
        greenMin = max(0, G - 30);
        greenMax = min(255, G + 30);
        blueMin = max(0, B - 30);
        blueMax = min(255, B + 30);

        setTrackbarPos("R_min", "original", redMin);
        setTrackbarPos("R_max", "original", redMax);
        setTrackbarPos("G_min", "original", greenMin);
        setTrackbarPos("G_max", "original", greenMax);
        setTrackbarPos("B_min", "original", blueMin);
        setTrackbarPos("B_max", "original", blueMax);

        updateColorMask();

        cout << "Выбран цвет: R=" << R << " G=" << G << " B=" << B << endl;
        cout << "Диапазоны: R[" << redMin << "," << redMax << "] "
            << "G[" << greenMin << "," << greenMax << "] "
            << "B[" << blueMin << "," << blueMax << "]" << endl;
    }
}

// обновление маски при движении ползунков
void onTrackbarUpdate(int, void*) {
    updateColorMask();
}