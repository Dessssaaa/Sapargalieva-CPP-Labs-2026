#include <iostream>
#include <fstream>
using namespace std;

const size_t MAX = 20;
const char FILE_NAME[] = "hotels.bin";

struct Hotel
{
    char name[30];
    char city[20];
    int stars;
    double price;
};

void printHotels(const Hotel hotels[], size_t size)
{
    if (size == 0)
    {
        cout << "Массив пуст" << endl;
        return;
    }
    for (size_t i = 0; i < size; i++)
    {
        cout << i + 1 << ". " << hotels[i].name << ", "
             << hotels[i].city << ", звёзд: " << hotels[i].stars
             << ", цена в сутки: " << hotels[i].price << endl;
    }
}

bool addHotel(Hotel hotels[], size_t &size, const Hotel &h)
{
    if (size >= MAX)
    {
        cout << "Ошибка: массив заполнен (максимум " << MAX << " элементов)" << endl;
        return false;
    }
    hotels[size] = h;
    size++;
    return true;
}

Hotel inputHotel()
{
    Hotel h;
    cout << "Название (латиницей): ";
    cin >> h.name;
    cout << "Город (латиницей): ";
    cin >> h.city;
    cout << "Количество звёзд: ";
    cin >> h.stars;
    cout << "Цена в сутки: ";
    cin >> h.price;
    return h;
}

bool removeHotel(Hotel hotels[], size_t &size, size_t number)
{
    if (number < 1 || number > size)
    {
        cout << "Ошибка: записи с номером " << number << " нет" << endl;
        return false;
    }
    for (size_t i = number - 1; i + 1 < size; i++)
    {
        hotels[i] = hotels[i + 1];
    }
    size--;
    return true;
}

bool saveToFile(const Hotel hotels[], size_t size)
{
    ofstream out(FILE_NAME, ios::out | ios::binary);
    if (!out)
    {
        cout << "Ошибка: не удалось открыть файл для записи" << endl;
        return false;
    }
    out.write((const char*)&size, sizeof(size));
    out.write((const char*)hotels, size * sizeof(Hotel));
    out.close();
    return true;
}

bool loadFromFile(Hotel hotels[], size_t &size)
{
    ifstream in(FILE_NAME, ios::in | ios::binary);
    if (!in)
    {
        cout << "Ошибка: не удалось открыть файл для чтения" << endl;
        return false;
    }
    size_t n = 0;
    in.read((char*)&n, sizeof(n));
    if (!in || n > MAX)
    {
        cout << "Ошибка: файл повреждён" << endl;
        in.close();
        return false;
    }
    in.read((char*)hotels, n * sizeof(Hotel));
    in.close();
    size = n;
    return true;
}

void printMenu()
{
    cout << endl;
    cout << "1. Вывод массива на экран" << endl;
    cout << "2. Добавление элемента" << endl;
    cout << "3. Удаление элемента" << endl;
    cout << "4. Запись массива в файл" << endl;
    cout << "5. Чтение массива из файла с выводом на экран" << endl;
    cout << "6. Выход" << endl;
    cout << "Выберите пункт: ";
}

void initHotels(Hotel hotels[], size_t &size)
{
    Hotel a = {"Grand Palace", "Paris", 5, 250.5};
    Hotel b = {"Sea View", "Sochi", 4, 120.0};
    Hotel c = {"City Inn", "Moscow", 3, 80.75};
    addHotel(hotels, size, a);
    addHotel(hotels, size, b);
    addHotel(hotels, size, c);
}

int main()
{
    Hotel hotels[MAX];
    size_t size = 0;
    int choice;

    initHotels(hotels, size);

    do
    {
        printMenu();
        cin >> choice;
        switch (choice)
        {
        case 1:
            printHotels(hotels, size);
            break;
        case 2:
        {
            if (size >= MAX)
            {
                cout << "Ошибка: массив заполнен (максимум " << MAX << " элементов)" << endl;
            }
            else
            {
                Hotel h = inputHotel();
                addHotel(hotels, size, h);
            }
            break;
        }
        case 3:
        {
            size_t number;
            cout << "Введите номер записи: ";
            cin >> number;
            removeHotel(hotels, size, number);
            break;
        }
        case 4:
            if (saveToFile(hotels, size))
                cout << "Массив записан в файл " << FILE_NAME << endl;
            break;
        case 5:
            if (loadFromFile(hotels, size))
                printHotels(hotels, size);
            break;
        case 6:
            cout << "Выход" << endl;
            break;
        default:
            cout << "Неверный пункт меню" << endl;
        }
    } while (choice != 6);

    return 0;
}
