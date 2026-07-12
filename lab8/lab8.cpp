#include<iostream>
using namespace std;

struct Fraction {
    int num{}, den{};

    Fraction(int n, int d) {
        if (d == 0)
            throw 0;
        num = n;
        den = d;
    }
};

float add(const Fraction& a, const Fraction& b) {
    return ((a.num * b.den + b.num * a.den + 0.0) / (a.den * b.den));
}

float subtract(const Fraction& a, const Fraction& b) {
    return ((a.num * b.den - b.num * a.den + 0.0) / (a.den * b.den));
}

float multiply(const Fraction& a, const Fraction& b) {
    return ((a.num * b.num + 0.0) / (a.den * b.den));
}

float divide(const Fraction& a, const Fraction& b) {
    if (b.num == 0)
        throw 0;
    return ((a.num * b.den + 0.0) / (a.den * b.num));
}

int main() {
    setlocale(LC_ALL, "rus");
    try {
        int num{}, den{};

        cout << "Введите дробь a: ";
        cin >> num >> den;
        Fraction a(num, den);

        cout << "Введите дробь b: ";
        cin >> num >> den;
        Fraction b(num, den);

        cout << "a + b = " << add(a, b) << endl;
        cout << "a - b = " << subtract(a, b) << endl;
        cout << "a * b = " << multiply(a, b) << endl;
        cout << "a / b = " << divide(a, b) << endl;
    }
    catch (int error) {
        cout << "Знаменатель равен 0" << endl;
    }
}




#include<iostream>
#include<vector>
#include<algorithm>
#include<iomanip>
#include<windows.h>
using namespace std;

struct Student {
    string name{};
    int group{};
    int session[4];
};

void mean(const vector<Student>& S, vector<double>& mean_st, double& mean_all) {
    int sum_st{}, sum_all{};
    for (int i = 0; i < S.size(); i++) {
        sum_st = 0;
        for (int j = 0; j < 4; j++) {
            sum_st += S[i].session[j];
        }
        mean_st.push_back((sum_st + 0.0) / 4);
        sum_all += sum_st;
    }
    mean_all = (sum_all + 0.0) / (S.size() * 4);
}

void print_list(const vector<Student>& S, const vector<double>& mean_st, const double& mean_all) {
    cout << endl;
    cout << left;
    cout << setw(12) << "Имя" << setw(8) << "Группа" << setw(12) << "Оценки" << setw(6) << "Средняя\n";
    for (int i = 0; i < S.size(); i++) {
        cout << setw(12) << S[i].name << setw(8) << S[i].group;
        for (int j = 0; j < 4; j++) {
            cout << setw(3) << S[i].session[j];
        }
        cout << setw(6) << setprecision(2) << mean_st[i] << endl;
    }
    cout << "Общий средний балл: " << setprecision(2) << mean_all << endl;
}

void print_list4(const vector<Student>& S, const vector<double>& mean_st) {
    bool message{ true };
    cout << "\nСтуденты с баллом выше 4,0: ";
    for (int i = 0; i < S.size(); i++) {
        if (mean_st[i] > 4) {
            cout << endl << S[i].name << ", " << S[i].group;
            message = false;
        }
    }
    if (message)
        cout << "не найдено" << endl;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "rus");
    vector<Student> Studs{};
    for (int i = 0; i < 5; i++) {
        cout << "Введите данные для студента № " << i + 1 << ": ";
        Student stud{};
        cin >> stud.name;
        cin >> stud.group;
        for (int j = 0; j < 4; j++) {
            cin >> stud.session[j];
        }
        Studs.push_back(stud);
    }
    sort(Studs.begin(), Studs.end(), [](const Student& a, const Student& b) { return a.group < b.group; });
    vector<double> mean_st{};
    double mean_all{};
    mean(Studs, mean_st, mean_all);
    print_list(Studs, mean_st, mean_all);
    print_list4(Studs, mean_st);
}




#include<iostream>
#include<vector>
#include<algorithm>
#include<windows.h>
using namespace std;

struct Apartment {
    int number{};
    int area{};
    int rooms{};
};

struct Flat {
    string surname{};
    Apartment apartment{};
    int floor{};

    void print() {
        cout << "Квартира номер " << apartment.number << ": " << endl;
        cout << "-Площадь: " << apartment.area << endl;
        cout << "-Владелец: " << surname << endl;
        cout << "-Комнат: " << apartment.rooms << endl;
        cout << "-Этаж: " << floor << endl;
    }
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "rus");
    vector<Flat> Flats{};
    for (int i = 0; i < 5; i++) {
        cout << "Введите данные для квартиры № " << i + 1 << ": ";
        Flat flat{};
        cin >> flat.surname;
        cin >> flat.apartment.number;
        cin >> flat.apartment.area;
        cin >> flat.apartment.rooms;
        cin >> flat.floor;
        Flats.push_back(flat);
    }
    sort(Flats.begin(), Flats.end(), [](const Flat& a, const Flat& b) { return a.apartment.area < b.apartment.area; });
    cout << "\nСамая маленькая: " << endl;
    Flats[0].print();
    cout << "\nСамая большая: " << endl;
    Flats[Flats.size() - 1].print();
}
