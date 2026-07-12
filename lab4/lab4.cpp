#include<iostream>
using namespace std;

void make_arr(int*, int, int);
float mo(int*, int);
float sko(int*, int, float);
void print_arr(int*, int);
void graphic(int*, int, int);

void make_2arr(int*, int, int);
void print_2arr(int*, int);
int max_arr(int*, int, int);
int min_arr(int*, int, int);
int min_positive_arr(int*, int, int);
int first_index(int*, int, int);

void make_2arr(int*, int, int, int, int);
void print_2arr(int*, int, int);
void transpose(int*, int*, int, int);

int main() {
	const int size = 40;
	int arr[size];

	const int size2 = 5;
	int arr2[size2][size2];

	cout << "Input N: ";
	int n{};
	cin >> n;

	make_arr(arr, size, n);
	cout << "Array1: ";
	print_arr(arr, size);

	float MO = mo(arr, size);
	cout << endl << "MO: " << MO << endl << "SKO: " << sko(arr, size, MO) << endl;
	graphic(arr, size, n);

	cout << "\nArray2:" << endl;
	make_2arr(&arr2[0][0], size2, n);
	print_2arr(&arr2[0][0], size2);
	int max = max_arr(arr2[0], size2, n);
	int min = min_arr(arr2[0], size2, n);

	int indmax = first_index(arr2[0], size2, max);
	int indmin = first_index(arr2[0], size2, min);

	cout << "Max: " << max << " Index: [" << indmax / size2 << "][" << indmax % size2 << "]" << endl;
	cout << "Min: " << min << " Index: [" << indmin / size2 << "][" << indmin % size2 << "]" << endl;
	cout << "Min positive: " << min_positive_arr(arr2[0], size2, n) << endl;

	const int s1 = 5, s2 = 9;
	int arr3[s1][s2];
	int arr3t[s2][s1];

	cout << "\nInput N1 and N2: ";
	int n1{}, n2{};
	cin >> n1 >> n2;

	make_2arr(arr3[0], s1, s2, n1, n2);
	cout << "Array3:" << endl;
	print_2arr(arr3[0], s1, s2);

	transpose(arr3[0], arr3t[0], s1, s2);
	cout << "Array3 transposed:" << endl;
	print_2arr(arr3t[0], s2, s1);
	cin >> n;
}

void make_arr(int* array, int size, int n) {
	srand(time(NULL));
	for (int i = 0; i < size; i++) {
		*(array + i) = rand() % (2 * n + 1) - n;
	}
}

float mo(int* array, int size) {
	float res = 0;
	for (int i = 0; i < size; i++) {
		res += *(array + i);
	}
	return res / size;
}

float sko(int* array, int size, float MO) {
	float res = 0;
	for (int i = 0; i < size; i++) {
		res += pow(*(array + i) - MO, 2);
	}
	return pow(res / size, 0.5);
}

void print_arr(int* array, int size) {
	for (int i = 0; i < size; i++) {
		cout << *(array + i) << " ";
	}
}

void graphic(int* array, int size, int n) {
	float res{};
	for (int j = -n; j < n + 1; j++) {
		res = 0;
		for (int i = 0; i < size; i++) {
			if (*(array + i) == j)
				res++;
		}
		if (res > 0) {
			cout << j << " ";
			for (int k = 0; k < res; k++) {
				cout << '*';
			}
			cout << endl;
		}
	}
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

int max_arr(int* array, int size, int n) {
	int max = -n;
	for (int i = 0; i < size * size; i++) {
		if (*(array + i) > max)
			max = *(array + i);
	}
	return max;
}

int min_arr(int* array, int size, int n) {
	int min = n;
	for (int i = 0; i < size * size; i++) {
		if (*(array + i) < min)
			min = *(array + i);
	}
	return min;
}

int min_positive_arr(int* array, int size, int n) {
	int min = n;
	for (int i = 0; i < size * size; i++) {
		if (*(array + i) < min && *(array + i) > 0)
			min = *(array + i);
	}
	return min;
}

int first_index(int* array, int size, int search) {
	for (int i = 0; i < size * size; i++) {
		if (*(array + i) == search)
			return i;
	}
}

void make_2arr(int* array, int size1, int size2, int n1, int n2) {
	srand(time(NULL));
	for (int i = 0; i < size1; i++)
		for (int j = 0; j < size2; j++)
			*(array + j + i * size2) = n1 + rand() % (n2 - n1 + 1);
}

void print_2arr(int* array, int size1, int size2) {
	for (int i = 0; i < size1; i++)
		for (int j = 0; j < size2; j++) {
			cout << *(array + j + i * size2) << "\t";
			if (j == size2 - 1)
				cout << endl;
		}
}

void transpose(int* array, int* arrayt, int size1, int size2) {
	for (int i = 0; i < size2; i++)
		for (int j = 0; j < size1; j++)
			*(arrayt + j + i * size1) = *(array + i + j * size2);
}
