#include<iostream>
#include<locale.h>
using namespace std;

class Fraction {
	int m_num{}, m_den{};

	void normalize() {
		if (m_den < 0) {
			m_num = -m_num;
			m_den = -m_den;
		}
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

public:
	Fraction(int num = 0, int den = 1) : m_num{ num }, m_den{ den } {
		if (den == 0)
			throw 1;
		reduce();
		normalize();
	}

	int get_num() const {
		return m_num;
	}

	int get_den() const {
		return m_den;
	}
};

istream& operator>>(istream& stream, Fraction& f) {
	int n{}, d{};
	stream >> n;
	stream.ignore(1);
	stream >> d;
	f = Fraction(n, d);
	return stream;
}

ostream& operator<<(ostream& stream, const Fraction& f) {
	int n{ f.get_num() }, d{ f.get_den() };
	stream << n << "/" << d;
	return stream;
}

Fraction operator+(const Fraction& a, const Fraction& b) {
	int an{ a.get_num() }, ad{ a.get_den() }, bn{ b.get_num() }, bd{ b.get_den() };
	return Fraction(an * bd + bn * ad, ad * bd);
}

Fraction operator-(const Fraction& a, const Fraction& b) {
	int an{ a.get_num() }, ad{ a.get_den() }, bn{ b.get_num() }, bd{ b.get_den() };
	return Fraction(an * bd - bn * ad, ad * bd);
}

Fraction operator*(const Fraction& a, const Fraction& b) {
	int an{ a.get_num() }, ad{ a.get_den() }, bn{ b.get_num() }, bd{ b.get_den() };
	return Fraction(an * bn, ad * bd);
}

Fraction operator/(const Fraction& a, const Fraction& b) {
	int an{ a.get_num() }, ad{ a.get_den() }, bn{ b.get_num() }, bd{ b.get_den() };
	return Fraction(an * bd, ad * bn);
}

bool operator<(const Fraction& a, const Fraction& b) {
	int an{ a.get_num() }, ad{ a.get_den() }, bn{ b.get_num() }, bd{ b.get_den() };
	return ((an + 0.0) / ad < (bn + 0.0) / bd);
}

bool operator>(const Fraction& a, const Fraction& b) {
	int an{ a.get_num() }, ad{ a.get_den() }, bn{ b.get_num() }, bd{ b.get_den() };
	return ((an + 0.0) / ad > (bn + 0.0) / bd);
}

bool operator==(const Fraction& a, const Fraction& b) {
	int an{ a.get_num() }, ad{ a.get_den() }, bn{ b.get_num() }, bd{ b.get_den() };
	return (an == bn && ad == bd);
}

bool operator<=(const Fraction& a, const Fraction& b) {
	return !(a > b);
}

bool operator>=(const Fraction& a, const Fraction& b) {
	return !(a < b);
}

int main() {
	setlocale(LC_ALL, "rus");
	try {
		Fraction a{}, b{};
		string op{};

		while (true) {
			cout << "введите запрос: ";
			cin >> a;
			cin.ignore(1);
			cin >> op;
			cin.ignore(1);
			cin >> b;

			if (op == "+")
				cout << a << " + " << b << " = " << a + b;
			else if (op == "-")
				cout << a << " - " << b << " = " << a - b;
			else if (op == "*")
				cout << a << " * " << b << " = " << a * b;
			else if (op == "/")
				cout << a << " / " << b << " = " << a / b;
			else if (op == "<")
				cout << a << " < " << b << "? " << ((a < b) ? "да" : "нет");
			else if (op == "<=")
				cout << a << " <= " << b << "? " << ((a <= b) ? "да" : "нет");
			else if (op == ">")
				cout << a << " > " << b << "? " << ((a > b) ? "да" : "нет");
			else if (op == ">=")
				cout << a << " >= " << b << "? " << ((a >= b) ? "да" : "нет");
			else if (op == "==")
				cout << a << " == " << b << "? " << ((a == b) ? "да" : "нет");
			else
				throw 1;

			cout << endl;
		}
	}
	catch (int error) {
		cout << "\nвведены некорректные данные" << endl;
	}
}
