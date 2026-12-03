#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstring>
#include <exception>
#include <clocale>
#include <windows.h>

const int MAX_ITEMS = 100; 
const char* FILE_NAME = "warehouse.dat";


class MyException : public std::exception {
protected:
    int errorCode;
    const char* message;

public:
    MyException(int code, const char* msg) : errorCode(code), message(msg) { }

    const char* what() const noexcept override {
        return message;
    }

    virtual void showError() const {
        std::cout << "[Ошибка #" << errorCode << "] " << message << std::endl;
    }
};


class InputExp : public MyException {
    std::string hint;
public:
    InputExp(int code, const char* msg, std::string example)
        : MyException(code, msg), hint(example) { }

    void showError() const override {
        std::cout << "[Ошибка ввода #" << errorCode << "] " << message << std::endl;
        std::cout << "Подсказка: " << hint << std::endl;
    }
};


class FileExp : public MyException {
    std::string fileName;
public:
    FileExp(int code, const char* msg, std::string fName)
        : MyException(code, msg), fileName(fName) { }

    void showError() const override {
        std::cout << "[Файловая ошибка #" << errorCode << "] " << message
                  << " (файл: " << fileName << ")" << std::endl;
    }
};


class RangeExp : public MyException {
    int minVal;
    int maxVal;
public:
    RangeExp(int code, const char* msg, int minV, int maxV)
        : MyException(code, msg), minVal(minV), maxVal(maxV) { }

    void showError() const override {
        std::cout << "[Ошибка диапазона #" << errorCode << "] " << message
                  << " (допустимо от " << minVal << " до " << maxVal << ")" << std::endl;
    }
};


int inputInt(int minVal, int maxVal) {
    int value;
    std::cin >> value;

    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        throw InputExp(101, "Введено не целое число", "Пример: 10");
    }
    std::cin.ignore(1000, '\n');

    if (value < minVal || value > maxVal) {
        throw RangeExp(201, "Число выходит за допустимые пределы", minVal, maxVal);
    }
    return value;
}


double inputDouble(double minVal) {
    double value;
    std::cin >> value;

    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        throw InputExp(102, "Введено некорректное число для цены", "Пример: 12.50");
    }
    std::cin.ignore(1000, '\n');

    if (value < minVal) {
        throw InputExp(103, "Стоимость не может быть отрицательной или нулевой", "Пример: 25.5");
    }
    return value;
}


void inputName(char* buffer, int maxSize) {
    std::cin.getline(buffer, maxSize);

    if (std::strlen(buffer) == 0) {
        throw InputExp(104, "Название не может быть пустым", "Пример: Bolt M10");
    }

    for (int i = 0; buffer[i] != '\0'; i++) {
        char c = buffer[i];
        bool isLetter = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
        bool isDigit = (c >= '0' && c <= '9');
        bool isSpace = (c == ' ' || c == '-');

        if (!isLetter && !isDigit && !isSpace) {
            throw InputExp(105, "Вводите название только латинскими буквами и цифрами", "Пример: Steel Pipe 20");
        }
    }
}



struct MetalItem {
    int id;           
    char name[40];   
    int quantity;     
    double price;  
};


std::ostream& operator<<(std::ostream& out, const MetalItem& item) {
    out << std::left << std::setw(6) << item.id
        << std::setw(25) << item.name
        << std::setw(12) << item.quantity
        << std::fixed << std::setprecision(2) << std::setw(12) << item.price << std::endl;
    return out;
}


std::fstream& operator<<(std::fstream& out, const MetalItem& item) {
    out.write(reinterpret_cast<const char*>(&item), sizeof(MetalItem));
    return out;
}

std::fstream& operator>>(std::fstream& in, MetalItem& item) {
    in.read(reinterpret_cast<char*>(&item), sizeof(MetalItem));
    return in;
}


void createEmptyFile(const char* filename) {
    std::ofstream out(filename, std::ios::binary | std::ios::out);
    if (!out.is_open()) {
        throw FileExp(301, "Не удалось создать файл", filename);
    }

    MetalItem emptyItem = { 0, "", 0, 0.0 };
    for (int i = 0; i < MAX_ITEMS; i++) {
        out.write(reinterpret_cast<const char*>(&emptyItem), sizeof(MetalItem));
    }
    out.close();
}


void openWarehouseFile(std::fstream& file, const char* filename) {
    file.open(filename, std::ios::in | std::ios::out | std::ios::binary);
    if (!file.is_open()) {
        throw FileExp(302, "Не удалось открыть файл склада", filename);
    }
}


void showAllItems(std::fstream& file) {
    file.clear();
    file.seekg(0, std::ios::beg);

    std::cout << "\n-------------------------------------------------------" << std::endl;
    std::cout << std::left << std::setw(6) << "ID"
              << std::setw(25) << "Название"
              << std::setw(12) << "Кол-во"
              << std::setw(12) << "Цена ($)" << std::endl;
    std::cout << "-------------------------------------------------------" << std::endl;

    MetalItem item;
    int totalTypes = 0;

    for (int i = 0; i < MAX_ITEMS; i++) {
        file >> item;
        if (item.id != 0) {
            std::cout << item;
            totalTypes++;
        }
    }

    std::cout << "-------------------------------------------------------" << std::endl;
    std::cout << "Всего различных изделий на складе: " << totalTypes << std::endl;
}


void addItem(std::fstream& file) {
    std::cout << "Введите ID нового изделия (1-" << MAX_ITEMS << "): ";
    int id = inputInt(1, MAX_ITEMS);

    MetalItem existing;
    file.clear();
    file.seekg((id - 1) * sizeof(MetalItem), std::ios::beg);
    file >> existing;

    if (existing.id != 0) {
        throw InputExp(106, "Изделие с таким ID уже существует", "Выберите другой ID или используйте обновление");
    }

    MetalItem newItem;
    newItem.id = id;

    std::cout << "Введите название изделия (латиницей): ";
    inputName(newItem.name, 40);

    std::cout << "Введите количество (1-100000): ";
    newItem.quantity = inputInt(1, 100000);

    std::cout << "Введите стоимость за шт.: ";
    newItem.price = inputDouble(0.01);

    file.clear();
    file.seekp((id - 1) * sizeof(MetalItem), std::ios::beg);
    file << newItem;
    file.flush();

    std::cout << "Изделие успешно добавлено!" << std::endl;
}


void updateItem(std::fstream& file) {
    std::cout << "Введите ID изделия для обновления (1-" << MAX_ITEMS << "): ";
    int id = inputInt(1, MAX_ITEMS);

    MetalItem item;
    file.clear();
    file.seekg((id - 1) * sizeof(MetalItem), std::ios::beg);
    file >> item;

    if (item.id == 0) {
        throw InputExp(107, "Изделие с таким ID не найдено", "Сначала посмотрите список всех изделий");
    }

    std::cout << "\nТекущие данные: " << item;
    std::cout << "Что обновить?\n1. Название\n2. Количество\n3. Стоимость\nВаш выбор: ";
    int choice = inputInt(1, 3);

    if (choice == 1) {
        std::cout << "Новое название (латиницей): ";
        inputName(item.name, 40);
    }
    else if (choice == 2) {
        std::cout << "Новое количество (0-100000): ";
        item.quantity = inputInt(0, 100000);
    }
    else if (choice == 3) {
        std::cout << "Новая стоимость: ";
        item.price = inputDouble(0.01);
    }


    file.clear();
    file.seekp((id - 1) * sizeof(MetalItem), std::ios::beg);
    file << item;
    file.flush();

    std::cout << "Данные обновлены!" << std::endl;
}


void deleteItem(std::fstream& file) {
    std::cout << "Введите ID изделия для удаления (1-" << MAX_ITEMS << "): ";
    int id = inputInt(1, MAX_ITEMS);

    MetalItem item;
    file.clear();
    file.seekg((id - 1) * sizeof(MetalItem), std::ios::beg);
    file >> item;

    if (item.id == 0) {
        throw InputExp(108, "Запись с таким ID уже пуста", "Удалять нечего");
    }

    MetalItem emptyItem = { 0, "", 0, 0.0 };
    file.clear();
    file.seekp((id - 1) * sizeof(MetalItem), std::ios::beg);
    file << emptyItem;
    file.flush();

    std::cout << "Изделие #" << id << " удалено со склада." << std::endl;
}


void fillDemoData(std::fstream& file) {
    MetalItem demo[10] = {
        {1,  "Bolt M8",        500, 0.15},
        {2,  "Nut M8",         600, 0.10},
        {3,  "Steel Pipe 20",  45,  14.50},
        {4,  "Iron Sheet 2mm", 30,  28.00},
        {5,  "Nail 100mm",     1200, 0.05},
        {6,  "Screw 4x50",     850, 0.08},
        {7,  "Copper Wire",    120, 4.20},
        {8,  "Angle Bar 50",   60,  11.75},
        {9,  "Washer M10",     900, 0.06},
        {10, "Rebar 12mm",     75,  9.90}
    };

    for (int i = 0; i < 10; i++) {
        file.clear();
        file.seekp((demo[i].id - 1) * sizeof(MetalItem), std::ios::beg);
        file << demo[i];
    }
    file.flush();
    std::cout << "В файл добавлено 10 тестовых записей." << std::endl;
}



int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    std::fstream warehouse;

    try {
        openWarehouseFile(warehouse, FILE_NAME);
    }
    catch (const FileExp& e) {
        e.showError();
        std::cout << "Создаем новый файл произвольного доступа..." << std::endl;
        try {
            createEmptyFile(FILE_NAME);
            openWarehouseFile(warehouse, FILE_NAME);
        }
        catch (const FileExp& fatalErr) {
            fatalErr.showError();
            return 1;
        }
    }

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n      СКЛАД МЕТАЛЛИЧЕСКИХ ИЗДЕЛИЙ      " << std::endl;
        std::cout << "1. Показать все изделия" << std::endl;
        std::cout << "2. Добавить изделие" << std::endl;
        std::cout << "3. Обновить информацию об изделии" << std::endl;
        std::cout << "4. Удалить изделие" << std::endl;
        std::cout << "5. Заполнить 10 тестовыми записями" << std::endl;
        std::cout << "6. Тест файлового исключения (открыть несуществующий файл)" << std::endl;
        std::cout << "0. Выход" << std::endl;
        std::cout << "Выберите пункт: ";

        try {
            choice = inputInt(0, 6);

            switch (choice) {
            case 1:
                showAllItems(warehouse);
                break;
            case 2:
                addItem(warehouse);
                break;
            case 3:
                updateItem(warehouse);
                break;
            case 4:
                deleteItem(warehouse);
                break;
            case 5:
                fillDemoData(warehouse);
                break;
            case 6: {
                std::fstream testFile;
                openWarehouseFile(testFile, "no_such_file.dat");
                break;
            }
            case 0:
                std::cout << "Выход из программы." << std::endl;
                break;
            }
        }

        catch (const InputExp& e) {
            e.showError();
        }
        catch (const RangeExp& e) {
            e.showError();
        }
        catch (const FileExp& e) {
            e.showError();
        }

        catch (const MyException& e) {
            e.showError();
        }

        catch (...) {
            std::cout << "Произошла неизвестная ошибка!" << std::endl;
        }
    }

    warehouse.close();
}