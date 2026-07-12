#include <iostream>
#include <locale.h>
#include <optional>
#include <string>
using namespace std;

optional<string> checkLogin(string phone) {
	if (phone.size() != 14 || phone[0] != '(' || phone[4] != ')' || phone[8] != '-' || phone[11] != '-')
		return nullopt;
	for (int i : {1, 2, 3, 5, 6, 7, 9, 10, 12, 13})
		if (!isdigit(phone[i]))
			return nullopt;
	return phone;
}

optional<string> checkPassword(string password) {
	string error = "Ошибка! Введенный пароль:\n";
	bool correct{ true };

	if (password.size() < 5) {
		error += "-включает менее 5 символов\n";
		correct = false;
	}

	bool low{}, up{}, sign{}, dig{};
	for (int i = 0; i < password.size(); i++) {
		if (password[i] == '_' || password[i] == '$' || password[i] == '*')
			sign = true;
		else if (isdigit(password[i]))
			dig = true;
		else if (password[i] >= 'A' && password[i] <= 'Z')
			up = true;
		else if (password[i] >= 'a' && password[i] <= 'z')
			low = true;
		else {
			error += "-включает неверный символ\n";
			correct = false;
		}
	}

	if (!low) {
		error += "-не включает символ нижнего регистра\n";
		correct = false;
	}
	if (!up) {
		error += "-не включает символ верхнего регистра\n";
		correct = false;
	}
	if (!sign) {
		error += "-не включает ни одного из символов '$', '*', '_'\n";
		correct = false;
	}
	if (!dig) {
		error += "-не включает ни одной цифры\n";
		correct = false;
	}
	if (correct)
		return password;

	cout << error;
	return nullopt;
}

class RegData {
	string login{}, password{};
public:
	string get_login() const {
		return login;
	}
	string get_password() const {
		return password;
	}
	void set_login() {
		string l{};
		while (true) {
			cout << "Введите телефон в формате (xxx)xxx-xx-xx: ";
			getline(cin, l);
			if (checkLogin(l).has_value())
				break;
			cout << "Ошибка! Введены неверные данные для логина\n" << endl;
		}
		login = l;
	}
	void set_password() {
		string p{};
		cout << "\nПравило: пароль должен включать только буквы A-Z и a-z, цифры и символы '$', '*', '_'\n(от 1 символа из каждой категории)" << endl;

		while (true) {
			cout << "\nВведите пароль от 5 символов, учитывая правило: ";
			getline(cin, p);
			if (checkPassword(p).has_value())
				break;
		}
		password = p;
	}
};

int main() {
	setlocale(LC_ALL, "rus");
	RegData data{};
	data.set_login(); // (123)456-78-90
	data.set_password();
	cout << "\nЛогин " << data.get_login() << " и пароль " << data.get_password() << " сохранены успешно :)\n";
}


#include <iostream>
#include <locale.h>
#include <string>
#include <stdexcept>
using namespace std;

string checkLogin(string phone) {
	for (int i : {1, 2, 3, 5, 6, 7, 9, 10, 12, 13})
		if (!isdigit(phone[i]))
			throw invalid_argument("Неверный формат телефона");

	if (phone.size() != 14 || phone[0] != '(' || phone[4] != ')' || phone[8] != '-' || phone[11] != '-')
		throw invalid_argument("Неверный формат телефона");

	return phone;
}

string checkPassword(string password) {
	if (password.size() < 5)
		throw invalid_argument("Пароль должен быть не менее 5 символов");

	bool low{}, up{}, sign{}, dig{};
	for (int i = 0; i < password.size(); i++) {
		if (password[i] == '_' || password[i] == '$' || password[i] == '*')
			sign = true;
		else if (isdigit(password[i]))
			dig = true;
		else if (password[i] >= 'A' && password[i] <= 'Z')
			up = true;
		else if (password[i] >= 'a' && password[i] <= 'z')
			low = true;
		else
			throw invalid_argument("Пароль содержит недопустимый символ");
	}

	if (!low)
		throw invalid_argument("Пароль должен содержать букву в нижнем регистре");
	if (!up)
		throw invalid_argument("Пароль должен содержать букву в верхнем регистре");
	if (!sign)
		throw invalid_argument("Пароль должен содержать спецсимвол ($, *, _)");
	if (!dig)
		throw invalid_argument("Пароль должен содержать цифру");

	return password;
}

class RegData {
	string login{}, password{};
public:
	string get_login() const { return login; }
	string get_password() const { return password; }

	void set_login(string l) { login = l; }
	void set_password(string p) { password = p; }
};

int main() {
	setlocale(LC_ALL, "rus");
	RegData data{};

	while (true) {
		try {
			string login;
			cout << "Введите телефон в формате (xxx)xxx-xx-xx: ";
			getline(cin, login);

			string validLogin = checkLogin(login);
			data.set_login(validLogin);
			break;
		}
		catch (const invalid_argument& e) {
			cout << "Ошибка: " << e.what() << "\n\n";
		}
	}

	cout << "\nЛогин введен успешно!\n\nПравило: пароль должен включать только буквы A-Z и a-z, цифры и символы '$', '*', '_'\n"
		<< "(минимум 1 символ из каждой категории, длина не менее 5)" << endl;

	while (true) {
		try {
			string password;
			cout << "\nВведите пароль: ";
			getline(cin, password);

			string validPassword = checkPassword(password);
			data.set_password(validPassword);
			break;
		}
		catch (const invalid_argument& e) {
			cout << "Ошибка: " << e.what() << endl;
		}
	}

	cout << "\nЛогин " << data.get_login() << " и пароль " << data.get_password()
		<< " сохранены успешно :)\n";
}


#include <iostream>
#include <locale.h>
#include <random>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
using namespace std;

struct Game {
	int gameId{};
	int winAttempt{};
};

int checkGuess(string guess) {
	int result{};
	stringstream sstream(guess);
	if (!(sstream >> result))
		throw invalid_argument("Ошибка! Введенная строка не является числом");
	if (result < 1 || result > 100)
		throw out_of_range("Ошибка! Введенное число находится вне диапазона от 1 до 100");
	return result;
}

char checkYn(string yn) {
	if (yn.empty())
		throw invalid_argument("Ошибка! Пустой ввод");
	char result = tolower(yn[0]);
	if (result != 'y' && result != 'n')
		throw invalid_argument("Ошибка! Ответом может быть только y или n");
	return result;
}

int main() {
	setlocale(LC_ALL, "rus");
	int answer{}, guess{}, attempt{}, gameId{}, winAttempt{};
	double wins{};
	string sguess{}, yn{ "y" };
	vector<Game> games{};
	srand(time(NULL));

	while (yn != "n") {
		answer = 1 + rand() % 100;
		winAttempt = -1;
		gameId++;
		//cout << a << endl;
		cout << "Загадано число от 1 до 100. Начата игра " << gameId << endl;
		for (attempt = 1; attempt < 8;) {
			try {
				cout << "Попытка " << attempt << ": ";
				getline(cin, sguess);
				guess = checkGuess(sguess);
				if (answer > guess)
					cout << "Загаданное число больше " << guess << endl;
				else if (answer < guess)
					cout << "Загаданное число меньше " << guess << endl;
				else {
					wins++;
					winAttempt = attempt;
					cout << "Вы выиграли!!\n\n";
					break;
				}
				if (attempt == 7) {
					cout << "Вы проиграли :( Было загадано число " << answer << "\n\n";
				}
				attempt++;
			}
			catch (const invalid_argument& e) {
				cout << "Введенная строка не является целым числом" << endl;
			}
			catch (const out_of_range& e) {
				cout << e.what() << endl;
			}
		}
		games.push_back(Game{ gameId, winAttempt });

		while (true) {
			try {
				cout << "Сыграть еще раз (y/n)? ";
				getline(cin, yn);
				yn = checkYn(yn);
				cout << endl;
				break;
			}
			catch (const invalid_argument& e) {
				cout << e.what() << endl;
			}
		}
	}
	cout << "Итог\n";
	for (int j = 0; j < games.size(); j++) {
		cout << "Игра " << games[j].gameId;
		if (games[j].winAttempt == -1)
			cout << ": проигрыш\n";
		else
			cout << ": победа на попытке номер " << games[j].winAttempt << endl;
	}
	cout << fixed << setprecision(1) << wins / gameId * 100 << "% побед\n";
}
