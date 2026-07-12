#include<iostream>
using namespace std;

int random(int);
int** make_dynamic_2arr(int, int, int);
void print_dynamic_2arr(int**, int, int);
int* products(int**, int, int);
void print_dynamic_2arr(int*, int);
int max_arr(int**, int, int);
int min_arr(int**, int, int, int);
void swap_lines(int**, int, int);

int main() {
	double* ptra = new double;
	cout << "Input int: ";
	cin >> *ptra;
	*ptra += 10;
	cout << *ptra << '\n' << ptra << '\n';
	delete ptra;
	ptra = nullptr;

	srand(time(NULL));
	int n{ 4 }, m{ 3 }, k{ 100 };
	cout << "\nInput n, m and k: ";
	cin >> n >> m >> k;

	int** array = make_dynamic_2arr(n, m, k);
	cout << "\nArray:" << endl;
	print_dynamic_2arr(array, n, m);

	cout << "\nProducts:" << endl;
	int* prods = products(array, n, m);
	print_dynamic_2arr(prods, n);

	cout << "\nMax: " << max_arr(array, n, m) << endl;
	cout << "Min: " << min_arr(array, n, m, k) << endl;

	swap_lines(array, n, m);
	cout << "\nSwapped array:" << endl;
	print_dynamic_2arr(array, n, m);

	for (int i = 0; i < n; i++)
		delete array[i];
	delete array;
}

int random(int k) {
	return rand() % (k + 1);
}

int** make_dynamic_2arr(int n, int m, int k) {
	int** arr = new int* [n];
	for (int i = 0; i < n; i++) {
		arr[i] = new int[m];
		for (int j = 0; j < m; j++)
			arr[i][j] = random(k);
	}
	return arr;
}

void print_dynamic_2arr(int** arr, int n, int m) {
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			cout << *(*(arr + i) + j) << " ";
		}
		cout << endl;
	}
}

int* products(int** arr, int n, int m) {
	int* res = new int[n];
	int prod{};
	for (int i = 0; i < n; i++) {
		prod = 1;
		for (int j = 0; j < m; j++) {
			prod *= arr[i][j];
		}
		res[i] = prod;
	}
	return res;
}

void print_dynamic_2arr(int* arr, int n) {
	for (int i = 0; i < n; i++) {
		cout << arr[i] << " ";
	}
	cout << endl;
}

int max_arr(int** arr, int n, int m) {
	int max = 0;
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++) {
			if (arr[i][j] > max)
				max = arr[i][j];
		}
	return max;
}

int min_arr(int** arr, int n, int m, int k) {
	int min = k;
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++) {
			if (arr[i][j] < min)
				min = arr[i][j];
		}
	return min;
}

void swap_lines(int** arr, int n, int m) {
	int temp = 0;
	for (int j = 0; j < m; j++) {
		temp = arr[0][j];
		arr[0][j] = arr[n - 1][j];
		arr[n - 1][j] = temp;
	}
}
