#define _CRT_SECURE_NO_WARNINGS
#include "Header.h"

class SmartArray
{
private:
	int* data;

public:
	// выделяем память
	SmartArray(unsigned size) : data{ new int[size] }
	{
		if (size <= 0)
			throw std::exception("Array size should not be less than or equal to zero");
	}

	~SmartArray()
	{
		if (data)
		{
			std::cout << "Freeing memory..." << std::endl;
			delete[] data;      // освобождаем память
		}
	}

	void add_element(unsigned index, int incoming)
	{
		data[index] = incoming;
	}

	// Удаляем конструктор копирования и оператор присваивания
	SmartArray(const SmartArray&) = delete;
	SmartArray& operator=(const SmartArray& new_array)
	{
		if (this == &new_array)
			return *this;

		delete[] data;

		data = new int[sizeof(new_array)/sizeof(new_array[0])];

		for (int i = 0; i < sizeof(new_array) / sizeof(new_array[0]); ++i)
		{
			data[i] = new_array.data[i];
		}

		return *this;
	}

	// функция индексирования для доступа к элементу
	int& get_element(unsigned index) const
	{
		return data[index];
	}

	// оператор индексирования для доступа к элементам
	int& operator[](unsigned index) const
	{
		return data[index];
	}

	// возвращаем инкапсулированный ресурс
	int* get() const
	{
		return data;
	}

	// передаём ресурс другому объекту
	int* release()
	{
		int* result = data;
		data = nullptr;
		return result;
	}
};

int main()
{
	try
	{
		const unsigned count{ 5 };		// количество элементов
		SmartArray my_array{ count };	// создаем объект, который управляет ресурсом

		// добавляем элементы динамического массива
		my_array.add_element(0, 1);
		my_array.add_element(1, 4);
		my_array.add_element(2, 155);
		my_array.add_element(3, 14);
		my_array.add_element(4, 15);

		// выводим элементы динамического массива на консоль
		for (unsigned i{}; i < count; ++i)
		{
			int current_value = my_array.get_element(i);
			std::cout << current_value << "\t";
		}
		std::cout << std::endl;

		SmartArray new_array(2);
		new_array.add_element(0, 44);
		new_array.add_element(1, 34);

		my_array = new_array;
		for (unsigned i{}; i < 2; ++i)
		{
			int current_value = my_array.get_element(i);
			std::cout << current_value << "\t";
		}
		std::cout << std::endl;
	}
	catch (const std::exception& ex)
	{
		std::cerr << ex.what() << std::endl;
	}

	return 0;
}
