#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
using namespace std;

void animals_task();
void string_task();

class Pet
{
public:
	Pet(string p_name, string p_poroda, int p_age)
	{
		this->name = p_name;
		this->poroda = p_poroda;
		this->age = p_age;
	};
	~Pet()
	{
		cout << "Привет, я деструктор класса Pet и я отработал." << endl;
	};

	virtual void print() const 
	{
		cout << "\nИмя: " << name <<
			"\nПорода: " << poroda <<
			"\nВозраст: " << age;
	}

protected:
	string name, poroda, sound;
	int age;
};
class Dog : public Pet
{
private:
	string sound;

public:
	Dog(string name, string poroda, int age) : Pet(name, poroda, age) { sound = "Гав-Гав!"; };
	~Dog()
	{
		cout << "Привет, я деструктор класса Dog и я отработал." << endl;
	};
	
	void print() const override
	{
		Pet::print();
		cout << "\nЗвук: " << sound << endl;
	}
};
class Cat : public Pet
{
private:
	string sound;

public:
	Cat(string name, string poroda, int age) : Pet(name, poroda, age) { sound = "Мяяяяяяяяу!"; };
	~Cat()
	{
		cout << "Привет, я деструктор класса Cat и я отработал." << endl;
	};

	void print() const override
	{
		Pet::print();
		cout << "\nЗвук: " << sound << endl;
	}
};
class Parrot : public Pet
{
private:
	string sound;

public:
	Parrot(string name, string poroda, int age) : Pet(name, poroda, age) { sound = "Чик-чирик!"; };
	~Parrot()
	{
		cout << "Привет, я деструктор класса Parrot и я отработал." << endl;
	};

	void print() const override
	{
		Pet::print();
		cout << "\nЗвук: " << sound << endl;
	}
};

class String
{
private:

	char* text;
	int lenght;
	int max_lenght;

public:
	String() :lenght(0), max_lenght(0)
	{
		text = new char[1];
		text[0] = '\0';
		max_lenght = 1;
	}
	String(const char* p_text)
	{
		if (p_text == nullptr)
		{
			text = new char[1];
			text[0] = '\0';
			lenght = 0;
			max_lenght = 1;
		}
		else
		{
			lenght = strlen(p_text);
			max_lenght = lenght + 1;
			text = new char[max_lenght];
			strcpy(text, p_text);
		}
	}
	String(const String& other)
	{
		lenght = other.lenght;
		max_lenght = other.max_lenght;
		text = new char[max_lenght];
		strcpy(text, other.text);
	}
	~String()
	{
		delete[] text;
		text = nullptr;
	}

	char* gettext() const { return text; }
	int getlenght() const { return lenght; }
	int getmax_lenght() const { return max_lenght; }

	void clear()
	{
		delete[] text;
		text = new char[1];
		text[0] = '\0';
		lenght = 0;
		max_lenght = 1;
	}
	String& assing(const char* str)
	{
		if (str == nullptr)
		{
			clear();
			return *this;
		}
		int new_length = strlen(str);
		if (new_length + 1 > max_lenght)
		{
			delete[] text;
			max_lenght = new_length + 1;
			text = new char[max_lenght];
		}
		strcpy(text, str);
		lenght = new_length;
		return *this;
	};
	void print()
	{
		cout << text << endl;
	}
	void reserve(int new_maxlenght)
	{
		if (new_maxlenght > max_lenght)
		{
			char* new_text = new char[new_maxlenght];
			strcpy(new_text, text);
			delete[] text;
			text = new_text;
			max_lenght = new_maxlenght;
		}
	}

	String& operator+=(const String& other)
	{
		int new_len = lenght + other.lenght;
		if (new_len + 1 > max_lenght)
		{
			reserve(new_len + 1);
		}
		strcpy(text + lenght, other.text);
		lenght = new_len;
		return *this;
	}
	String& operator+=(const char* str)
	{
		if (str == nullptr) return *this;
		int new_len = lenght + strlen(str);
		if (new_len + 1 > max_lenght)
		{
			reserve(new_len + 1);
		}
		strcpy(text + lenght, str);
		lenght = new_len;
		return *this;
	}
	friend String operator+(const String& lhs, const String& rhs)
	{
		String result(lhs);
		result += rhs;
		return result;
	}
	friend String operator+(const String& lhs, const char* rhs)
	{
		String result(lhs);
		result += rhs;
		return result;
	}
	friend String operator+(const char* lhs, const String& rhs)
	{
		String result(lhs);
		result += rhs;
		return result;
	}

	bool operator==(const String& other) const
	{
		if (lenght != other.lenght) return false;
		return strcmp(text, other.text) == 0;
	}
	bool operator==(const char* str) const
	{
		if (str == nullptr) return lenght == 0;
		return strcmp(text, str) == 0;
	}
	bool operator!=(const String& other) const
	{
		return !(*this == other);
	}
	bool operator!=(const char* str) const
	{
		return !(*this == str);
	}
};

int main()
{
    setlocale(LC_ALL, "ru");

	cout << "========== MENU ==========" << endl;
	cout << "===== 1.Task Animals =====" << endl;
	cout << "===== 2.Task String ======" << endl;

	int number{};
	cout << "Выберете задание: ";
	cin >> number;
	switch (number)
	{
	case 1: animals_task();
		break;
	case 2: string_task();
		break;
	default:
		break;
	}

    return 0;
}

void animals_task()
{
	Dog corgy{ "Джекки", "Корги", 3 };
	corgy.print();

	Cat sfincs{ "Марсель", "Сфинкс", 5 };
	sfincs.print();

	Parrot kakadu{ "Шон", "Какаду", 1 };
	kakadu.print();

	cout << endl;
}
void string_task()
{
	String str1("Hello");
	String str2(" World");

	cout << str1.gettext() << endl;
	cout << str2.gettext() << endl;

	String str3 = str1 + str2;
	cout << "str1 + str2 = ";
	str3.print();

	str1 += str2;
	cout << "str1 += str2 -> ";
	str1.print();

	str1 += "!!!";
	cout << "str1 += \"!!!\" -> ";
	str1.print();

	cout << "Длина str1: " << str1.getlenght() << endl;

	String str4("Hello World!!!");
	if (str1 == str4)
		cout << "str1 и str4 равны\n";
	else
		cout << "str1 и str4 не равны\n";

	String str5("Different");
	if (str1 != str5)
		cout << "str1 и str5 различны\n";

	if (str1 == "Hello World!!!")
		cout << "str1 равна C-строке \"Hello World!!!\"\n";

	str1.clear();
	cout << "После clear(): ";
	str1.print();
	cout << "Длина: " << str1.getlenght() << endl;
}