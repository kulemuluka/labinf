#include<iostream>
#include<locale.h>
using namespace std;

class Fraction {
	int m_num{}, m_den{};

public:
	Fraction(int num = 1, int den = 1) : m_num{ num }, m_den{ den } {
		if (den == 0)
			throw 1;
	}

	int get_num() const {
		return m_num;
	}

	int get_den() const {
		return m_den;
	}

	void set_num(int num) {
		m_num = num;
	}

	void set_den(int den) {
		if (den == 0)
			throw 1;
		else
			m_den = den;
	}

	void reduce() {
		int a{ m_num }, b{ m_den };
		while (b != 0) {
			int temp = b;
			b = a % b;
			a = temp;
		}
		m_num /= a;
		m_den /= a;
	}

	void print(bool dec) const {
		if (dec)
			cout << "десятичная дробь: " << (m_num + 0.0) / m_den << endl;
		else
			cout << "обыкновенная дробь: " << m_num << "/" << m_den << endl;
	}

	~Fraction() {
		cout << "экземпляр удален" << endl;
	}
};

int main() {
	setlocale(LC_ALL, "rus");
	try {
		int n{}, d{};
		cout << "введите числитель: ";
		cin >> n;
		cout << "введите знаменатель: ";
		cin >> d;

		Fraction a(n, d);
		a.print(false);

		a.reduce();
		cout << "сокращенная ";
		a.print(false);


		cout << "введите новый знаменатель: ";
		cin >> d;
		a.set_den(d);
		a.print(true);

		cout << "знаменатель: " << a.get_den() << endl;
	}
	catch (int error) {
		cout << "знаменатель не может быть равен нулю!!" << endl;
	}
}

#include <iostream>
#include <map>
#include <string>
using namespace std;

string FindName(const map<int, string>& names, int year) {
	string result;
	for (const auto& item : names) {
		if (item.first <= year) {
			result = item.second;
		}
		else {
			break;
		}
	}
	return result;
}

class Person {
private:
	map<int, string> first_names;
	map<int, string> last_names;

public:
	void ChangeFirstName(int year, const string& first_name) {
		first_names[year] = first_name;
	}

	void ChangeLastName(int year, const string& last_name) {
		last_names[year] = last_name;
	}

	string GetFullName(int year) {
		string first_name = FindName(first_names, year);
		string last_name = FindName(last_names, year);

		if (first_name.empty() && last_name.empty()) {
			return "Incognito";
		}
		else if (first_name.empty()) {
			return last_name + " with unknown first name";
		}
		else if (last_name.empty()) {
			return first_name + " with unknown last name";
		}
		else {
			return first_name + " " + last_name;
		}
	}
};

int main() {
	Person person;

	person.ChangeFirstName(1965, "Polina");
	person.ChangeLastName(1967, "Sergeeva");

	for (int year : {1900, 1965, 1990}) {
		cout << person.GetFullName(year) << endl;
	}

	person.ChangeFirstName(1970, "Marina");

	for (int year : {1969, 1970}) {
		cout << person.GetFullName(year) << endl;
	}

	person.ChangeLastName(1968, "Volkova");

	for (int year : {1969, 1970}) {
		cout << person.GetFullName(year) << endl;
	}
}