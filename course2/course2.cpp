#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
#include <locale.h>
#include <string>
#include <cmath>
using namespace std;
using namespace cv;

Mat imageOriginal, img, imageBackup;  // глобальные переменные для хранения изображений
Rect selectedRoi;  // выделенная область для перемещения
bool isRoiSelected{};  // флаг выделения области
string userChoice{ "7" }, coordText{};  // выбор пользователя и текст координат
int regHeight{}, regWidth{};
int scaleFactor{}, x0{ 255 }, y1_{ 255 };  // коэффициент масштабирования и порог
Mat segOriginal, segResult, segMask;  // переменные для пороговой сегментации
int crMin = 0, crMax = 255;
int cbMin = 0, cbMax = 255;
int yMin = 0, yMax = 255;
Mat coordWindow = Mat(30, 300, CV_8UC3, Scalar(255, 255, 255));  // окно для вывода координат

void showCoordinates(int event, int x, int y, int flags, void* userdata);
void moveRoiArea(int event, int x, int y, int flags, void* userdata);
void cutRegion(int event, int x, int y, int flags, void* userdata);
void toSmallSize(int pos, void* userdata);
Mat solarization(Mat channel);
void applySolarization(int pos, void* userdata);
Mat drawHistogram(Mat channel, string windowTitle);
vector<Mat> applyLinearStretching(Mat channel, string channelName); // внутри вызывается drawHistogram()
void updateColorMask();
void pickColorRange(int event, int x, int y, int flags, void* userdata);
void onTrackbarUpdate(int, void*); // вызывает updateColorMask()

int main() {
    setlocale(LC_ALL, "rus");           // русский язык в консоли
    string menu{ "Меню:\n0. Выход\n1. Перемещение области\n2. Вывод области в окно\n3. Уменьшение\n4. Соляризация\n5. Линейная растяжка гистограммы\n6. Пороговая сегментация\n7. Загрузка изображения\n8. Сохранение изображения\n9. Отменить все изменения\nВыберите вариант: " };
    string path{}, ext{};               // путь к файлу и расширение

    while (userChoice != "0") {
        if (userChoice == "1") {  // выделение и перемещение прямоугольной области
            cout << "\nДля перемещения выделите область, нажмите Enter и кликните левой клавишей мыши на нужную точку\nДля выхода из режима перемещения нажмите Enter два раза\n\n";
            selectedRoi = selectROI("img", img, false);
            isRoiSelected = true;
            setMouseCallback("img", moveRoiArea);
            waitKey(0);
            isRoiSelected = false;
        }
        else if (userChoice == "2") {  // вывод выбранной области в окно
            namedWindow("settings");
            resizeWindow("settings", Size(500, 80));
            regWidth = img.cols / 2;
            regHeight = img.rows / 2;
            createTrackbar("width", "settings", &regWidth, img.cols);
            createTrackbar("height", "settings", &regHeight, img.rows);
            setMouseCallback("img", cutRegion);
            waitKey(0);
            destroyAllWindows();
            imshow("img", img);
            imshow("coordinates", coordWindow);
        }
        else if (userChoice == "3") {  // уменьшение масштаба методом ближайшего соседа
            imageBackup = img.clone();
            namedWindow("scale");
            resizeWindow("scale", Size(500, 40));
            createTrackbar("scale", "scale", &scaleFactor, fmin(floor(log2(imageBackup.cols / 20)), floor(log2(imageBackup.rows / 20))), toSmallSize);
            waitKey(0);
            destroyWindow("scale");
        }
        else if (userChoice == "4") {  // соляризация
            imageBackup = img.clone();
            namedWindow("solarization");
            resizeWindow("solarization", Size(500, 80));
            createTrackbar("q1", "solarization", &x0, 255, applySolarization);
            createTrackbar("q*max", "solarization", &y1_, 255, applySolarization);
            waitKey(0);
            destroyAllWindows();
            imshow("img", img);
            imshow("coordinates", coordWindow);
        }
        else if (userChoice == "5") {  // линейная растяжка гистограммы
            imshow("oldimg", img);
            Mat channels[3];
            if (img.channels() > 1) {
                split(img, channels);
                vector<Mat> histBlue = applyLinearStretching(channels[0], "blue");
                vector<Mat> histGreen = applyLinearStretching(channels[1], "green");
                vector<Mat> histRed = applyLinearStretching(channels[2], "red");

                channels[0] = histBlue[0];
                channels[1] = histGreen[0];
                channels[2] = histRed[0];
                merge(channels, 3, img);

                // объединение гистограмм трёх каналов в одно окно
                Mat combined;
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
                vector<Mat> hists = applyLinearStretching(img, "gray");
                img = hists[0];
                imshow("hist_before", hists[1]);
                imshow("hist_after", hists[2]);
            }
            imshow("img", img);
            waitKey(0);
            destroyAllWindows();
            imshow("img", img);
            imshow("coordinates", coordWindow);
        }
        else if (userChoice == "6") {  // пороговая сегментация
            if (img.channels() == 1) {
                cout << "Ошибка! Пороговая сегментация по цвету RGB не работает с чёрно-белыми изображениями\n";
            }
            else {
                cvtColor(img, segOriginal, COLOR_BGR2YCrCb);
                namedWindow("original", WINDOW_NORMAL);
                namedWindow("mask", WINDOW_NORMAL);

                createTrackbar("Y_min", "original", &yMin, 255, onTrackbarUpdate);
                createTrackbar("Y_max", "original", &yMax, 255, onTrackbarUpdate);
                createTrackbar("Cr_min", "original", &crMin, 255, onTrackbarUpdate);
                createTrackbar("Cr_max", "original", &crMax, 255, onTrackbarUpdate);
                createTrackbar("Cb_min", "original", &cbMin, 255, onTrackbarUpdate);
                createTrackbar("Cb_max", "original", &cbMax, 255, onTrackbarUpdate);

                setMouseCallback("original", pickColorRange);  // выбор диапазона по щелчку
                imshow("original", segOriginal);
                waitKey(0);
                destroyAllWindows();
                imshow("img", img);
                imshow("coordinates", coordWindow);
            }
        }
        else if (userChoice == "7") {  // загрузка изображения из файла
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
                img = imageOriginal.clone();
            }
            else if (loaded.empty())
                cout << "Ошибка! Вы ввели неверный путь к изображению. Изображение остается прежним" << endl;
            else {
                // проверка: является ли цветное изображение фактически полутоновым (R=G=B)                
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
                    cvtColor(loaded, loaded, COLOR_BGR2GRAY);
                    cout << "Изображение оттенков серого, преобразовано в одноканальное" << endl;
                }
                imageOriginal = loaded.clone();
                img = imageOriginal.clone();
                size_t pos = path.find_last_of('.');
                ext = path.substr(pos + 1);
            }
            imshow("img", img);
            imshow("coordinates", coordWindow);
            waitKey(25);
            setMouseCallback("img", showCoordinates);
            waitKey(0);
        }
        else if (userChoice == "8") {  // сохранение изображения в файл
            cout << "Введите путь к изображению (название без расширения): ";
            cin >> path;
            if (imwrite(path + "." + ext, img))
                cout << "Изображение сохранено :)" << endl;
            else
                cout << "Ошибка! Изображение не сохранено" << endl;
            waitKey(0);
        }
        else if (userChoice == "9") {  // отмена всех изменений (возврат к исходному)
            img = imageOriginal.clone();
            imshow("img", img);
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

    if (x < 0 || y < 0 || x >= img.cols || y >= img.rows) return;

    if (img.channels() == 1) {
        int intensity = img.at<uchar>(y, x);
        coordText = "(" + to_string(x) + "," + to_string(y) + "), I=" + to_string(intensity);
    }
    else {
        Vec3b pixel = img.at<Vec3b>(y, x);  // формат BGR
        coordText = "(" + to_string(x) + "," + to_string(y) + "), (R=" + to_string((int)pixel[2]) +
            ", G=" + to_string((int)pixel[1]) + ", B=" + to_string((int)pixel[0]) + ") ";
    }
    putText(coordWindow, coordText, Point(0, 15), FONT_HERSHEY_DUPLEX, 0.5, Scalar(0, 0, 0), 1);
    imshow("coordinates", coordWindow);
}

// перемещение выделенной области в новое положение
void moveRoiArea(int event, int x, int y, int flags, void* userdata) {
    if (event == EVENT_LBUTTONDOWN && isRoiSelected && userChoice == "1") {
        Mat roiCopy = img(selectedRoi).clone();
        Rect newRoi(x, y, selectedRoi.width, selectedRoi.height);
        try {
            if (newRoi.x >= 0 && newRoi.y >= 0 && newRoi.x + newRoi.width <= img.cols && newRoi.y + newRoi.height <= img.rows) {
                rectangle(img, selectedRoi, Scalar(255, 255, 255), FILLED);  // заливка старой области белым
                roiCopy.copyTo(img(newRoi));
            }
            else
                cout << "Ошибка! Переместить область можно только внутри изображения" << endl;
        }
        catch (int e) {
            cout << "Ошибка! Попробуйте снова" << endl;
        }
        imshow("img", img);
        selectedRoi = selectROI("img", img, false);
        setMouseCallback("img", moveRoiArea);
    }
    showCoordinates(event, x, y, flags, userdata);
}

// вывод области в окно
void cutRegion(int event, int x, int y, int flags, void* userdata) {
    if (event == EVENT_LBUTTONDOWN && userChoice == "2") {
        regWidth = regWidth < 20 ? 20 : regWidth;
        regHeight = regHeight < 20 ? 20 : regHeight;

        Rect regRect(x - regWidth / 2, y - regHeight / 2, regWidth, regHeight);
        if (regRect.x >= 0 && regRect.y >= 0 && regRect.x + regRect.width <= img.cols && regRect.y + regRect.height <= img.rows) {
            Mat region{ img(regRect) };
            if (img.channels() > 1) {
                Mat regChannels[3];
                split(region, regChannels);
                imshow("region", region);
                imshow("R", regChannels[2]);
                imshow("G", regChannels[1]);
                imshow("B", regChannels[0]);
            }
            else
                imshow("region", region);
        }
        else
            cout << "Ошибка! Вырезаемая область должна быть внутри изображения" << endl;
        setMouseCallback("img", cutRegion);
    }
    showCoordinates(event, x, y, flags, userdata);
}

// уменьшение масштаба методом ближайшего соседа
void toSmallSize(int pos, void* userdata) {
    int factor = pow(2, scaleFactor);                 // коэффициент уменьшения
    Mat scaled(imageBackup.rows / factor, imageBackup.cols / factor, imageBackup.type());
    if (img.channels() == 1) {
        for (int i = 0; i < scaled.rows; i++) {
            for (int j = 0; j < scaled.cols; j++) {
                scaled.at<uchar>(i, j) = imageBackup.at<uchar>(i * factor, j * factor);  // прореживание строк
            }
        }
    }
    else {
        for (int i = 0; i < scaled.rows; i++) {
            for (int j = 0; j < scaled.cols; j++) {
                scaled.at<Vec3b>(i, j) = imageBackup.at<Vec3b>(i * factor, j * factor);
            }
        }
    }
    img = scaled.clone();
    imshow("img", img);
}

// соляризация одного канала
Mat solarization(Mat channel) {
    double k1 = (x0 > 0) ? (double)y1_ / x0 : 0;
    double k2 = (255 > x0) ? (double)(-y1_) / (255 - x0) : 0;
    double b2 = y1_ - k2 * x0;
    Mat result = channel.clone();

    for (int i = 0; i < result.rows; i++) {
        for (int j = 0; j < result.cols; j++) {
            uchar val = result.at<uchar>(i, j);
            uchar newVal;
            if (val <= x0) {
                newVal = round(k1 * val);
            }
            else {
                newVal = round(max(0.0, k2 * val + b2));
            }
            result.at<uchar>(i, j) = newVal;
        }
    }
    return result;
}

// применение соляризации
void applySolarization(int pos, void* userdata) {
    Mat workingCopy = imageBackup.clone();
    if (workingCopy.channels() > 1) {
        Mat channels[3];
        split(workingCopy, channels);
        for (int i = 0; i < 3; i++) {
            channels[i] = solarization(channels[i]);
        }
        merge(channels, 3, img);
    }
    else {
        img = solarization(workingCopy);
    }
    imshow("img", img);
}

// построение гистограммы для одного канала
Mat drawHistogram(Mat channel, string windowTitle) {
    Mat hist;
    int histSize = 256;
    float range[] = { 0, 256 };
    const float* histRange = { range };
    calcHist(&channel, 1, { 0 }, Mat(), hist, 1, &histSize, &histRange, true, false);  // из примера

    int topMargin = 25;  // высота области для текста над гистограммой
    int histHeight = 100;  // высота самой гистограммы
    Mat histDisplay = Mat(histHeight + topMargin, 512, CV_8UC3, Scalar(255, 255, 255));
    normalize(hist, hist, 0, histHeight, NORM_MINMAX, -1, Mat()); // из интернета
    int rectWidth = 2;

    for (int i = 0; i < histSize; i++) {
        int rectHeight = cvRound(hist.at<float>(i));
        rectangle(histDisplay, Point(i * rectWidth, histDisplay.rows - rectHeight), Point((i + 1) * rectWidth - 1, histDisplay.rows), Scalar(180, 80, 100), FILLED);
    }
    putText(histDisplay, windowTitle, Point(10, topMargin - 8), FONT_HERSHEY_DUPLEX, 0.5, Scalar(0, 0, 0), 1);
    return histDisplay;
}

// линейное контрастирование гистограммы (растяжка на весь диапазон 0-255)
vector<Mat> applyLinearStretching(Mat channel, string channelName) {
    double minVal{ 256 }, maxVal{};
    Mat histBefore = drawHistogram(channel, channelName + "_before");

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
    double scale = 255 / (maxVal - minVal); // b
    double offset = -scale * minVal; // a

    for (int i = 0; i < channel.rows; i++) {
        for (int j = 0; j < channel.cols; j++) {
            channel.at<uchar>(i, j) = saturate_cast<uchar>(offset + scale * channel.at<uchar>(i, j));
        }
    }

    Mat histAfter = drawHistogram(channel, channelName + "_after");
    return { channel, histBefore, histAfter };
}

// создание маски и закраска выделенной области
void updateColorMask() {
    segMask = Mat::zeros(segOriginal.size(), CV_8UC1);

    // формирование бинарной маски по диапазонам
    for (int i = 0; i < segOriginal.rows; i++) {
        for (int j = 0; j < segOriginal.cols; j++) {
            Vec3b pixel = segOriginal.at<Vec3b>(i, j);
            int Y = pixel[0];
            int Cr = pixel[1];
            int Cb = pixel[2];

            if (Y >= yMin && Y <= yMax &&
                Cb >= cbMin && Cb <= cbMax &&
                Cr >= crMin && Cr <= crMax) {
                segMask.at<uchar>(i, j) = 255;
            }
        }
    }
    segResult = segOriginal.clone();
    cvtColor(segOriginal, segResult, COLOR_YCrCb2BGR);

    // закраска области, попавшей в маску
    for (int i = 0; i < segResult.rows; i++) {
        for (int j = 0; j < segResult.cols; j++) {
            if (segMask.at<uchar>(i, j) == 255) {
                segResult.at<Vec3b>(i, j)[0] = 180;  // B (синий)
                segResult.at<Vec3b>(i, j)[1] = 80;   // G (зелёный)
                segResult.at<Vec3b>(i, j)[2] = 100;   // R (красный)
            }
        }
    }
    imshow("mask", segMask);
    img = segResult.clone();
    imshow("img", img);
}

// выбор цветового диапазона по щелчку мыши (пиксель ±30)
void pickColorRange(int event, int x, int y, int flags, void* userdata) {
    if (event == EVENT_LBUTTONDOWN) {
        Vec3b pixel = segOriginal.at<Vec3b>(y, x);
        int Y = pixel[0];
        int Cr = pixel[1];
        int Cb = pixel[2];

        yMin = max(0, Y - 30);
        yMax = min(255, Y + 30);
        crMin = max(0, Cr - 30);
        crMax = min(255, Cr + 30);
        cbMin = max(0, Cb - 30);
        cbMax = min(255, Cb + 30);

        setTrackbarPos("Y_min", "original", yMin);
        setTrackbarPos("Y_max", "original", yMax);
        setTrackbarPos("Cr_min", "original", crMin);
        setTrackbarPos("Cr_max", "original", crMax);
        setTrackbarPos("Cb_min", "original", cbMin);
        setTrackbarPos("Cb_max", "original", cbMax);

        updateColorMask();

        cout << "Выбран цвет: Y=" << Y << " Cr=" << Cr << " Cb=" << Cb << endl;
        cout << "Диапазоны: Y[" << yMin << "," << yMax << "] "
            << "Cr[" << crMin << "," << crMax << "] "
            << "Cb[" << cbMin << "," << cbMax << "]" << endl;
    }
}

// обновление маски при движении ползунков
void onTrackbarUpdate(int, void*) {
    updateColorMask();
}
