#include <iostream>
#include <set>
#include <string>
#include <cmath>
#include <fstream>

using namespace std;

struct Leave {
	string data;
	Leave* left, * right, * parent;
	int len;
};

struct Node {
	string data;
	Node* next;
};

static set<char> digits = { '1', '2', '3', '4', '5', '6', '7', '8', '9', '0' },
signs = { '+', '-', '/', '*', '^', '~' }, brackets = { '(', ')' };

bool is_corrected_line(string& line);
void direct_traversal(Leave* p, ofstream& file);
void reverse_traversal(Leave* p, ofstream& file);
void symmetrical_traversal(Leave* p, ofstream& file);
void fill_tree(Leave*& head, string line);
void print_tree(string line);
void my_traversal(Leave* p, string* line);
void del_list(Leave*& p);


int main() {
	Leave* head = new Leave{"", nullptr, nullptr, nullptr};
	string rus_line = "", my_line = "";

	//считывание выражения
	cout << "This is a calculator! We have signs: +, -, *, /, *, ^. Let`s start!\n";
	cout << "\nEnter your expression: ";
	getline(cin, rus_line);

	//проверка корректности выражения
	if (!is_corrected_line(rus_line)) {
		cout << "\n\nUncorrected expression!\n\n";
		return 1;
	}
	//заполнение дерева
	fill_tree(head, rus_line);

	//сохранение обходов в файл
	ofstream file_out("file_sitnikov.txt");
	file_out << "Direct traversal: "; direct_traversal(head, file_out); file_out << "\n";
	file_out << "Reverse traversal: "; reverse_traversal(head, file_out); file_out << "\n";
	file_out << "Symmetrical traversal: "; symmetrical_traversal(head, file_out); file_out << "\n";
	file_out.close();

	//вывод дерева на экран
	cout << "\n";
	my_traversal(head, &my_line);
	my_line = head->data + " " + my_line;
	print_tree(my_line);

	//удаление списка
	del_list(head);
	head = nullptr;
}

void my_traversal(Leave* p, string* line) {
	if (p != nullptr) {
		if (p->left != nullptr)
			*line += p->left->data + " ";
		if (p->right != nullptr) *line += p->right->data + " ";
		my_traversal(p->left, line);
		my_traversal(p->right, line);
	}

}

bool is_corrected_line(string& line) {
	int brackets_count = 0, open_breackets = 0, signs_count = 0;
	string s_without_space = "", right_s = "";

	if (line[0] != '(') return false;

	//проверка на кол-во open and closed скобок
	for (int i = 0; i < line.length(); i++) {
		open_breackets += line[i] == '(';
		signs_count += signs.count(line[i]);
		brackets_count += line[i] == '(';
		brackets_count -= line[i] == ')';
	}
	if (brackets_count != 0 or signs_count != open_breackets) return false;

	//Убираем лишние пробелы
	for (int i = 0; i + 1 < line.length(); i++)
		if (!isspace(line[i])) s_without_space += line[i];

	for (int i = 0; i + 1 < line.length(); i++) {
		right_s += line[i];
		if (!isspace(line[i]) and !isspace(line[i + 1]) and
			(digits.count(line[i]) + digits.count(line[i + 1]) != 2)) right_s += " ";
	}
	right_s += line.back();
	line = right_s;

	//замена на унарный минус
	for (int i = 0; i + 1 < line.length(); i++)
		if (line[i] == '-' and signs.count(line[i + 2]) == 0
			and (i == 0 or digits.count(line[i - 2]) + (line[i - 2] == ')') == 0)) line[i] = '~';

	//проверка частных случаев
	for (int i = 0; i + 2 < line.length(); i++) {
		if (signs.count(line[i]) and line[i] != '~' and
			(i < 2 or digits.count(line[i - 2]) + digits.count(line[i + 2]) +
				(line[i + 2] == '(') + (line[i - 2] == ')') != 2)) return false;

		if (line[i] == '~' and digits.count(line[i + 2]) + brackets.count(line[i + 2]) != 1) return false;

		if (line[i] == '(' and i >= 2 and digits.count(line[i - 2]) or
			line[i] == ')' and i <= line.length() - 3 and digits.count(line[i + 2])) return false;

		if (line[i] == '(' and line[i + 2] == ')') return false;
	}

	return true;
}

int get_priority(char symbol) {
	switch (symbol) {
	case '~': return 4;
	case '^': return 3;
	case '*': return 2;
	case '/': return 2;
	case '+': return 1;
	case '-': return 1;
	case '(': return 0;
	}
	return -1;
}

int operation(int one, int two, char sign, bool& valid) {
	switch (sign) {
	case '+': return one + two;
	case '-': return one - two;
	case '*': return one * two;
	case '/': {
		if (two == 0) {
			valid = false;
			return 0;
		}
		return one / two;
	}
	case '^': {
		if (two < 0) {
			valid = false;
			return 0;
		}
		int num = 1;
		for (int i = 0; i < two; i++) num *= one;
		return num;
	}
	}
}

void add_element(Node*& head, string line) {
	Node* p = head;
	Node* new_Node = new Node{ line, nullptr };
	
	if (p == nullptr) {
		head = new_Node;
		return;
	}

	while (p->next != nullptr)
		p = p->next;

	p->next = new_Node;
}

string get_element(Node*& head) {
	Node* p = head;
	string line = "";

	if (p == nullptr) return "";
	
	line = head->data;
	head = head->next;
	delete p;
	return line;
}

void print_tree(string line) {
	string s = "";
	Node* head = nullptr;
	int len = 0;

	for (char let : line) {
		if (let == ' ') {
			if (s != "") {
				add_element(head, s);
				len++;
				s = "";
			}
		}
		else {
			s += string(1, let);
		}
	}
	if (s != "") {
		add_element(head, s);
		len++;
	}

	int height = ceil(log2(len + 1));

	for (int i = 0; i < height; i++) {
		int spaces = (1 << (height - i)) - 1;

		for (int j = 0; j < spaces; j++) cout << " ";

		for (int j = 0; j < (1 << i); j++) {
			cout << get_element(head);
			if (j < (1 << i) - 1) {
				for (int k = 0; k < spaces * 2 + 1; k++) cout << " ";
			}
		}
		cout << endl;
	}
}

void split_line(string line, Node*& list_line) {
	string s = "";

	for (int i = 0; i < line.length(); i++) {
		if (!isspace(line[i])) s += string(1, line[i]);
		else {
			add_element(list_line, s);
			s = "";
		}
	}
	add_element(list_line, s);
}

void fill_tree(Leave*& head, string line) {
	Leave* p = head, *new_leave = nullptr;
	Node* list_line = nullptr;
	string let, sign_line = "+-/*^~";
	
	split_line(line, list_line);

	while (list_line != nullptr) {
		let = get_element(list_line);
		if (let == "(") {
			p->left = new Leave{ "", nullptr, nullptr, p };
			p = p->left;
		}
		else if (sign_line.find(let) != string::npos) {
			p->data = let;
			p->right = new Leave{ "", nullptr, nullptr, p };
			p = p->right;
		}
		else if (let == ")")
			p = p->parent;
		else {
			p->data = let;
			p = p->parent;
		}
	}
}

void direct_traversal(Leave* p, ofstream& file) {
	if (p != nullptr) {
		file << p->data << " ";
		direct_traversal(p->left, file);
		direct_traversal(p->right, file);
	}
}

void reverse_traversal(Leave* p, ofstream& file) {
	if (p != nullptr) {
		reverse_traversal(p->left, file);
		reverse_traversal(p->right, file);
		file << p->data << " ";
	}
}

void symmetrical_traversal(Leave* p, ofstream& file) {
	if (p != nullptr) {
		symmetrical_traversal(p->left, file);
		file << p->data << " ";
		symmetrical_traversal(p->right, file);
	}
}

void del_list(Leave*& p) {
	if (p != nullptr) {
		del_list(p->left);
		del_list(p->right);
		delete p;
	}
}