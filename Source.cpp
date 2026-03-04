//#define _CRT_SECURE_NO_WARNINGS
#include "Header.h"

class SmartArray
{
private:
	uint16_t size, item;
	int* data;

public:
	// выделяем память
	SmartArray(uint16_t arr_size) : size(arr_size), item(0)
	{
		if (arr_size <= 0)
			throw std::exception("Array size should not be less than or equal to zero");

		this->data = new int[size];
	}

	~SmartArray()
	{
		if (data)
		{
			std::cout << "Freeing memory..." << std::endl;
			delete[] data;      // освобождаем память
		}
	}

	void add_element(int incoming)
	{
		if (item >= size)
			throw std::exception("Array size hit the peak. You cannot add a new item");

		data[item++] = incoming;
	}

	// функция индексирования для доступа к элементу
	int& get_element(uint16_t id) const
	{
		if (id >= size || id < 0)
			throw std::exception("Item number is not valid");

		return data[id];
	}

	// Удаляем конструктор копирования и оператор присваивания
	//SmartArray(const SmartArray&) = delete;
	SmartArray& operator=(const SmartArray& new_array)
	{
		if (this == &new_array)
			return *this;

		delete[] data;

		this->item = new_array.item;
		this->size = new_array.size;
		this->data = new int[item];

		for (uint16_t i = 0; i < size; ++i)
		{
			this->data[i] = new_array.data[i];
		}

		return *this;
	}

	void show() const
	{
		for (uint16_t i = 0; i < size; ++i)
			std::cout << data[i] << "\t";
		std::cout << std::endl;
	}
};

int main()
{
	setlocale(LC_CTYPE, "RU");
	SetConsoleCP(1251);		//устанавливаем кодовую страницу в поток ввода
	SetConsoleOutputCP(1251);

	try
	{
		const unsigned count{ 5 };		// количество элементов
		SmartArray my_array{ count };	// создаем объект, который управляет ресурсом

		// добавляем элементы динамического массива
		my_array.add_element(1);
		my_array.add_element(4);
		my_array.add_element(155);
		my_array.add_element(14);
		my_array.add_element(15);

		// выводим элементы динамического массива на консоль
		my_array.show();

		SmartArray new_array(2);
		new_array.add_element(44);
		new_array.add_element(34);

		my_array = new_array;
		
		my_array.show();
	}
	catch (const std::exception& ex)
	{
		std::cerr << ex.what() << std::endl;
	}

	return 0;
}
