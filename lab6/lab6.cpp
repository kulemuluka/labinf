//3.2 Освоение практических навыков работы с типом std::string и std::string_view
//В сети интернет каждому компьютеру присваивается четырехбайтовый
//код, который принято записывать в виде четырех чисел, каждое из которых
//может принимать значения от 0 до 255, разделенных точками.Примеры
//правильных IP - адресов: 127.0.0.0, 192.168.0.1, 255.0.255.255.Напишите
//функцию, возвращающую логическое значение, которая определяет, является
//ли заданная строка правильным IP - адресом.

#include<iostream>
#include<string>
using namespace std;

int input();
char int_to_char(int);
char change_char(char);
void print_char(char);
bool is_ip(string);

int main() {
	try {
		char c = int_to_char(input());
		print_char(c);
		print_char(change_char(c));
	}
	catch (int i) {
		cout << "Error";
	}
	string s{};
	cin >> s;
	cout << is_ip(s);
}

int input() {
	int i{};
	cout << "Input int (33-126): ";
	cin >> i;
	if (i > 126 || i < 33)
		throw 1;
	return i;
}

char int_to_char(int i) {
	return char(i);
}

void print_char(char c) {
	cout << "Char: " << c << endl;
}

char change_char(char c) {
	int i = int(c);
	if (i > 96 && i < 123)
		c = i - 32;
	else if (i > 64 && i < 91)
		c = i + 32;
	return c;
}

bool is_ip(string s) {
	int i = 0;
	char c = '0';
	string n{};
	s += '!';
	while (c != '!') {
		c = s[i];
		if (c != '.')
			n += c;
		else if (i != 0)
			if (stoi(n) > 256)
				return false;
		i++;
	}
	return true;
}
