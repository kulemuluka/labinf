#include <iostream>
using namespace std;

int sum(int a, int b) {
	if (b - a == 1)
		return a + b;
	return a + sum(a + 1, b);
}

int main() {
	int a{}, b{};
	cin >> a >> b;
	if (a < b)
		cout << sum(a, b);
	else
		cout << "error";
}


#include <iostream>
using namespace std;

template <typename T>
T sum(T a, T b) {
	if (b == a + 1)
		return a + b;
	return a + sum(a + 1, b);
}

int main() {
	cout << sum(-2, 5) << endl;
	cout << sum(0.3, 2.3);
}


#include <iostream>
using namespace std;

template <typename T>
T calculation(T, T, T, T);
template <typename T>
T calculation(T, T, T);
template <typename T>
void displaying(T);

int main() {
	int a{}, b{}, c{}, x{};
	float a2{}, b2{}, c2{}, x2{};

	cout << "enter 4 int numbers: ";
	cin >> a >> b >> c >> x;
	displaying(calculation(a, b, c, x));

	cout << "enter 4 float numbers: ";
	cin >> a2 >> b2 >> c2 >> x2;
	displaying(calculation(a2, b2, c2, x2));

	cout << "enter 3 int numbers: ";
	cin >> a >> b >> x;
	displaying(calculation(a, b, x));

	cout << "enter 4 float numbers: ";
	cin >> a2 >> b2 >> x2;
	displaying(calculation(a2, b2, x2));
}

template <typename T>
T calculation(T a, T b, T c, T x) {
	return a * pow(x, 2) + b * x + c;
}

template <typename T>
T calculation(T a, T b, T x) {
	return a * x + b;
}

template <typename T>
void displaying(T f) {
	cout << "answer: " << f << "\n";
}


#include <iostream>
#include <vector>
using namespace std;

template <typename T>
void print(T cont, string s) {
	int size = cont.size();
	for (int i = 0; i < size; i++)
	{
		cout << cont[i];
		if (i < size - 1)
			cout << s;
	}
}

int main() {
	vector<int> v1 = { 1, 2, 3 };
	print(v1, ", ");

	cout << endl;
	string s1{ "gazonokosilka" };
	print(s1, "-");
}


#include <iostream>
using namespace std;

template <typename T>
T linear_equation(T a, T b) {
	return -b / a;
}

int main() {
	cout << linear_equation(2, 18) << endl;
	cout << linear_equation(0.5, -3.75);
}


#include <iostream>
#include <string>
using namespace std;

template <typename T1, typename T2>
double linear_equation(T1 a, T2 b) {
	if (a != 0)
		return (-b + 0.0) / a;
	cout << "error";
	return NAN;
}

template <typename T1, typename T2, typename T3>
pair<double, double> quadratic_equation(T1 a, T2 b, T3 c) {
	if (a == 0)
		return make_pair(linear_equation(b, c), NAN);
	double d = b * b - 4 * a * c;
	if (d > 0) {
		double x1 = (-b - pow(d, 0.5)) / 2 / a;
		double x2 = (-b + pow(d, 0.5)) / 2 / a;
		if (x1 < x2)
			return make_pair(x1, x2);
		return make_pair(x2, x1);
	}
	if (d == 0)
		return make_pair((-b + 0.0) / 2 / a, NAN);
	cout << "error";
	return make_pair(NAN, NAN);
}

int main() {
	cout << linear_equation(2.5, 17) << endl;
	cout << linear_equation(0.5, -3.75) << endl;

	pair<double, double> ans = quadratic_equation(1, 3.7, -4);
	cout << (isnan(ans.first) ? "" : to_string(ans.first)) << (isnan(ans.second) ? "" : ", " + to_string(ans.second)) << endl;

	ans = quadratic_equation(0, -7, 4.3);
	cout << (isnan(ans.first) ? "" : to_string(ans.first)) << (isnan(ans.second) ? "" : ", " + to_string(ans.second)) << endl;

	ans = quadratic_equation(5, -7, 4.3);
	cout << (isnan(ans.first) ? "" : to_string(ans.first)) << (isnan(ans.second) ? "" : ", " + to_string(ans.second)) << endl;
}


#include<iostream>
#include<tuple>
#include<vector>
using namespace std;

void make_2arr(int*, int, int);
void print_2arr(int*, int);
int max_arr(int*, int);
int min_arr(int*, int);
void index_max(int*, int, vector<int>*);
void index_min(int*, int, vector<int>*);

int main() {
	const int s = 5;
	int arr[s][s]{};
	make_2arr(&arr[0][0], s, 10);
	print_2arr(&arr[0][0], s);

	cout << "max: " << max_arr(&arr[0][0], s) << endl;

	vector<int> v{};
	index_max(&arr[0][0], s, &v);
	cout << "max places: ";
	for (int i = 0; i < v.size(); i++)
		cout << v[i] << " ";
	cout << endl;

	cout << "min: " << min_arr(&arr[0][0], s) << endl;

	v.clear();
	index_min(&arr[0][0], s, &v);
	cout << "min places: ";
	for (int i = 0; i < v.size(); i++)
		cout << v[i] << " ";
	cout << endl;
}

void make_2arr(int* array, int size, int n) {
	srand(time(NULL));
	for (int i = 0; i < size * size; i++) {
		*(array + i) = rand() % (2 * n + 1) - n;
	}
}

void print_2arr(int* array, int size) {
	for (int i = 0; i < size * size; i++) {
		if (*(array + i) > 0)
			cout << '+';
		cout << *(array + i) << "\t";
		if ((i + 1) % size == 0)
			cout << endl;
	}
}

int max_arr(int* array, int size) {
	int max = -1000000;
	for (int i = 0; i < size * size; i++) {
		if (*(array + i) > max)
			max = *(array + i);
	}
	return max;
}

int min_arr(int* array, int size) {
	int min = 1000000;
	for (int i = 0; i < size * size; i++) {
		if (*(array + i) < min)
			min = *(array + i);
	}
	return min;
}

void index_max(int* array, int size, vector<int>* v) {
	int max = max_arr(array, size);
	for (int i = 0; i < size * size; i++) {
		if (array[i] == max)
			(*v).push_back(i + 1);
	}
}

void index_min(int* array, int size, vector<int>* v) {
	int min = min_arr(array, size);
	for (int i = 0; i < size * size; i++) {
		if (array[i] == min)
			(*v).push_back(i + 1);
	}
}


#include <iostream>
#include <tuple>
#include <locale.h>
using namespace std;

tuple<string, string, string, int, string> info() {
	string name, surname, patr, email;
	int age;
	cout << "Введите имя: ";
	cin >> name;
	cout << "Введите фамилию: ";
	cin >> surname;
	cout << "Введите отчество: ";
	cin >> patr;
	cout << "Введите возраст: ";
	cin >> age;
	cout << "Введите email: ";
	cin >> email;
	return { name, surname, patr, age, email };
}


template<typename T>
void print_info(const T& t) {
	cout << "\nЛичные данные" << endl;
	cout << "Имя: " << get<0>(t) << endl;
	cout << "Фамилия: " << get<1>(t) << endl;
	cout << "Отчество: " << get<2>(t) << endl;
	cout << "Возраст: " << get<3>(t) << endl;
	cout << "Email: " << get<4>(t) << endl;
}

int main() {
	setlocale(LC_ALL, "rus");
	print_info(info());
}